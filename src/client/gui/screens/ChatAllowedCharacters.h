#pragma once

#include "util/json/J_JdomParser.h"
#include "util/json/J_JsonNode.h"
#include "util/json/J_JsonRootNode.h"
#include "locale/StringTranslate.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace RevisionEngine
{

// Supplies the character set allowed in chat and text fields.
class ChatAllowedCharacters
{
public:
    static std::string loadAllowedCharacters();

    static const std::string& getAllowedCharacters()
    {
        static const std::string allowedCharacters = loadAllowedCharacters();
        return allowedCharacters;
    }

    inline static const char allowedCharactersArray[15] = { '/', '\n', '\r', '\t', '\0', '\f', '`', '?', '*', '\\', '<', '>', '|', '"', ':' };

    static bool isAllowedCharacter(const int par0)
    {
        return par0 != 167 && (getAllowedCharacters().find(static_cast<char>(par0)) != std::string::npos || par0 > 32);
    }

    // Java ChatAllowedCharacters.filerAllowedCharacters (sic): drops every
    // character for which isAllowedCharacter is false.
    static std::string filerAllowedCharacters(const std::string& par0Str)
    {
        std::string out;
        out.reserve(par0Str.size());
        for (std::size_t i = 0; i < par0Str.size();)
        {
            // Decode one UTF-8 code point
            const unsigned char c0 = static_cast<unsigned char>(par0Str[i]);
            std::size_t advance = 1;
            int var5 = c0;
            if (c0 >= 0xC2 && c0 < 0xE0 && i + 1 < par0Str.size())
            {
                advance = 2;
                var5 = ((c0 & 0x1F) << 6) | (par0Str[i + 1] & 0x3F);
            }
            else if (c0 >= 0xE0 && c0 < 0xF0 && i + 2 < par0Str.size())
            {
                advance = 3;
                var5 = ((c0 & 0x0F) << 12) | ((par0Str[i + 1] & 0x3F) << 6) | (par0Str[i + 2] & 0x3F);
            }
            else if (c0 >= 0xF0 && c0 < 0xF8 && i + 3 < par0Str.size())
            {
                advance = 4;
                var5 = ((c0 & 0x07) << 18) | ((par0Str[i + 1] & 0x3F) << 12) | ((par0Str[i + 2] & 0x3F) << 6) | (par0Str[i + 3] & 0x3F);
            }
            i += advance;
            if (isAllowedCharacter(var5))
            {
                if (var5 < 0x80)
                {
                    out.push_back(static_cast<char>(var5));
                }
                else if (var5 < 0x800)
                {
                    out.push_back(static_cast<char>(0xC0 | (var5 >> 6)));
                    out.push_back(static_cast<char>(0x80 | (var5 & 0x3F)));
                }
                else
                {
                    out.push_back(static_cast<char>(0xE0 | (var5 >> 12)));
                    out.push_back(static_cast<char>(0x80 | ((var5 >> 6) & 0x3F)));
                    out.push_back(static_cast<char>(0x80 | (var5 & 0x3F)));
                }
            }
        }
        return out;
    }

    static const std::vector<int>& allowedCodepoints()
    {
        static const std::vector<int> cps = []
        {
            std::vector<int> out;
            const std::string& s = getAllowedCharacters();
            for (std::size_t i = 0; i < s.size();)
            {
                const unsigned char c0 = static_cast<unsigned char>(s[i]);
                std::size_t advance = 1;
                int cp = c0;
                if (c0 >= 0xC2 && c0 < 0xE0 && i + 1 < s.size())
                {
                    advance = 2;
                    cp = ((c0 & 0x1F) << 6) | (s[i + 1] & 0x3F);
                }
                else if (c0 >= 0xE0 && c0 < 0xF0 && i + 2 < s.size())
                {
                    advance = 3;
                    cp = ((c0 & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F);
                }
                else if (c0 >= 0xF0 && c0 < 0xF8 && i + 3 < s.size())
                {
                    advance = 4;
                    cp = ((c0 & 0x07) << 18) | ((s[i + 1] & 0x3F) << 12) | ((s[i + 2] & 0x3F) << 6) | (s[i + 3] & 0x3F);
                }
                i += advance;
                out.push_back(cp);
            }
            return out;
        }();
        return cps;
    }

    static int indexOfCodepoint(const int par0)
    {
        const std::vector<int>& cps = allowedCodepoints();
        for (std::size_t i = 0; i < cps.size(); i++)
        {
            if (cps[i] == par0)
            {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    ChatAllowedCharacters()
    {
    }
};

inline std::string ChatAllowedCharacters::loadAllowedCharacters()
{
    std::string s = "";
    try
    {
        std::ifstream bufferedreader(StringTranslate::resourcePath("font.json"), std::ios::binary);
        if (bufferedreader)
        {
            std::string data((std::istreambuf_iterator<char>(bufferedreader)), std::istreambuf_iterator<char>());
            J_JdomParser jdomparser;
            J_JsonRootNode* j_jsonrootnode = jdomparser.parse(data);
            J_JsonNodeList lines = j_jsonrootnode->getElements();
            for (J_JsonNode* j_jsonnode : lines)
            {
                if (j_jsonnode != nullptr && j_jsonnode->getType() == EnumJsonNodeType::STRING)
                {
                    s += j_jsonnode->getText();
                }
            }
        }
    }
    catch (...)
    {
    }
    return s;
}

} // namespace RevisionEngine
