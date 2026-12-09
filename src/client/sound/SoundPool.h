#pragma once

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "client/sound/SoundPoolEntry.h"
#include "util/Random.h"

namespace RevisionEngine
{

// Indexes sound entries by base name and picks random variants.
class SoundPool
{
public:
    RevisionEngine::util::Random rand;
    std::unordered_map<std::string, std::vector<SoundPoolEntry*>> nameToSoundPoolEntriesMapping;
    std::vector<SoundPoolEntry*> allSoundPoolEntries;
    int numberOfSoundPoolEntries;
    bool isGetRandomSound;

    SoundPool()
    {
        rand = RevisionEngine::util::Random();
        nameToSoundPoolEntriesMapping = std::unordered_map<std::string, std::vector<SoundPoolEntry*>>();
        allSoundPoolEntries = std::vector<SoundPoolEntry*>();
        numberOfSoundPoolEntries = 0;
        isGetRandomSound = true;
    }

    static bool isDigit(char c)
    {
        return c >= '0' && c <= '9';
    }

    static char charAt(const std::string& s, size_t index)
    {
        if (index >= s.size())
        {
            throw std::out_of_range("String index out of range");
        }
        return s[index];
    }

    static const void* toURL(const std::filesystem::path& file)
    {
        return new std::string(file.string());
    }

    SoundPoolEntry* addSound(std::string s, const std::filesystem::path& file, int dimension = 0, bool custom = false)
    {
        std::string s1 = s;
        const size_t dotIndex = s.find('.');
        if (dotIndex == std::string::npos)
        {
            throw std::out_of_range("substring");
        }
        s = s.substr(0, dotIndex);
        if (isGetRandomSound)
        {
            for (; isDigit(charAt(s, s.size() - 1)); s = s.substr(0, s.size() - 1))
            {
                // Remove trailing digits from the sound name to get the base name.
            }
        }
        std::replace(s.begin(), s.end(), '/', '.');
        if (nameToSoundPoolEntriesMapping.find(s) == nameToSoundPoolEntriesMapping.end())
        {
            nameToSoundPoolEntriesMapping[s] = std::vector<SoundPoolEntry*>();
        }
        SoundPoolEntry* soundpoolentry = new SoundPoolEntry(s1, toURL(file), dimension, custom);
        nameToSoundPoolEntriesMapping[s].push_back(soundpoolentry);
        allSoundPoolEntries.push_back(soundpoolentry);
        numberOfSoundPoolEntries++;
        return soundpoolentry;
    }

    SoundPoolEntry* getRandomSoundFromSoundPool(const std::string& s)
    {
        std::unordered_map<std::string, std::vector<SoundPoolEntry*>>::const_iterator it = nameToSoundPoolEntriesMapping.find(s);
        if (it == nameToSoundPoolEntriesMapping.end())
        {
            return NULL;
        }
        else
        {
            return it->second[rand.nextInt(static_cast<int>(it->second.size()))];
        }
    }

    SoundPoolEntry* getRandomSound()
    {
        if (allSoundPoolEntries.size() == 0)
        {
            return NULL;
        }
        else
        {
            return allSoundPoolEntries[rand.nextInt(static_cast<int>(allSoundPoolEntries.size()))];
        }
    }

    SoundPoolEntry* getRandomSoundForDimension(int dimension, bool includeCustom = true)
    {
        int count = 0;
        for (SoundPoolEntry* entry : allSoundPoolEntries)
        {
            if (entry->dimension == dimension && (includeCustom || !entry->custom))
            {
                count++;
            }
        }
        if (count == 0)
        {
            // No music for this dimension: fall back to the Overworld pool.
            dimension = 0;
            for (SoundPoolEntry* entry : allSoundPoolEntries)
            {
                if (entry->dimension == 0 && (includeCustom || !entry->custom))
                {
                    count++;
                }
            }
        }
        if (count == 0)
        {
            return NULL;
        }
        int pick = rand.nextInt(count);
        for (SoundPoolEntry* entry : allSoundPoolEntries)
        {
            if (entry->dimension == dimension && (includeCustom || !entry->custom) && pick-- == 0)
            {
                return entry;
            }
        }
        return NULL;
    }
};

} // namespace RevisionEngine
