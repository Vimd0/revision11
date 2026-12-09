#include "client/sound/SoundManager.h"

#include "client/sound/SoundPool.h"
#include "client/sound/SoundPoolEntry.h"
#include "world/entity/EntityLiving.h"
#include "locale/StringTranslate.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

#include <algorithm>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <utility>

// stb_vorbis: OGG Vorbis decoder (single-file library).
// Vendored third-party code is compiled verbatim; silence the known /W4
// noise it emits (unused/hiding locals and intentional narrowing casts).
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4456 4457 4244 4245 4701)
#endif
#define STB_VORBIS_IMPLEMENTATION
#include <stb/stb_vorbis.c>
#ifdef _MSC_VER
#pragma warning(pop)
#endif

// The bundled AL header is an OpenAL 1.0-era header that omits the 1.1
// distance-model constants. The runtime DLL is OpenAL Soft, which implements
// them (linear clamped matches paulscode's ATTENUATION_LINEAR).
// Define the missing constant if the header does not provide it.
#ifndef AL_LINEAR_DISTANCE_CLAMPED
#define AL_LINEAR_DISTANCE_CLAMPED 0xD004
#endif

namespace RevisionEngine
{

namespace
{

SoundManager::DecodedAudio decodeOggFromPath(const std::filesystem::path& path)
{
    SoundManager::DecodedAudio result{};
    // Read the entire file into a memory buffer.
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open())
    {
        std::fprintf(stderr, "SoundManager: cannot open %s\n", path.string().c_str());
        return result;
    }
    const auto fileSize = file.tellg();
    if (fileSize <= 0)
    {
        return result;
    }
    file.seekg(0, std::ios::beg);
    std::vector<unsigned char> fileData(static_cast<size_t>(fileSize));
    if (!file.read(reinterpret_cast<char*>(fileData.data()), fileSize))
    {
        std::fprintf(stderr, "SoundManager: read failed for %s\n", path.string().c_str());
        return result;
    }

    // Decode via stb_vorbis — stb_vorbis_decode_memory returns the number of
    // samples PER CHANNEL (not the interleaved length), or -1 on error.  The
    // malloc'd 'decoded' buffer contains totalSamples * channels shorts.
    int channels = 0;
    int sampleRate = 0;
    short* decoded = nullptr;
    int totalSamples = stb_vorbis_decode_memory(
        fileData.data(), static_cast<int>(fileData.size()),
        &channels, &sampleRate, &decoded);

    if (totalSamples <= 0 || decoded == nullptr)
    {
        std::fprintf(stderr, "SoundManager: OGG decode failed for %s\n", path.string().c_str());
        if (decoded) free(decoded);
        return result;
    }

    result.format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    result.sampleRate = sampleRate;
    // Copy the full interleaved PCM. Stereo files hold totalSamples * 2 shorts;
    // copying only totalSamples previously truncated every stereo sound to half
    // its duration (music/records stopped halfway through).
    result.pcmData.assign(decoded, decoded + static_cast<size_t>(totalSamples) * static_cast<size_t>(channels));
    free(decoded);
    return result;
}

// OpenAL treats multi-channel buffers as non-positional, so a stereo jukebox
// stream would ignore its 3D position and the 64-block record falloff.
// Mix interleaved stereo samples down to mono for records;
// music and SFX keep their original channel layout.
bool downmixStereoToMono(SoundManager::DecodedAudio& audio)
{
    if (audio.format != AL_FORMAT_STEREO16)
    {
        return false;
    }

    const std::size_t sampleCount = audio.pcmData.size() & ~static_cast<std::size_t>(1);
    std::vector<short> mono;
    mono.reserve(sampleCount / 2);
    for (std::size_t i = 0; i < sampleCount; i += 2)
    {
        const int left = static_cast<int>(audio.pcmData[i]);
        const int right = static_cast<int>(audio.pcmData[i + 1]);
        mono.push_back(static_cast<short>((left + right) / 2));
    }
    audio.pcmData.swap(mono);
    audio.format = AL_FORMAT_MONO16;
    return true;
}

bool startsWith(const std::string& s, const char* prefix)
{
    return s.rfind(prefix, 0) == 0;
}

constexpr float kRecordStreamingDistance = 64.0f; // Console applies a per-sound distance scaler rather than one flat falloff.

float distanceScalerForSound(const std::string& name)
{
    if (startsWith(name, "mob.enderdragon."))
    {
        return 100.0f;
    }
    if (startsWith(name, "mob.ghast."))
    {
        return 30.0f;
    }
    if (startsWith(name, "ambient.weather.thunder"))
    {
        return 10000.0f;
    }
    return 16.0f;
}

} // anonymous namespace

SoundManager::SoundManager() : alDevice(nullptr), alContext(nullptr), initialized(false), soundPoolSounds(new SoundPool()), soundPoolStreaming(new SoundPool()), soundPoolMusic(new SoundPool()), options(nullptr), latestSoundID(0), nextSoundSource(0), ticksBeforeMusic(0), currentMusicDimension(0), sourceSerial(0)
{
    rand = util::Random();
    ticksBeforeMusic = rand.nextInt(20 * 60 * 3);

    for (int i = 0; i < MAX_SOURCES; i++)
    {
        sources[i].sourceId = 0;
        sources[i].bufferId = 0;
        sources[i].active = false;
        sources[i].serial = 0;
    }
}

SoundManager::~SoundManager()
{
    closeMinecraft();
    delete soundPoolSounds;
    delete soundPoolStreaming;
    delete soundPoolMusic;
}

void SoundManager::initOpenAL()
{
    alDevice = alcOpenDevice(nullptr);
    if (!alDevice)
    {
        std::fprintf(stderr, "SoundManager: alcOpenDevice failed\n");
        return;
    }
    alContext = alcCreateContext(alDevice, nullptr);
    if (!alContext)
    {
        std::fprintf(stderr, "SoundManager: alcCreateContext failed\n");
        alcCloseDevice(alDevice);
        alDevice = nullptr;
        return;
    }
    alcMakeContextCurrent(alContext);

    // Pre-allocate MAX_SOURCES OpenAL sources.
    ALuint srcIds[MAX_SOURCES];
    alGenSources(MAX_SOURCES, srcIds);
    if (alGetError() != AL_NO_ERROR)
    {
        std::fprintf(stderr, "SoundManager: alGenSources failed\n");
        alcDestroyContext(alContext);
        alcCloseDevice(alDevice);
        alContext = nullptr;
        alDevice = nullptr;
        return;
    }
    for (int i = 0; i < MAX_SOURCES; i++)
    {
        sources[i].sourceId = srcIds[i];
        sources[i].bufferId = 0;
        sources[i].active = false;
        alSource3f(sources[i].sourceId, AL_POSITION, 0.0f, 0.0f, 0.0f);
        alSource3f(sources[i].sourceId, AL_VELOCITY, 0.0f, 0.0f, 0.0f);
        alSource3f(sources[i].sourceId, AL_DIRECTION, 0.0f, 0.0f, 0.0f);
        alSourcef(sources[i].sourceId, AL_GAIN, 1.0f);
        alSourcef(sources[i].sourceId, AL_PITCH, 1.0f);
    }

    // Default listener orientation: looking down -Z, up is +Y.
    alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
    alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);
    ALfloat orient[6] = {0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f};
    alListenerfv(AL_ORIENTATION, orient);

    // Use LINEAR (clamped) distance attenuation, matching paulscode's
    // ATTENUATION_LINEAR: full volume at the source, then a linear fade to
    // silence at the max distance. The OpenAL default is INVERSE_DISTANCE,
    // which makes sounds inaudible far too quickly and produces the wrong
    // volume/distance behaviour.
    alDistanceModel(AL_LINEAR_DISTANCE_CLAMPED);

    initialized = true;
}

void SoundManager::shutdownOpenAL()
{
    if (!initialized) return;

    // Stop and delete all sources + any attached buffers.
    for (int i = 0; i < MAX_SOURCES; i++)
    {
        if (sources[i].sourceId != 0)
        {
            alSourceStop(sources[i].sourceId);
            if (sources[i].bufferId != 0)
            {
                alDeleteBuffers(1, &sources[i].bufferId);
            }
        }
    }
    ALuint srcIds[MAX_SOURCES];
    for (int i = 0; i < MAX_SOURCES; i++)
    {
        srcIds[i] = sources[i].sourceId;
    }
    alDeleteSources(MAX_SOURCES, srcIds);

    if (alContext)
    {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(alContext);
        alContext = nullptr;
    }
    if (alDevice)
    {
        alcCloseDevice(alDevice);
        alDevice = nullptr;
    }
    initialized = false;
}

void SoundManager::addSound(const std::string& name, const std::filesystem::path& file, int dimension)
{
    soundPoolSounds->addSound(name, file, dimension);
}

void SoundManager::addStreaming(const std::string& name, const std::filesystem::path& file)
{
    soundPoolStreaming->addSound(name, file);
}

void SoundManager::addMusic(const std::string& name, const std::filesystem::path& file, int dimension, bool custom)
{
    soundPoolMusic->addSound(name, file, dimension, custom);
}

static bool isAllowedMusicTrack(const std::string& stem, std::initializer_list<const char*> allowed)
{
    for (const char* name : allowed)
    {
        if (stem == name)
        {
            return true;
        }
    }
    return false;
}

bool isMenuTrailerTrack(const std::string& name)
{
    return name == "trailer1" || name == "trailer2";
}

void SoundManager::loadSoundsFromDirectory(const std::filesystem::path& soundDir, std::unordered_set<std::string>* seen)
{
    if (!std::filesystem::exists(soundDir) || !std::filesystem::is_directory(soundDir))
    {
        std::printf("SoundManager: sound directory not found: %s\n", soundDir.string().c_str());
        std::fflush(stdout);
        return;
    }

    int soundCount = 0;
    int musicCount = 0;
    int recordCount = 0;

    // Recursively iterate all .ogg files under soundDir.
    for (const auto& entry : std::filesystem::recursive_directory_iterator(soundDir))
    {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".ogg") continue;

        // Compute the path relative to soundDir using forward slashes.
        std::string relPath;
        std::error_code ec;
        auto rel = std::filesystem::relative(entry.path(), soundDir, ec);
        if (!ec)
        {
            relPath = rel.generic_string();
        }
        else
        {
            relPath = entry.path().filename().generic_string();
        }
        // Across resource roots, a higher-priority root wins: skip files whose
        // relative path was already registered from an earlier root.
        if (seen != nullptr)
        {
            if (!seen->insert(relPath).second)
            {
                continue;
            }
        }
        if (relPath.rfind("music/game/", 0) == 0)
        {
            const std::string musicName = relPath.substr(11);
            // Music tracks are whitelisted: only the known overworld / nether /
            // end tracks below are loaded. Any other file in music/game (including
            // anything in an unexpected subfolder) is skipped completely.
            const std::filesystem::path rest(musicName);
            const std::string stem = rest.stem().string();
            const std::string folder = rest.parent_path().generic_string();

            // Tag the track with its dimension so each dimension can play its
            // own playlist: nether/ -> -1, end/ -> 1, everything else -> 0.
            // Vimdo tracks are custom content: they only enter the queue while
            // the "Custom Music" option is on (enforced at selection time).
            int dimension = 0;
            bool custom = false;
            bool allowed;
            if (folder.empty())
            {
                // Overworld
                allowed = isAllowedMusicTrack(stem, {"calm1", "calm2", "calm3", "hal1", "hal2", "hal3", "hal4", "nuance1", "nuance2", "piano1", "piano2", "piano3"});
            }
            else if (folder == "nether")
            {
                // Nether
                dimension = -1;
                allowed = isAllowedMusicTrack(stem, {"nether1", "nether2"});
            }
            else if (folder == "end")
            {
                // End
                dimension = 1;
                allowed = isAllowedMusicTrack(stem, {"end"});
            }
            else if (folder == "vimdo")
            {
                // Vimdo
                dimension = 0;
                custom = true;
                allowed = isAllowedMusicTrack(stem, {"vimcalm1", "vimhal1", "vimhal2", "vimhal3", "vimpiano1", "vimpiano2"});
            }
            else if (folder == "vimdo/menu")
            {
                // Title-screen trailers: not music, so they never enter the
                // rotation; playMenuTrailer() plays one on demand.
                if (isMenuTrailerTrack(stem))
                {
                    menuTrailerFiles.push_back(entry.path());
                }
                allowed = false;
            }
            else
            {
                allowed = false;
            }

            if (allowed)
            {
                addMusic(musicName, entry.path(), dimension, custom);
                musicCount++;
            }
        }
        else if (relPath.rfind("records/", 0) == 0)
        {
            std::string recName = relPath.substr(8);
            addStreaming(recName, entry.path());
            recordCount++;
        }
        else
        {
            addSound(relPath, entry.path());
            soundCount++;
        }
    }
}

int SoundManager::getTotalSoundCount() const
{
    int total = 0;
    if (soundPoolSounds) total += soundPoolSounds->numberOfSoundPoolEntries;
    if (soundPoolStreaming) total += soundPoolStreaming->numberOfSoundPoolEntries;
    if (soundPoolMusic) total += soundPoolMusic->numberOfSoundPoolEntries;
    return total;
}

void SoundManager::loadSoundSettings(util::GameSettings* opts)
{
    soundPoolStreaming->isGetRandomSound = false;
    options = opts;
    if (!initialized && (opts == nullptr || opts->soundVolume != 0.0f || opts->musicVolume != 0.0f))
    {
        initOpenAL();
    }
    // After OpenAL is up, scan the audio/ directories across every resource root
    // (bundled custom resources first, then the AppData game assets).
    std::unordered_set<std::string> seenSoundPaths;
    for (const std::string& audioDir : StringTranslate::resourceSearchDirs("audio"))
    {
        loadSoundsFromDirectory(audioDir, &seenSoundPaths);
    }
}

void SoundManager::onSoundOptionsChanged()
{
    if (!initialized && options != nullptr &&
        (options->soundVolume != 0.0f || options->musicVolume != 0.0f))
    {
        initOpenAL();
    }
    if (initialized && options != nullptr)
    {
        if (options->musicVolume == 0.0f)
        {
            // Stop background music.
            alSourceStop(sources[BGMUSIC_SOURCE].sourceId);
        }
        else
        {
            alSourcef(sources[BGMUSIC_SOURCE].sourceId, AL_GAIN, options->musicVolume);
        }
    }
}

void SoundManager::closeMinecraft()
{
    // The decoder may still be running; join it before the OpenAL context and
    // the pool entries it reads are torn down.
    if (musicDecodeThread.joinable())
    {
        musicDecodeThread.join();
    }
    musicDecode.reset();
    currentMusicAudio.reset();
    if (initialized)
    {
        shutdownOpenAL();
    }
}

int SoundManager::acquireSource(const std::string& name)
{
    // Console parity: at most MAX_SAME_SOUNDS_PLAYING copies of one sound may be
    // alive at once. Once the cap is reached the oldest copy of that name is
    // recycled, so a burst of identical sounds cannot starve the rest of the pool.
    int sameNameCount = 0;
    int oldestSameName = -1;
    for (int i = SOUND_SOURCE_BASE; i < SOUND_SOURCE_BASE + SOUND_SOURCE_COUNT; i++)
    {
        if (sources[i].active && isSourcePlaying(i) && sources[i].name == name)
        {
            sameNameCount++;
            if (oldestSameName < 0 || sources[i].serial < sources[oldestSameName].serial)
            {
                oldestSameName = i;
            }
        }
    }
    if (sameNameCount >= MAX_SAME_SOUNDS_PLAYING && oldestSameName >= 0)
    {
        int idx = oldestSameName;
        if (sources[idx].bufferId != 0)
        {
            alSourceStop(sources[idx].sourceId);
            alSourcei(sources[idx].sourceId, AL_BUFFER, 0);
            alDeleteBuffers(1, &sources[idx].bufferId);
            sources[idx].bufferId = 0;
        }
        sources[idx].name = name;
        sources[idx].active = true;
        sources[idx].serial = ++sourceSerial;
        return idx;
    }

    // Cycle through the SFX source pool. Java allocates a fresh source for every
    // sound (up to 256) and never stops a still-playing one, so a sound always
    // runs to completion. Match that by reusing a free/finished source first and
    // only stopping a live source when every pool slot is busy.
    int skip = 0;
    for (; skip < SOUND_SOURCE_COUNT; skip++)
    {
        int cand = SOUND_SOURCE_BASE + ((nextSoundSource + skip) % SOUND_SOURCE_COUNT);
        if (!sources[cand].active || !isSourcePlaying(cand))
        {
            int idx = cand;
            nextSoundSource += skip + 1;
            // Free the previous occupant of this slot (already stopped/done, or a
            // leftover buffer that reached AL_STOPPED).
            if (sources[idx].bufferId != 0)
            {
                alSourceStop(sources[idx].sourceId);
                alSourcei(sources[idx].sourceId, AL_BUFFER, 0);
                alDeleteBuffers(1, &sources[idx].bufferId);
                sources[idx].bufferId = 0;
            }
            sources[idx].name = name;
            sources[idx].active = true;
            sources[idx].serial = ++sourceSerial;
            return idx;
        }
    }

    // All SOUND_SOURCE_COUNT slots are busy playing; rotate and reclaim the
    // oldest so new sounds are never dropped.
    int idx = SOUND_SOURCE_BASE + (nextSoundSource % SOUND_SOURCE_COUNT);
    nextSoundSource++;
    alSourceStop(sources[idx].sourceId);
    if (sources[idx].bufferId != 0)
    {
        alSourcei(sources[idx].sourceId, AL_BUFFER, 0);
        alDeleteBuffers(1, &sources[idx].bufferId);
        sources[idx].bufferId = 0;
    }
    sources[idx].name = name;
    sources[idx].active = true;
    sources[idx].serial = ++sourceSerial;
    return idx;
}

void SoundManager::stopSource(int index)
{
    if (index < 0 || index >= MAX_SOURCES) return;
    alSourceStop(sources[index].sourceId);
    if (sources[index].bufferId != 0)
    {
        alDeleteBuffers(1, &sources[index].bufferId);
        sources[index].bufferId = 0;
    }
    sources[index].active = false;
}

bool SoundManager::isSourcePlaying(int index)
{
    if (index < 0 || index >= MAX_SOURCES) return false;
    ALint state;
    alGetSourcei(sources[index].sourceId, AL_SOURCE_STATE, &state);
    return state == AL_PLAYING || state == AL_PAUSED;
}

void SoundManager::func_338_a(EntityLiving* entity, float partialTicks)
{
    if (!initialized || options == nullptr || options->soundVolume == 0.0f) return;
    if (entity == nullptr) return;

    float yaw = entity->prevRotationYaw + (entity->rotationYaw - entity->prevRotationYaw) * partialTicks;
    double x = entity->prevPosX + (entity->posX - entity->prevPosX) * static_cast<double>(partialTicks);
    double y = entity->prevPosY + (entity->posY - entity->prevPosY) * static_cast<double>(partialTicks);
    double z = entity->prevPosZ + (entity->posZ - entity->prevPosZ) * static_cast<double>(partialTicks);

    float radYaw = util::MathHelper::cos(-yaw * 0.01745329f - 3.141593f);
    float sinYaw = util::MathHelper::sin(-yaw * 0.01745329f - 3.141593f);
    float fx = -sinYaw;
    float fy = 0.0f;
    float fz = -radYaw;
    // Up vector is always (0, 1, 0).
    float ux = 0.0f;
    float uy = 1.0f;
    float uz = 0.0f;

    alListener3f(AL_POSITION, static_cast<ALfloat>(x), static_cast<ALfloat>(y), static_cast<ALfloat>(z));
    ALfloat orient[6] = {fx, fy, fz, ux, uy, uz};
    alListenerfv(AL_ORIENTATION, orient);

    // Reclaim SFX sources that finished playing so acquireSource reuses them
    // instead of stealing a live source. music/streaming are managed separately.
    for (int i = SOUND_SOURCE_BASE; i < SOUND_SOURCE_BASE + SOUND_SOURCE_COUNT; i++)
    {
        if (sources[i].active && !isSourcePlaying(i))
        {
            sources[i].active = false;
            if (sources[i].bufferId != 0)
            {
                alSourcei(sources[i].sourceId, AL_BUFFER, 0);
                alDeleteBuffers(1, &sources[i].bufferId);
                sources[i].bufferId = 0;
            }
        }
    }
}

void SoundManager::playSound(const std::string& name, float x, float y, float z, float volume, float pitch)
{
    if (!initialized || options == nullptr || options->soundVolume == 0.0f) return;

    SoundPoolEntry* entry = soundPoolSounds->getRandomSoundFromSoundPool(name);
    if (entry == nullptr || volume <= 0.0f) return;

    REV11_LOG_DEBUG("Playing sound %s at (%f, %f, %f)\n", name.c_str(), x, y, z);

    // Decode the OGG file referenced by the SoundPoolEntry. The pool stores
    // the original file string as soundUrl (void* pointing to a std::string*).
    const std::string* filePath = static_cast<const std::string*>(entry->soundUrl);
    if (filePath == nullptr || filePath->empty()) return;

    DecodedAudio audio = decodeOggFromPath(std::filesystem::path(*filePath));
    if (audio.pcmData.empty()) return;

    // Acquire a source from the positional-sound pool.
    int idx = acquireSource(name);
    ALuint src = sources[idx].sourceId;

    // Create and fill an AL buffer.
    ALuint buf;
    alGenBuffers(1, &buf);
    alBufferData(buf, audio.format, audio.pcmData.data(), static_cast<ALsizei>(audio.pcmData.size() * sizeof(short)), audio.sampleRate);
    sources[idx].bufferId = buf;
    alSourcei(src, AL_BUFFER, buf);

    // Positional properties.
    alSource3f(src, AL_POSITION, x, y, z);
    alSource3f(src, AL_VELOCITY, 0.0f, 0.0f, 0.0f);
    alSourcei(src, AL_SOURCE_RELATIVE, AL_FALSE);
    alSourcei(src, AL_LOOPING, AL_FALSE);

    // Distance model: attenuation factor 2, max distance 16 * volume
    // under the LINEAR_DISTANCE model reproduces paulscode's
    // ATTENUATION_LINEAR: volume fades linearly from full at distance 0 to silence at maxDist.
    alSourcef(src, AL_MAX_DISTANCE, distanceScalerForSound(name));
    alSourcef(src, AL_ROLLOFF_FACTOR, 1.0f);
    alSourcef(src, AL_REFERENCE_DISTANCE, 0.0f);

    // Pitch from the caller (e.g. randomised step sound pitch).
    alSourcef(src, AL_PITCH, pitch);

    // Volume: capped to [0..1] after scaling, then multiplied by the global
    float vol = volume;
    if (vol > 1.0f) vol = 1.0f;
    alSourcef(src, AL_GAIN, vol * options->soundVolume);

    alSourcePlay(src);
}

void SoundManager::playStreaming(const std::string& name, float x, float y, float z, float volume, float pitch)
{
    (void)pitch;
    if (!initialized || options == nullptr || options->musicVolume == 0.0f) return;

    if (isSourcePlaying(STREAMING_SOURCE))
    {
        alSourceStop(sources[STREAMING_SOURCE].sourceId);
    }
    if (name.empty()) return;

    SoundPoolEntry* entry = soundPoolStreaming->getRandomSoundFromSoundPool(name);
    if (entry == nullptr || volume <= 0.0f) return;

    REV11_LOG_DEBUG("Playing streaming %s at (%f, %f, %f)\n", name.c_str(), x, y, z);

    const std::string* filePath = static_cast<const std::string*>(entry->soundUrl);
    if (filePath == nullptr || filePath->empty()) return;

    DecodedAudio audio = decodeOggFromPath(std::filesystem::path(*filePath));
    if (audio.pcmData.empty()) return;

    // Jukebox records must be mono so OpenAL spatializes the
    // source and applies the 64-block linear falloff.
    if (downmixStereoToMono(audio))
    {
        REV11_LOG_DEBUG("Downmixed stereo record %s to mono for positional audio\n", name.c_str());
    }

    int idx = STREAMING_SOURCE;
    ALuint src = sources[idx].sourceId;

    // Clean up previous buffer (detach before delete so a finished/still-bound
    // buffer cannot keep the source from accepting a new one).
    if (sources[idx].bufferId != 0)
    {
        alSourcei(src, AL_BUFFER, 0);
        alDeleteBuffers(1, &sources[idx].bufferId);
        sources[idx].bufferId = 0;
    }

    ALuint buf;
    alGenBuffers(1, &buf);
    alBufferData(buf, audio.format, audio.pcmData.data(), static_cast<ALsizei>(audio.pcmData.size() * sizeof(short)), audio.sampleRate);
    sources[idx].bufferId = buf;
    sources[idx].active = true;
    sources[idx].name = "streaming";
    alSourcei(src, AL_BUFFER, buf);

    alSource3f(src, AL_POSITION, x, y, z);
    alSource3f(src, AL_VELOCITY, 0.0f, 0.0f, 0.0f);
    alSourcei(src, AL_SOURCE_RELATIVE, AL_FALSE);
    alSourcei(src, AL_LOOPING, AL_FALSE);
    alSourcef(src, AL_MAX_DISTANCE, kRecordStreamingDistance);
    alSourcef(src, AL_ROLLOFF_FACTOR, 1.0f);
    alSourcef(src, AL_REFERENCE_DISTANCE, 0.0f);
    alSourcef(src, AL_MIN_GAIN, 0.0f);
    alSourcef(src, AL_MAX_GAIN, 1.0f);
    alSourcef(src, AL_PITCH, 1.0f);

    alSourcef(src, AL_GAIN, volume * options->musicVolume);

    alSourcePlay(src);

    // Stop background music while streaming plays.
    if (isSourcePlaying(BGMUSIC_SOURCE))
    {
        alSourceStop(sources[BGMUSIC_SOURCE].sourceId);
    }
}

void SoundManager::playSoundFX(const std::string& name, float volume, float pitch)
{
    if (!initialized || options == nullptr || options->soundVolume == 0.0f) return;

    SoundPoolEntry* entry = soundPoolSounds->getRandomSoundFromSoundPool(name);
    if (entry == nullptr) return;

    REV11_LOG_DEBUG("Playing sound FX %s\n", name.c_str());

    const std::string* filePath = static_cast<const std::string*>(entry->soundUrl);
    if (filePath == nullptr || filePath->empty()) return;

    DecodedAudio audio = decodeOggFromPath(std::filesystem::path(*filePath));
    if (audio.pcmData.empty()) return;

    int idx = acquireSource(name);
    ALuint src = sources[idx].sourceId;

    ALuint buf;
    alGenBuffers(1, &buf);
    alBufferData(buf, audio.format, audio.pcmData.data(), static_cast<ALsizei>(audio.pcmData.size() * sizeof(short)), audio.sampleRate);
    sources[idx].bufferId = buf;
    alSourcei(src, AL_BUFFER, buf);

    alSource3f(src, AL_POSITION, 0.0f, 0.0f, 0.0f);
    alSourcei(src, AL_SOURCE_RELATIVE, AL_TRUE);
    alSourcei(src, AL_LOOPING, AL_FALSE);
    alSourcef(src, AL_MAX_DISTANCE, 0.0f);
    alSourcef(src, AL_ROLLOFF_FACTOR, 0.0f);
    alSourcef(src, AL_REFERENCE_DISTANCE, 0.0f);

    alSourcef(src, AL_PITCH, pitch);

    float vol = volume;
    if (vol > 1.0f) vol = 1.0f;
    vol *= 0.25f;
    alSourcef(src, AL_GAIN, vol * options->soundVolume);

    alSourcePlay(src);
}

void SoundManager::playRandomMusicIfReady(int dimension)
{
    if (!initialized || options == nullptr || options->musicVolume == 0.0f) return;

    // When the player changes dimension, stop the current track
    // so the new dimension's playlist can take over.
    if (dimension != currentMusicDimension)
    {
        currentMusicDimension = dimension;
        if (isSourcePlaying(BGMUSIC_SOURCE))
        {
            stopSource(BGMUSIC_SOURCE);
        }
        // Let the new dimension's playlist start promptly instead of 
        // waiting out the previous track's delay timer.
        ticksBeforeMusic = 0;
    }

    // Don't start new music if music or streaming is already playing
    if (isSourcePlaying(BGMUSIC_SOURCE) || isSourcePlaying(STREAMING_SOURCE)) return;

    if (musicDecode != nullptr)
    {
        std::shared_ptr<DecodedAudio> decoded;
        std::string name;
        {
            std::lock_guard<std::mutex> lock(musicDecode->mutex);
            if (!musicDecode->ready)
            {
                return;
            }
            decoded = musicDecode->audio;
            name = musicDecode->name;
        }
        if (musicDecodeThread.joinable())
        {
            musicDecodeThread.join();
        }
        musicDecode.reset();

        if (decoded == nullptr)
        {
            // The file failed to decode; let the next tick pick another one.
            ticksBeforeMusic = 0;
            return;
        }
        playMusicAudio(name, decoded);
        return;
    }

    if (options->musicDelay && ticksBeforeMusic > 0)
    {
        ticksBeforeMusic--;
        return;
    }

    SoundPoolEntry* entry = soundPoolMusic->getRandomSoundForDimension(dimension, options->customMusic);
    if (entry == nullptr) return;

    REV11_LOG_DEBUG("Playing music %s\n", entry->soundName.c_str());

    // Reset the music timer to a random value between 0 and 3 minutes (20 ticks per second).
    // When the Music Delay setting is off, the next track is scheduled immediately.
    ticksBeforeMusic = options->musicDelay ? rand.nextInt(20 * 60 * 3) : 0;

    const std::string* filePath = static_cast<const std::string*>(entry->soundUrl);
    if (filePath == nullptr || filePath->empty()) return;

    // A repeat of the track that is already decoded starts immediately;
    // anything else is decoded on a worker thread and started when ready.
    if (currentMusicAudio != nullptr && currentMusicName == entry->soundName)
    {
        playMusicAudio(entry->soundName, currentMusicAudio);
        return;
    }
    startMusicDecode(entry->soundName, std::filesystem::path(*filePath));
}

void SoundManager::playMenuTrailer()
{
    if (!initialized || options == nullptr || options->musicVolume == 0.0f) return;
    if (menuTrailerFiles.empty()) return;

    // The trailer supersedes whatever is playing right now:
    // background music and a jukebox record both stop immediately.
    menuTrailerActive = false;
    stopSource(BGMUSIC_SOURCE);
    if (isSourcePlaying(STREAMING_SOURCE))
    {
        alSourceStop(sources[STREAMING_SOURCE].sourceId);
    }

    // A standard track that was still decoding must not start over the trailer.
    if (musicDecodeThread.joinable())
    {
        musicDecodeThread.join();
    }
    musicDecode.reset();

    const std::filesystem::path& file = menuTrailerFiles[rand.nextInt(static_cast<int>(menuTrailerFiles.size()))];
    REV11_LOG_DEBUG("Playing menu trailer %s\n", file.filename().string().c_str());

    // No extra wait once the clip ends: the rotation can pick its next track straight away.
    ticksBeforeMusic = 0;
    startMusicDecode(file.stem().string(), file);
}

void SoundManager::stopMenuTrailer()
{
    // A trailer still being decoded never started; drop it.
    if (musicDecode != nullptr)
    {
        bool pendingTrailer = false;
        {
            std::lock_guard<std::mutex> lock(musicDecode->mutex);
            pendingTrailer = isMenuTrailerTrack(musicDecode->name);
        }
        if (pendingTrailer)
        {
            if (musicDecodeThread.joinable())
            {
                musicDecodeThread.join();
            }
            musicDecode.reset();
        }
    }

    if (menuTrailerActive)
    {
        stopSource(BGMUSIC_SOURCE);
        menuTrailerActive = false;
    }

    // Let the standard rotation start its next track promptly.
    ticksBeforeMusic = 0;
}

void SoundManager::startMusicDecode(const std::string& name, const std::filesystem::path& file)
{
    if (musicDecodeThread.joinable())
    {
        musicDecodeThread.join();
    }

    auto state = std::make_shared<MusicDecode>();
    state->name = name;
    musicDecode = state;
    musicDecodeThread = std::thread([state, file]()
    {
        DecodedAudio decoded = decodeOggFromPath(file);
        std::lock_guard<std::mutex> lock(state->mutex);
        if (!decoded.pcmData.empty())
        {
            state->audio = std::make_shared<DecodedAudio>(std::move(decoded));
        }
        state->ready = true;
    });
}

void SoundManager::playMusicAudio(const std::string& name, const std::shared_ptr<DecodedAudio>& audio)
{
    if (!initialized || options == nullptr || audio == nullptr || audio->pcmData.empty())
    {
        return;
    }

    currentMusicAudio = audio;
    currentMusicName = name;
    menuTrailerActive = isMenuTrailerTrack(name);

    int idx = BGMUSIC_SOURCE;
    ALuint src = sources[idx].sourceId;

    // Reset the source cleanly before (re)binding a new buffer. A source that
    // finished an older one-shot buffer must be unbound before its buffer is
    // deleted, otherwise rebinding may fail and the next scheduled track never
    // plays (music keeps shuffling a gap but stays silent afterwards).
    alSourceStop(src);
    if (sources[idx].bufferId != 0)
    {
        alSourcei(src, AL_BUFFER, 0);
        alDeleteBuffers(1, &sources[idx].bufferId);
        sources[idx].bufferId = 0;
    }

    ALuint buf;
    alGenBuffers(1, &buf);
    alBufferData(buf, audio->format, audio->pcmData.data(), static_cast<ALsizei>(audio->pcmData.size() * sizeof(short)), audio->sampleRate);
    sources[idx].bufferId = buf;
    sources[idx].active = true;
    sources[idx].name = name;
    alSourcei(src, AL_BUFFER, buf);

    alSource3f(src, AL_POSITION, 0.0f, 0.0f, 0.0f);
    alSourcei(src, AL_SOURCE_RELATIVE, AL_TRUE);
    alSourcei(src, AL_LOOPING, AL_FALSE);
    alSourcef(src, AL_PITCH, 1.0f);
    alSourcef(src, AL_GAIN, options->musicVolume);

    alSourcePlay(src);
}

} // namespace RevisionEngine

