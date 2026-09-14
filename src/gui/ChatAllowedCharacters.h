#pragma once

#include <fstream>
#include <iterator>
#include <string>

namespace RevisionEngine
{

class ChatAllowedCharacters
{
public:
    static std::string getAllowedCharacters();

    inline static const std::string allowedCharacters = getAllowedCharacters();
    inline static const char allowedCharactersArray[15] = { '/', '\n', '\r', '\t', '\0', '\f', '`', '?', '*', '\\', '<', '>', '|', '"', ':' };

    ChatAllowedCharacters()
    {
    }
};

inline std::string ChatAllowedCharacters::getAllowedCharacters()
{
    std::string s = "";
    try
    {
        std::ifstream bufferedreader("resource/font.txt", std::ios::binary);
        if (bufferedreader)
        {
            std::string data((std::istreambuf_iterator<char>(bufferedreader)), std::istreambuf_iterator<char>());
            size_t i = 0;
            while (i < data.size())
            {
                size_t j = i;
                while (j < data.size() && data[j] != '\n' && data[j] != '\r')
                {
                    j++;
                }
                size_t next = j + 1;
                if (j < data.size() && data[j] == '\r' && next < data.size() && data[next] == '\n')
                {
                    next++;
                }
                if (next > data.size())
                {
                    next = data.size();
                }
                std::string s2 = data.substr(i, j - i);
                if (s2.compare(0, 1, "#") != 0)
                {
                    s = s + s2;
                }
                i = next;
            }
        }
    }
    catch (...)
    {
    }
    return s;
}

} // namespace RevisionEngine
