// OpenAL-compatible audio for Android.
//
// The game's SoundManager decodes OGG files itself and drives a small subset of
// the OpenAL 1.1 API. Android has no system OpenAL, so this file supplies that
// subset with an SDL2 audio device and a fixed software mixer. Keeping the API
// boundary means SoundManager's source pool, music scheduling and positional
// volume rules stay identical to the desktop build.

#include <AL/al.h>
#include <AL/alc.h>

#include <SDL2/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>

namespace
{

constexpr std::size_t MaxBuffers = 512;
constexpr std::size_t MaxSources = 512;

struct Buffer
{
    bool used = false;
    ALenum format = 0;
    ALsizei sampleRate = 0;
    std::vector<std::int16_t> pcm;
};

struct Source
{
    bool used = false;
    bool playing = false;
    bool looping = false;
    bool relative = true;
    ALuint buffer = 0;
    float gain = 1.0f;
    float pitch = 1.0f;
    float minGain = 0.0f;
    float maxGain = 1.0f;
    float maxDistance = 0.0f;
    float rolloff = 1.0f;
    float referenceDistance = 0.0f;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    double cursor = 0.0;
};

std::mutex audioMutex;
std::array<Buffer, MaxBuffers> buffers{};
std::array<Source, MaxSources> sources{};
bool contextCurrent = false;

float listenerX = 0.0f;
float listenerY = 0.0f;
float listenerZ = 0.0f;
float listenerForward[3] = {0.0f, 0.0f, -1.0f};
float listenerUp[3] = {0.0f, 1.0f, 0.0f};

SDL_AudioDeviceID audioDevice = 0;
SDL_AudioSpec audioSpec{};
bool audioSubsystemOwned = false;

float clampFloat(float value, float low, float high)
{
    return std::max(low, std::min(high, value));
}

std::int16_t readSample(const Buffer& buffer, std::size_t frame, int channel)
{
    const std::size_t channels = buffer.format == AL_FORMAT_STEREO16 ? 2u : 1u;
    const std::size_t index = frame * channels + static_cast<std::size_t>(channel);
    return index < buffer.pcm.size() ? buffer.pcm[index] : 0;
}

std::size_t bufferFrames(const Buffer& buffer)
{
    const std::size_t channels = buffer.format == AL_FORMAT_STEREO16 ? 2u : 1u;
    if (channels == 0)
    {
        return 0;
    }
    return buffer.pcm.size() / channels;
}

void mixCallback(void* userdata, Uint8* stream, int length)
{
    (void)userdata;
    std::memset(stream, 0, static_cast<std::size_t>(length));
    if (length <= 0)
    {
        return;
    }

    const int outFrames = length / static_cast<int>(sizeof(std::int16_t) * 2);
    std::int16_t* out = reinterpret_cast<std::int16_t*>(stream);
    const double outRate = static_cast<double>(audioSpec.freq);
    if (outRate <= 0.0)
    {
        return;
    }

    // Right vector is forward x up for the listener's current orientation.
    float rightX = listenerForward[1] * listenerUp[2] - listenerForward[2] * listenerUp[1];
    float rightY = listenerForward[2] * listenerUp[0] - listenerForward[0] * listenerUp[2];
    float rightZ = listenerForward[0] * listenerUp[1] - listenerForward[1] * listenerUp[0];
    const float rightLength = std::sqrt(rightX * rightX + rightY * rightY + rightZ * rightZ);
    if (rightLength > 0.0001f)
    {
        rightX /= rightLength;
        rightY /= rightLength;
        rightZ /= rightLength;
    }

    std::lock_guard<std::mutex> lock(audioMutex);
    for (Source& source : sources)
    {
        if (!source.used || !source.playing || source.buffer == 0 || source.buffer > MaxBuffers)
        {
            continue;
        }
        const Buffer& buffer = buffers[source.buffer - 1];
        if (!buffer.used || buffer.pcm.empty() || buffer.sampleRate <= 0)
        {
            source.playing = false;
            continue;
        }

        const std::size_t frames = bufferFrames(buffer);
        if (frames == 0)
        {
            source.playing = false;
            continue;
        }

        const float dx = source.x - listenerX;
        const float dy = source.y - listenerY;
        const float dz = source.z - listenerZ;
        const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

        float attenuation = 1.0f;
        if (!source.relative && source.maxDistance > 0.0f)
        {
            const float ref = std::max(0.0f, source.referenceDistance);
            const float maxDistance = std::max(ref, source.maxDistance);
            if (distance >= maxDistance)
            {
                attenuation = 0.0f;
            }
            else if (distance > ref)
            {
                attenuation = 1.0f - (distance - ref) / (maxDistance - ref);
            }
            attenuation = clampFloat(attenuation * std::max(0.0f, source.rolloff), 0.0f, 1.0f);
        }

        float pan = 0.0f;
        if (!source.relative && distance > 0.0001f)
        {
            pan = clampFloat((dx * rightX + dy * rightY + dz * rightZ) / std::max(1.0f, distance), -1.0f, 1.0f);
        }
        const float baseGain = clampFloat(source.gain * attenuation, source.minGain, source.maxGain);
        const float leftGain = baseGain * std::sqrt(std::max(0.0f, (1.0f - pan) * 0.5f));
        const float rightGain = baseGain * std::sqrt(std::max(0.0f, (1.0f + pan) * 0.5f));

        const int channels = buffer.format == AL_FORMAT_STEREO16 ? 2 : 1;
        const double step = (static_cast<double>(buffer.sampleRate) / outRate) *
            static_cast<double>(std::max(0.01f, source.pitch));

        for (int frame = 0; frame < outFrames; ++frame)
        {
            if (source.cursor >= static_cast<double>(frames))
            {
                if (source.looping)
                {
                    source.cursor = std::fmod(source.cursor, static_cast<double>(frames));
                }
                else
                {
                    source.playing = false;
                    break;
                }
            }

            const std::size_t i0 = static_cast<std::size_t>(source.cursor);
            const std::size_t i1 = std::min(i0 + 1, frames - 1);
            const float t = static_cast<float>(source.cursor - static_cast<double>(i0));

            const float left0 = static_cast<float>(readSample(buffer, i0, 0));
            const float left1 = static_cast<float>(readSample(buffer, i1, 0));
            const float right0 = static_cast<float>(readSample(buffer, i0, channels > 1 ? 1 : 0));
            const float right1 = static_cast<float>(readSample(buffer, i1, channels > 1 ? 1 : 0));

            const float sampleLeft = left0 + (left1 - left0) * t;
            const float sampleRight = right0 + (right1 - right0) * t;

            const int mixLeft = static_cast<int>(out[frame * 2] + sampleLeft * leftGain);
            const int mixRight = static_cast<int>(out[frame * 2 + 1] + sampleRight * rightGain);
            out[frame * 2] = static_cast<std::int16_t>(std::max(-32768, std::min(32767, mixLeft)));
            out[frame * 2 + 1] = static_cast<std::int16_t>(std::max(-32768, std::min(32767, mixRight)));
            source.cursor += step;
        }
    }
}

bool validSource(ALuint id)
{
    return id > 0 && id <= MaxSources && sources[id - 1].used;
}

bool validBuffer(ALuint id)
{
    return id > 0 && id <= MaxBuffers && buffers[id - 1].used;
}

} // namespace

extern "C"
{

ALCdevice* alcOpenDevice(const ALCchar*) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (audioDevice != 0)
    {
        return reinterpret_cast<ALCdevice*>(1);
    }

    if (SDL_WasInit(SDL_INIT_AUDIO) == 0)
    {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        {
            std::fprintf(stderr, "AndroidOpenAL: SDL_InitSubSystem(audio) failed: %s\n", SDL_GetError());
            return nullptr;
        }
        audioSubsystemOwned = true;
    }

    SDL_AudioSpec desired{};
    desired.freq = 44100;
    desired.format = AUDIO_S16SYS;
    desired.channels = 2;
    desired.samples = 1024;
    desired.callback = mixCallback;

    SDL_AudioSpec obtained{};
    audioDevice = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if (audioDevice == 0)
    {
        std::fprintf(stderr, "AndroidOpenAL: SDL_OpenAudioDevice failed: %s\n", SDL_GetError());
        if (audioSubsystemOwned)
        {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            audioSubsystemOwned = false;
        }
        return nullptr;
    }

    audioSpec = obtained;
    for (Buffer& buffer : buffers)
    {
        buffer = Buffer{};
    }
    for (Source& source : sources)
    {
        source = Source{};
    }
    contextCurrent = true;
    SDL_PauseAudioDevice(audioDevice, 0);
    return reinterpret_cast<ALCdevice*>(1);
}

ALCcontext* alcCreateContext(ALCdevice* device, const ALCint*) noexcept
{
    return device != nullptr ? reinterpret_cast<ALCcontext*>(1) : nullptr;
}

ALCboolean alcMakeContextCurrent(ALCcontext* context) noexcept
{
    contextCurrent = context != nullptr;
    return contextCurrent ? ALC_TRUE : ALC_FALSE;
}

void alcDestroyContext(ALCcontext*) noexcept
{
    contextCurrent = false;
}

ALCboolean alcCloseDevice(ALCdevice*) noexcept
{
    {
        std::lock_guard<std::mutex> lock(audioMutex);
        for (Source& source : sources)
        {
            source = Source{};
        }
        for (Buffer& buffer : buffers)
        {
            buffer = Buffer{};
        }
        contextCurrent = false;
    }

    if (audioDevice != 0)
    {
        SDL_CloseAudioDevice(audioDevice);
        audioDevice = 0;
    }
    if (audioSubsystemOwned)
    {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        audioSubsystemOwned = false;
    }
    return ALC_TRUE;
}

ALenum alGetError() noexcept
{
    return AL_NO_ERROR;
}

void alGenSources(ALsizei n, ALuint* output) noexcept
{
    if (output == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    for (ALsizei i = 0; i < n; ++i)
    {
        output[i] = 0;
        for (std::size_t index = 0; index < sources.size(); ++index)
        {
            if (!sources[index].used)
            {
                sources[index] = Source{};
                sources[index].used = true;
                output[i] = static_cast<ALuint>(index + 1);
                break;
            }
        }
    }
}

void alDeleteSources(ALsizei n, const ALuint* ids) noexcept
{
    if (ids == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    for (ALsizei i = 0; i < n; ++i)
    {
        if (validSource(ids[i]))
        {
            sources[ids[i] - 1] = Source{};
        }
    }
}

void alGenBuffers(ALsizei n, ALuint* output) noexcept
{
    if (output == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    for (ALsizei i = 0; i < n; ++i)
    {
        output[i] = 0;
        for (std::size_t index = 0; index < buffers.size(); ++index)
        {
            if (!buffers[index].used)
            {
                buffers[index] = Buffer{};
                buffers[index].used = true;
                output[i] = static_cast<ALuint>(index + 1);
                break;
            }
        }
    }
}

void alDeleteBuffers(ALsizei n, const ALuint* ids) noexcept
{
    if (ids == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    for (ALsizei i = 0; i < n; ++i)
    {
        if (!validBuffer(ids[i]))
        {
            continue;
        }
        for (Source& source : sources)
        {
            if (source.buffer == ids[i])
            {
                source.playing = false;
                source.buffer = 0;
            }
        }
        buffers[ids[i] - 1] = Buffer{};
    }
}

void alBufferData(ALuint buffer, ALenum format, const ALvoid* data, ALsizei size, ALsizei samplerate) noexcept
{
    if (data == nullptr || size <= 0 || samplerate <= 0)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validBuffer(buffer))
    {
        return;
    }
    Buffer& target = buffers[buffer - 1];
    if (format != AL_FORMAT_MONO16 && format != AL_FORMAT_STEREO16)
    {
        return;
    }
    target.format = format;
    target.sampleRate = samplerate;
    const std::size_t sampleCount = static_cast<std::size_t>(size) / sizeof(std::int16_t);
    target.pcm.resize(sampleCount);
    std::memcpy(target.pcm.data(), data, sampleCount * sizeof(std::int16_t));
}

void alSourcePlay(ALuint source) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validSource(source))
    {
        return;
    }
    Source& target = sources[source - 1];
    if (target.buffer == 0 || !validBuffer(target.buffer))
    {
        return;
    }
    target.playing = true;
    target.cursor = 0.0;
}

void alSourceStop(ALuint source) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (validSource(source))
    {
        sources[source - 1].playing = false;
        sources[source - 1].cursor = 0.0;
    }
}

void alSourcei(ALuint source, ALenum pname, ALint value) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validSource(source))
    {
        return;
    }
    Source& target = sources[source - 1];
    switch (pname)
    {
        case AL_BUFFER:
            target.buffer = value > 0 ? static_cast<ALuint>(value) : 0;
            target.cursor = 0.0;
            break;
        case AL_LOOPING:
            target.looping = value != 0;
            break;
        case AL_SOURCE_RELATIVE:
            target.relative = value != 0;
            break;
        default:
            break;
    }
}

void alSourcef(ALuint source, ALenum pname, ALfloat value) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validSource(source))
    {
        return;
    }
    Source& target = sources[source - 1];
    switch (pname)
    {
        case AL_GAIN: target.gain = std::max(0.0f, value); break;
        case AL_PITCH: target.pitch = std::max(0.01f, value); break;
        case AL_MIN_GAIN: target.minGain = clampFloat(value, 0.0f, 1.0f); break;
        case AL_MAX_GAIN: target.maxGain = std::max(0.0f, value); break;
        case AL_MAX_DISTANCE: target.maxDistance = std::max(0.0f, value); break;
        case AL_ROLLOFF_FACTOR: target.rolloff = std::max(0.0f, value); break;
        case AL_REFERENCE_DISTANCE: target.referenceDistance = std::max(0.0f, value); break;
        default: break;
    }
}

void alSource3f(ALuint source, ALenum pname, ALfloat x, ALfloat y, ALfloat z) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validSource(source))
    {
        return;
    }
    Source& target = sources[source - 1];
    if (pname == AL_POSITION)
    {
        target.x = x;
        target.y = y;
        target.z = z;
    }
}

void alGetSourcei(ALuint source, ALenum pname, ALint* value) noexcept
{
    if (value == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    if (!validSource(source))
    {
        *value = 0;
        return;
    }
    const Source& target = sources[source - 1];
    if (pname == AL_SOURCE_STATE)
    {
        *value = target.playing ? AL_PLAYING : AL_STOPPED;
    }
    else if (pname == AL_BUFFER)
    {
        *value = static_cast<ALint>(target.buffer);
    }
}

void alListener3f(ALenum pname, ALfloat x, ALfloat y, ALfloat z) noexcept
{
    std::lock_guard<std::mutex> lock(audioMutex);
    if (pname == AL_POSITION)
    {
        listenerX = x;
        listenerY = y;
        listenerZ = z;
    }
}

void alListenerfv(ALenum pname, const ALfloat* values) noexcept
{
    if (values == nullptr)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(audioMutex);
    if (pname == AL_ORIENTATION)
    {
        for (int i = 0; i < 3; ++i)
        {
            listenerForward[i] = values[i];
            listenerUp[i] = values[i + 3];
        }
    }
}

void alDistanceModel(ALenum) noexcept
{
}

} // extern "C"
