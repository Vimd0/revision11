#include "renderer/FontRenderer.h"

#include "gui/ChatAllowedCharacters.h"
#include "common/ImageData.h"
#include "renderer/RenderEngine.h"
#include "renderer/TexturePackBase.h"

#include "platform/GL.h"
#include "util/GameSettings.h"

#include <cctype>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <vector>

namespace RevisionEngine
{

namespace
{

const int kMaxAllowedPosition = 223;

std::vector<std::string> javaSplit(const std::string& s, char delim)
{
    std::vector<std::string> tokens;
    std::size_t start = 0;
    for (std::size_t i = 0; i <= s.size(); i++)
    {
        if (i == s.size() || s[i] == delim)
        {
            tokens.push_back(s.substr(start, i - start));
            start = i + 1;
        }
    }
    while (!tokens.empty() && tokens.back().empty())
    {
        tokens.pop_back();
    }
    return tokens;
}

int decodeUtf8(const std::string& s, std::size_t i, int* advance);

int allowedCharIndex(int codePoint)
{
    if (codePoint < 0 || codePoint > 0xFFFF)
    {
        return -1;
    }
    const std::string& s = ChatAllowedCharacters::allowedCharacters;
    std::size_t index = 0;
    for (std::size_t p = 0; p < s.size(); index++)
    {
        int advance = 1;
        const int decoded = decodeUtf8(s, p, &advance);
        if (decoded == codePoint)
        {
            return static_cast<int>(index) <= kMaxAllowedPosition ? static_cast<int>(index) : -1;
        }
        p += static_cast<std::size_t>(advance);
    }
    return -1;
}

// Java String.trim(): strips leading/trailing chars <= ' '.
std::string javaTrim(const std::string& s)
{
    std::size_t a = 0;
    std::size_t b = s.size();
    while (a < b && static_cast<unsigned char>(s[a]) <= ' ')
    {
        a++;
    }
    while (b > a && static_cast<unsigned char>(s[b - 1]) <= ' ')
    {
        b--;
    }
    return s.substr(a, b - a);
}

int decodeUtf8(const std::string& s, std::size_t i, int* advance)
{
    const unsigned char c0 = static_cast<unsigned char>(s[i]);
    if (c0 < 0x80)
    {
        *advance = 1;
        return c0;
    }
    std::size_t n = 0;
    unsigned int cp = 0;
    if ((c0 & 0xE0) == 0xC0)
    {
        n = 2;
        cp = c0 & 0x1F;
    }
    else if ((c0 & 0xF0) == 0xE0)
    {
        n = 3;
        cp = c0 & 0x0F;
    }
    else if ((c0 & 0xF8) == 0xF0)
    {
        n = 4;
        cp = c0 & 0x07;
    }
    else
    {
        *advance = 1;
        return c0;
    }
    if (i + n > s.size())
    {
        *advance = 1;
        return c0;
    }
    for (std::size_t j = 1; j < n; j++)
    {
        const unsigned char bj = static_cast<unsigned char>(s[i + j]);
        if ((bj & 0xC0) != 0x80)
        {
            *advance = 1;
            return c0;
        }
        cp = (cp << 6) | (bj & 0x3F);
    }
    if (cp > 0xFFFF)
    {
        cp = 0xFFFD;
    }
    *advance = static_cast<int>(n);
    return static_cast<int>(cp);
}

int allowedCharCount()
{
    const std::string& s = ChatAllowedCharacters::allowedCharacters;
    std::size_t count = 0;
    for (std::size_t p = 0; p < s.size(); )
    {
        int advance = 1;
        decodeUtf8(s, p, &advance);
        p += static_cast<std::size_t>(advance);
        if (count >= static_cast<std::size_t>(kMaxAllowedPosition) + 1)
        {
            break;
        }
        count++;
    }
    return static_cast<int>(count);
}

} // namespace

FontRenderer::FontRenderer(util::GameSettings* gamesettings, const std::string& s, RenderEngine* renderengine, bool flag) : fontTextureName(0), FONT_HEIGHT(8), field_41064_c(), field_44038_h(0), field_44039_i(renderengine), field_46126_j(0.0f), field_46127_k(0.0f), field_44037_j(flag), field_46125_m(false)
{
    std::shared_ptr<std::vector<unsigned char>> fontbytes = TexturePackBase::readResource(s);
    if (fontbytes == nullptr)
    {
        throw std::runtime_error("font texture not found: " + s);
    }
    std::shared_ptr<std::vector<unsigned char>> glyphbytes = TexturePackBase::readResource("/font/glyph_sizes.bin");
    if (glyphbytes != nullptr)
    {
        const std::size_t n = glyphbytes->size() < 0x10000 ? glyphbytes->size() : 0x10000;
        for (std::size_t i = 0; i < n; i++)
        {
            field_44036_e[i] = static_cast<signed char>((*glyphbytes)[i]);
        }
    }
    std::shared_ptr<ImageData> bufferedimage = ImageData::load(fontbytes->data(), fontbytes->size());
    if (bufferedimage == nullptr)
    {
        throw std::runtime_error("font texture decode failed: " + s);
    }
    const int i = bufferedimage->width;
    const int j = bufferedimage->height;
    const int cellRows = j / 8;
    std::vector<int> ai(static_cast<std::size_t>(i * j));
    bufferedimage->getRGB(ai.data());
    for (int k = 0; k < 512; k++)
    {
        const int i1 = k % 16;
        const int k1 = k / 16;
        int i2 = 7;
        if (k1 < cellRows)
        {
            for (;;)
            {
                if (i2 < 0)
                {
                    break;
                }
                const int k2 = i1 * 8 + i2;
                bool flag1 = true;
                for (int j3 = 0; j3 < 8 && flag1; j3++)
                {
                    const int l3 = (k1 * 8 + j3) * i;
                    const int j4 = ai[k2 + l3] & 0xff;
                    if (j4 > 0)
                    {
                        flag1 = false;
                    }
                }
                if (!flag1)
                {
                    break;
                }
                i2--;
            }
        }
        else
        {
            i2 = -2;
        }
        if (k == 32)
        {
            i2 = 2;
        }
        charWidth[k] = i2 + 2;
    }

    fontTextureName = renderengine->allocateAndSetupTexture(bufferedimage);
    for (int l = 0; l < 32; l++)
    {
        const int j1 = (l >> 3 & 1) * 85;
        int l1 = (l >> 2 & 1) * 170 + j1;
        int j2 = (l >> 1 & 1) * 170 + j1;
        int l2 = (l >> 0 & 1) * 170 + j1;
        if (l == 6)
        {
            l1 += 85;
        }
        if (gamesettings->anaglyph)
        {
            const int i3 = (l1 * 30 + j2 * 59 + l2 * 11) / 100;
            const int k3 = (l1 * 30 + j2 * 70) / 100;
            const int i4 = (l1 * 30 + l2 * 70) / 100;
            l1 = i3;
            j2 = k3;
            l2 = i4;
        }
        if (l >= 16)
        {
            l1 /= 4;
            j2 /= 4;
            l2 /= 4;
        }
        field_44035_g[l] = (l1 & 0xff) << 16 | (j2 & 0xff) << 8 | l2 & 0xff;
    }
}

void FontRenderer::func_44031_a(int i)
{
    const float f = static_cast<float>((i % 16) * 8);
    const float f1 = static_cast<float>((i / 16) * 8);
    if (field_44038_h != fontTextureName)
    {
        glBindTexture(3553, fontTextureName);
        field_44038_h = fontTextureName;
    }
    const float f2 = static_cast<float>(charWidth[i]) - 0.01f;
    glBegin(5);
    glTexCoord2f(f / 128.0f, f1 / 128.0f);
    glVertex3f(field_46126_j, field_46127_k, 0.0f);
    glTexCoord2f(f / 128.0f, (f1 + 7.99f) / 128.0f);
    glVertex3f(field_46126_j, field_46127_k + 7.99f, 0.0f);
    glTexCoord2f((f + f2) / 128.0f, f1 / 128.0f);
    glVertex3f(field_46126_j + f2, field_46127_k, 0.0f);
    glTexCoord2f((f + f2) / 128.0f, (f1 + 7.99f) / 128.0f);
    glVertex3f(field_46126_j + f2, field_46127_k + 7.99f, 0.0f);
    glEnd();
    field_46126_j += static_cast<float>(charWidth[i]);
}

void FontRenderer::func_44030_b(int i)
{
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "/font/glyph_%02X.png", i);
    std::shared_ptr<std::vector<unsigned char>> bytes = TexturePackBase::readResource(buffer);
    if (bytes == nullptr)
    {
        throw std::runtime_error("glyph page not found: " + std::string(buffer));
    }
    std::shared_ptr<ImageData> bufferedimage = ImageData::load(bytes->data(), bytes->size());
    if (bufferedimage == nullptr)
    {
        throw std::runtime_error("glyph page decode failed: " + std::string(buffer));
    }
    field_44034_f[i] = field_44039_i->allocateAndSetupTexture(bufferedimage);
    field_44038_h = field_44034_f[i];
}

void FontRenderer::func_44033_a(int c)
{
    if (field_44036_e[c] == 0)
    {
        return;
    }
    const int i = c / 256;
    if (field_44034_f[i] == 0)
    {
        func_44030_b(i);
    }
    if (field_44038_h != field_44034_f[i])
    {
        glBindTexture(3553, field_44034_f[i]);
        field_44038_h = field_44034_f[i];
    }
    const int j = static_cast<int>(static_cast<unsigned int>(static_cast<int>(field_44036_e[c])) >> 4);
    const int k = field_44036_e[c] & 0xf;
    const float f = static_cast<float>(j);
    const float f1 = static_cast<float>(k + 1);
    const float f2 = static_cast<float>((c % 16) * 16) + f;
    const float f3 = static_cast<float>(((c & 0xff) / 16) * 16);
    const float f4 = f1 - f - 0.02f;
    glBegin(5);
    glTexCoord2f(f2 / 256.0f, f3 / 256.0f);
    glVertex3f(field_46126_j, field_46127_k, 0.0f);
    glTexCoord2f(f2 / 256.0f, (f3 + 15.98f) / 256.0f);
    glVertex3f(field_46126_j, field_46127_k + 7.99f, 0.0f);
    glTexCoord2f((f2 + f4) / 256.0f, f3 / 256.0f);
    glVertex3f(field_46126_j + f4 / 2.0f, field_46127_k, 0.0f);
    glTexCoord2f((f2 + f4) / 256.0f, (f3 + 15.98f) / 256.0f);
    glVertex3f(field_46126_j + f4 / 2.0f, field_46127_k + 7.99f, 0.0f);
    glEnd();
    field_46126_j += (f1 - f) / 2.0f + 1.0f;
}

void FontRenderer::drawStringWithShadow(const std::string& s, int i, int j, int k)
{
    std::string s1 = field_46125_m ? func_46121_b(s) : s;
    renderString(s1, i + 1, j + 1, k, true);
    renderString(s1, i, j, k, false);
}

void FontRenderer::drawString(const std::string& s, int i, int j, int k)
{
    std::string s1 = field_46125_m ? func_46121_b(s) : s;
    renderString(s1, i, j, k, false);
}

std::string FontRenderer::func_46121_b(const std::string& s)
{
    // java.text.Bidi reordering is not part of the port; this returns the string unchanged.
    return s;
}

void FontRenderer::func_44029_a(const std::string& s, bool flag)
{
    bool flag1 = false;
    for (std::size_t i = 0; i < s.size(); )
    {
        int advance = 1;
        const int c = decodeUtf8(s, i, &advance);
        if (c == 0xA7 && i + 1 < s.size())
        {
            int j = static_cast<int>(std::string("0123456789abcdefk").find(static_cast<char>(std::tolower(static_cast<unsigned char>(s[i + 1])))));
            if (j == 16)
            {
                flag1 = true;
            }
            else
            {
                flag1 = false;
                if (j < 0 || j > 15)
                {
                    j = 15;
                }
                if (flag)
                {
                    j += 16;
                }
                const int l = field_44035_g[j];
                glColor3f(static_cast<float>(l >> 16) / 255.0f, static_cast<float>(l >> 8 & 0xff) / 255.0f, static_cast<float>(l & 0xff) / 255.0f);
            }
            i += 2;
            continue;
        }
        int k = allowedCharIndex(c);
        if (flag1 && k > 0)
        {
            int i1;
            do
            {
                i1 = field_41064_c.nextInt(allowedCharCount());
            } while (charWidth[k + 32] != charWidth[i1 + 32]);
            k = i1;
        }
        if (c == ' ')
        {
            field_46126_j += 4.0f;
            i += advance;
            continue;
        }
        if (k > 0)
        {
            func_44031_a(k + 32);
        }
        else
        {
            func_44033_a(c);
        }
        i += advance;
    }
}

void FontRenderer::renderString(const std::string& s, int i, int j, int k, bool flag)
{
    field_44038_h = 0;
    if ((k & 0xfc000000) == 0)
    {
        k |= 0xff000000;
    }
    if (flag)
    {
        k = (k & 0xfcfcfc) >> 2 | k & 0xff000000;
    }
    glColor4f(static_cast<float>(k >> 16 & 0xff) / 255.0f, static_cast<float>(k >> 8 & 0xff) / 255.0f, static_cast<float>(k & 0xff) / 255.0f, static_cast<float>(k >> 24 & 0xff) / 255.0f);
    field_46126_j = static_cast<float>(i);
    field_46127_k = static_cast<float>(j);
    func_44029_a(s, flag);
}

int FontRenderer::getStringWidth(const std::string& s)
{
    int i = 0;
    for (std::size_t j = 0; j < s.size(); )
    {
        int advance = 1;
        const int c = decodeUtf8(s, j, &advance);
        if (c == 0xA7)
        {
            j += 2;
            continue;
        }
        int k = allowedCharIndex(c);
        if (k >= 0)
        {
            i += charWidth[k + 32];
            j += advance;
            continue;
        }
        if (field_44036_e[c] == 0)
        {
            j += advance;
            continue;
        }
        int l = field_44036_e[c] >> 4;
        int i1 = field_44036_e[c] & 0xf;
        if (i1 > 7)
        {
            i1 = 15;
            l = 0;
        }
        i1++;
        i += (i1 - l) / 2 + 1;
        j += advance;
    }
    return i;
}

void FontRenderer::drawSplitString(const std::string& s, int i, int j, int k, int l)
{
    std::string s1 = field_46125_m ? func_46121_b(s) : s;
    func_46124_b(s1, i, j, k, l);
}

void FontRenderer::func_46124_b(const std::string& s, int i, int j, int k, int l)
{
    func_46122_b(s, i, j, k, l, false);
}

void FontRenderer::func_40609_a(const std::string& s, int i, int j, int k, int l, bool flag)
{
    std::string s1 = field_46125_m ? func_46121_b(s) : s;
    func_46122_b(s1, i, j, k, l, flag);
}

void FontRenderer::func_46122_b(const std::string& s, int i, int j, int k, int l, bool flag)
{
    std::vector<std::string> as = javaSplit(s, '\n');
    if (as.size() > 1)
    {
        for (int i1 = 0; i1 < static_cast<int>(as.size()); i1++)
        {
            func_46124_b(as[i1], i, j, k, l);
            j += splitStringWidth(as[i1], k);
        }
        return;
    }
    std::vector<std::string> as1 = javaSplit(s, ' ');
    int j1 = 0;
    std::string s1 = "";
    do
    {
        if (j1 >= static_cast<int>(as1.size()))
        {
            break;
        }
        std::string s2;
        for (s2 = s1 + as1[j1++] + " "; j1 < static_cast<int>(as1.size()) && getStringWidth(s2 + as1[j1]) < k; s2 = s2 + as1[j1++] + " ")
        {
        }
        int k1;
        for (; getStringWidth(s2) > k; s2 = s1 + s2.substr(k1))
        {
            for (k1 = 0; getStringWidth(s2.substr(0, k1 + 1)) <= k; k1++)
        {
            }
            if (javaTrim(s2.substr(0, k1)).length() <= 0)
            {
                continue;
            }
            const std::string s3 = s2.substr(0, k1);
            const std::size_t lastA7 = s3.find_last_of(static_cast<char>(0xA7));
            if (lastA7 != std::string::npos && lastA7 + 1 < s3.size())
            {
                std::string append;
                append += static_cast<char>(0xA7);
                append += s3[lastA7 + 1];
                s1 = append;
            }
            renderString(s3, i, j, l, flag);
            j += FONT_HEIGHT;
        }

        if (getStringWidth(javaTrim(s2)) > 0)
        {
            const std::size_t lastA7 = s2.find_last_of(static_cast<char>(0xA7));
            if (lastA7 != std::string::npos && lastA7 + 1 < s2.size())
            {
                std::string append;
                append += static_cast<char>(0xA7);
                append += s2[lastA7 + 1];
                s1 = append;
            }
            renderString(s2, i, j, l, flag);
            j += FONT_HEIGHT;
        }
    }
    while (true);
}

int FontRenderer::splitStringWidth(const std::string& s, int i)
{
    std::vector<std::string> as = javaSplit(s, '\n');
    if (as.size() > 1)
    {
        int j = 0;
        for (int k = 0; k < static_cast<int>(as.size()); k++)
        {
            j += splitStringWidth(as[k], i);
        }
        return j;
    }
    std::vector<std::string> as1 = javaSplit(s, ' ');
    int l = 0;
    int i1 = 0;
    do
    {
        if (l >= static_cast<int>(as1.size()))
        {
            break;
        }
        std::string s1;
        for (s1 = as1[l++] + " "; l < static_cast<int>(as1.size()) && getStringWidth(s1 + as1[l]) < i; s1 = s1 + as1[l++] + " ")
        {
        }
        int j1;
        for (; getStringWidth(s1) > i; s1 = s1.substr(j1))
        {
            for (j1 = 0; getStringWidth(s1.substr(0, j1 + 1)) <= i; j1++)
        {
            }
            if (javaTrim(s1.substr(0, j1)).length() > 0)
            {
                i1 += FONT_HEIGHT;
            }
        }

        if (javaTrim(s1).length() > 0)
        {
            i1 += FONT_HEIGHT;
        }
    }
    while (true);
    if (i1 < FONT_HEIGHT)
    {
        i1 += FONT_HEIGHT;
    }
    return i1;
}

void FontRenderer::func_44032_a(bool flag)
{
    field_44037_j = flag;
}

void FontRenderer::func_46123_b(bool flag)
{
    field_46125_m = flag;
}

} // namespace RevisionEngine
