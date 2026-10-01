#pragma once

#include <cstddef>
#include <string>

namespace RevisionEngine::utf8
{

inline std::size_t sequenceLength(unsigned char lead)
{
    if ((lead & 0xE0) == 0xC0)
    {
        return 2;
    }
    if ((lead & 0xF0) == 0xE0)
    {
        return 3;
    }
    if ((lead & 0xF8) == 0xF0)
    {
        return 4;
    }
    return 1;
}

inline int codePointCount(const std::string& s, std::size_t from, std::size_t to)
{
    if (from > s.size())
    {
        from = s.size();
    }
    if (to > s.size())
    {
        to = s.size();
    }
    if (to <= from)
    {
        return 0;
    }
    int count = 0;
    for (std::size_t i = from; i < to;)
    {
        i += sequenceLength(static_cast<unsigned char>(s[i]));
        count++;
    }
    return count;
}

inline int length(const std::string& s)
{
    return codePointCount(s, 0, s.size());
}

inline std::size_t nextBoundary(const std::string& s, std::size_t pos)
{
    if (pos >= s.size())
    {
        return s.size();
    }
    std::size_t next = pos + sequenceLength(static_cast<unsigned char>(s[pos]));
    if (next > s.size())
    {
        next = s.size();
    }
    return next;
}

inline std::size_t prevBoundary(const std::string& s, std::size_t pos)
{
    if (pos <= 0)
    {
        return 0;
    }
    if (pos > s.size())
    {
        return s.size();
    }
    std::size_t i = pos - 1;
    // Skip continuation bytes (0b10xxxxxx) to land on a lead byte.
    while (i > 0 && (static_cast<unsigned char>(s[i]) & 0xC0) == 0x80)
    {
        i--;
    }
    return i;
}

inline std::size_t snapToBoundary(const std::string& s, std::size_t pos)
{
    if (pos > s.size())
    {
        pos = s.size();
    }
    while (pos > 0 && (static_cast<unsigned char>(s[pos]) & 0xC0) == 0x80)
    {
        pos--;
    }
    return pos;
}

inline std::size_t advance(const std::string& s, std::size_t pos, int count)
{
    if (pos > s.size())
    {
        pos = s.size();
    }
    if (count >= 0)
    {
        for (int k = 0; k < count && pos < s.size(); k++)
        {
            pos += sequenceLength(static_cast<unsigned char>(s[pos]));
        }
        if (pos > s.size())
        {
            pos = s.size();
        }
    }
    else
    {
        for (int k = 0; k < -count && pos > 0; k++)
        {
            pos = prevBoundary(s, pos);
        }
    }
    return pos;
}

inline int codePointAt(const std::string& s, std::size_t pos, std::size_t* advance = nullptr)
{
    if (advance != nullptr)
    {
        *advance = 1;
    }
    if (pos >= s.size())
    {
        return 0;
    }
    const unsigned char c0 = static_cast<unsigned char>(s[pos]);
    if (c0 < 0x80)
    {
        return c0;
    }
    const std::size_t n = sequenceLength(c0);
    if (n == 1 || pos + n > s.size())
    {
        return c0;
    }
    unsigned int cp = 0;
    switch (n)
    {
        case 2: cp = c0 & 0x1F; break;
        case 3: cp = c0 & 0x0F; break;
        default: cp = c0 & 0x07; break;
    }
    for (std::size_t j = 1; j < n; j++)
    {
        const unsigned char bj = static_cast<unsigned char>(s[pos + j]);
        if ((bj & 0xC0) != 0x80)
        {
            return c0;
        }
        cp = (cp << 6) | (bj & 0x3F);
    }
    if (advance != nullptr)
    {
        *advance = n;
    }
    return static_cast<int>(cp);
}

// Append one code point to out as UTF-8 (1-4 byte form).
inline void appendCodePoint(std::string& out, int cp)
{
    if (cp < 0x80)
    {
        out.push_back(static_cast<char>(cp));
    }
    else if (cp < 0x800)
    {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else if (cp < 0x10000)
    {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else
    {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

} // namespace RevisionEngine::utf8
