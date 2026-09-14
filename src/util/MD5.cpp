#include "util/MD5.h"

namespace RevisionEngine::util
{

namespace
{

const std::array<std::uint32_t, 64> K = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
    0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
    0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
    0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
    0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
    0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};

const std::array<int, 64> S = {
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
};

std::uint32_t rotl(std::uint32_t x, int c)
{
    return (x << c) | (x >> (32 - c));
}

} // namespace

std::array<std::uint8_t, 16> MD5::digest(const std::string& input)
{
    std::vector<std::uint8_t> msg(input.begin(), input.end());

    const std::uint64_t bitLen = static_cast<std::uint64_t>(msg.size()) * 8ULL;
    msg.push_back(0x80);
    while (msg.size() % 64 != 56)
    {
        msg.push_back(0x00);
    }
    for (int i = 0; i < 8; i++)
    {
        msg.push_back(static_cast<std::uint8_t>((bitLen >> (8 * i)) & 0xffULL));
    }

    std::uint32_t a0 = 0x67452301;
    std::uint32_t b0 = 0xefcdab89;
    std::uint32_t c0 = 0x98badcfe;
    std::uint32_t d0 = 0x10325476;

    for (std::size_t offset = 0; offset < msg.size(); offset += 64)
    {
        std::array<std::uint32_t, 16> m{};
        for (int i = 0; i < 16; i++)
        {
            m[static_cast<std::size_t>(i)] =
                static_cast<std::uint32_t>(msg[offset + static_cast<std::size_t>(4 * i)]) |
                (static_cast<std::uint32_t>(msg[offset + static_cast<std::size_t>(4 * i + 1)]) << 8) |
                (static_cast<std::uint32_t>(msg[offset + static_cast<std::size_t>(4 * i + 2)]) << 16) |
                (static_cast<std::uint32_t>(msg[offset + static_cast<std::size_t>(4 * i + 3)]) << 24);
        }

        std::uint32_t a = a0;
        std::uint32_t b = b0;
        std::uint32_t c = c0;
        std::uint32_t d = d0;

        for (int i = 0; i < 64; i++)
        {
            std::uint32_t f = 0;
            std::uint32_t g = 0;
            if (i < 16)
            {
                f = (b & c) | (~b & d);
                g = static_cast<std::uint32_t>(i);
            }
            else if (i < 32)
            {
                f = (d & b) | (~d & c);
                g = static_cast<std::uint32_t>((5 * i + 1) % 16);
            }
            else if (i < 48)
            {
                f = b ^ c ^ d;
                g = static_cast<std::uint32_t>((3 * i + 5) % 16);
            }
            else
            {
                f = c ^ (b | ~d);
                g = static_cast<std::uint32_t>((7 * i) % 16);
            }
            f = f + a + K[static_cast<std::size_t>(i)] + m[g];
            a = d;
            d = c;
            c = b;
            b = b + rotl(f, S[static_cast<std::size_t>(i)]);
        }

        a0 += a;
        b0 += b;
        c0 += c;
        d0 += d;
    }

    std::array<std::uint8_t, 16> out{};
    const std::uint32_t values[4] = { a0, b0, c0, d0 };
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            out[static_cast<std::size_t>(i * 4 + j)] = static_cast<std::uint8_t>((values[i] >> (8 * j)) & 0xffU);
        }
    }
    return out;
}

std::string MD5::bigIntegerHex(const std::vector<std::uint8_t>& bytes)
{
    std::size_t start = 0;
    while (start < bytes.size() && bytes[start] == 0)
    {
        start++;
    }
    if (start == bytes.size())
    {
        return "0";
    }
    static const char* HEX = "0123456789abcdef";
    std::string out;
    out.reserve((bytes.size() - start) * 2);
    const int firstHi = bytes[start] >> 4;
    const int firstLo = bytes[start] & 0x0f;
    if (firstHi != 0)
    {
        out.push_back(HEX[firstHi]);
    }
    out.push_back(HEX[firstLo]);
    for (std::size_t i = start + 1; i < bytes.size(); i++)
    {
        out.push_back(HEX[bytes[i] >> 4]);
        out.push_back(HEX[bytes[i] & 0x0f]);
    }
    return out;
}

std::string MD5::md5Hex(const std::string& input)
{
    const std::array<std::uint8_t, 16> d = digest(input);
    return bigIntegerHex(std::vector<std::uint8_t>(d.begin(), d.end()));
}

} // namespace RevisionEngine::util
