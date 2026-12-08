#pragma once

#include <AL/al.h>
#include <AL/alc.h>

#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "util/Random.h"

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class EntityLiving;
class SoundPool;

class SoundManager
{
public:
    SoundManager();
    ~SoundManager();

    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    void loadSoundSettings(util::GameSettings* options);

    // Total number of sound entries registered across all three pools.
    int getTotalSoundCount() const;

    void onSoundOptionsChanged();

    void closeMinecraft();

    // register sound files by category.
    void addSound(const std::string& name, const std::filesystem::path& file, int dimension = 0);
    void addStreaming(const std::string& name, const std::filesystem::path& file);
    void addMusic(const std::string& name, const std::filesystem::path& file, int dimension = 0, bool custom = false);

    // Registers every .ogg under soundDir. When scanning several resource roots
    // (bundled first, AppData second), pass the same `seen` set so a sound with
    // the same relative path is only registered from the highest-priority root.
    void loadSoundsFromDirectory(const std::filesystem::path& soundDir, std::unordered_set<std::string>* seen = nullptr);

    void playRandomMusicIfReady(int dimension = 0);

    void playMenuTrailer();
    void stopMenuTrailer();

    // from the player entity. Called every frame in the render loop under
    // Profiler "sound".
    void func_338_a(EntityLiving* entity, float partialTicks);

    void playStreaming(const std::string& name, float x, float y, float z, float volume, float pitch);

    void playSound(const std::string& name, float x, float y, float z, float volume, float pitch);

    // portal trigger, etc.).
    void playSoundFX(const std::string& name, float volume, float pitch);

    // Decoded PCM audio buffer (all data decoded from OGG at load time).
    // Public so decode helpers can reference the type.
    struct DecodedAudio
    {
        std::vector<short> pcmData;
        ALenum format;
        ALsizei sampleRate;
    };

private:
    // Per-source tracking for the fixed AL source pool.
    struct AudioSource
    {
        ALuint sourceId;
        ALuint bufferId;
        std::string name;
        bool active;
        unsigned long long serial;
    };

    void initOpenAL();
    void shutdownOpenAL();
    DecodedAudio decodeOggFile(const std::filesystem::path& path);
    DecodedAudio decodeWavFile(const std::filesystem::path& path);
    int acquireSource(const std::string& name);
    void stopSource(int index);
    bool isSourcePlaying(int index);

    static const int MAX_SOURCES = 32;
    static const int BGMUSIC_SOURCE = 0;
    static const int STREAMING_SOURCE = 1;
    static const int SOUND_SOURCE_BASE = 2;
    static const int SOUND_SOURCE_COUNT = 24;
    // SoundEngine::MAX_SAME_SOUNDS_PLAYING - how many copies of one sound may
    // be alive in the SFX pool at the same time.
    static const int MAX_SAME_SOUNDS_PLAYING = 8;

    ALCdevice* alDevice;
    ALCcontext* alContext;
    bool initialized;

    SoundPool* soundPoolSounds;
    SoundPool* soundPoolStreaming;
    SoundPool* soundPoolMusic;

    util::GameSettings* options;

    AudioSource sources[MAX_SOURCES];
    int latestSoundID;
    int nextSoundSource;
    unsigned long long sourceSerial;

    // Music scheduler
    int ticksBeforeMusic;
    int currentMusicDimension;
    util::Random rand;

    std::vector<std::filesystem::path> menuTrailerFiles;
    bool menuTrailerActive = false;

    struct MusicDecode
    {
        std::mutex mutex;
        std::shared_ptr<DecodedAudio> audio;
        std::string name;
        bool ready = false;
    };
    std::shared_ptr<MusicDecode> musicDecode;
    std::shared_ptr<DecodedAudio> currentMusicAudio;
    std::string currentMusicName;
    std::thread musicDecodeThread;

    void startMusicDecode(const std::string& name, const std::filesystem::path& file);
    void playMusicAudio(const std::string& name, const std::shared_ptr<DecodedAudio>& audio);
};

} // namespace RevisionEngine

