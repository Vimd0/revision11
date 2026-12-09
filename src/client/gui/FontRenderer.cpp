#include "client/gui/FontRenderer.h"

#include "client/gui/screens/ChatAllowedCharacters.h"
#include "util/ImageData.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "client/skins/TexturePackBase.h"

#include "platform/GL.h"
#include "client/GameSettings.h"
#include "util/Utf8.h"

#include <cstdio>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace RevisionEngine
{

namespace
{

std::string glyphTexturePath(int page)
{
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "/font/glyph_%02X.png", page);
    return buffer;
}

int decodeUtf8At(const std::string& s, std::size_t i, std::size_t* advance)
{
    return utf8::codePointAt(s, i, advance);
}

std::size_t sectionSignLength(const std::string& s, std::size_t i)
{
    if (i >= s.size())
    {
        return 0;
    }
    const unsigned char c = static_cast<unsigned char>(s[i]);
    if (c == 0xA7)
    {
        return 1;
    }
    if (c == 0xC2 && i + 1 < s.size() && static_cast<unsigned char>(s[i + 1]) == 0xA7)
    {
        return 2;
    }
    return 0;
}

// Reads a "section sign + code" pair at i. total covers both the sign and the
// code character. Returns false when there is no complete pair.
bool readFormatCode(const std::string& s, std::size_t i, char& code, std::size_t& total)
{
    const std::size_t sign = sectionSignLength(s, i);
    if (sign == 0 || i + sign >= s.size())
    {
        return false;
    }
    std::size_t advance = 1;
    const int cp = decodeUtf8At(s, i + sign, &advance);
    code = (cp >= 0 && cp < 128) ? static_cast<char>(cp) : '\0';
    total = sign + advance;
    return true;
}

char lowerFormatCode(char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

} // namespace

FontRenderer::FontRenderer(util::GameSettings* gamesettings, const std::string& s, RenderEngine* renderengine, bool flag) : fontTextureName(0), FONT_HEIGHT(9), field_41064_c(), fontTexturePath(s), renderEngine(renderengine), posX(0.0f), posY(0.0f), unicodeFlag(flag), bidiFlag(false), red(0.0f), green(0.0f), blue(0.0f), alpha(0.0f), textColor(0), randomStyle(false), boldStyle(false), italicStyle(false), underlineStyle(false), strikethroughStyle(false)
{
    readFontData();

    std::shared_ptr<std::vector<unsigned char>> fontbytes = TexturePackBase::readResource(s);
    if (fontbytes == nullptr)
    {
        throw std::runtime_error("font texture not found: " + s);
    }
    std::shared_ptr<ImageData> bufferedimage = ImageData::load(fontbytes->data(), fontbytes->size());
    if (bufferedimage == nullptr)
    {
        throw std::runtime_error("font texture decode failed: " + s);
    }
    fontTextureName = renderEngine->allocateAndSetupTexture(bufferedimage);

    for (int var5 = 0; var5 < 32; ++var5)
    {
        int var6 = (var5 >> 3 & 1) * 85;
        int var7 = (var5 >> 2 & 1) * 170 + var6;
        int var8 = (var5 >> 1 & 1) * 170 + var6;
        int var9 = (var5 >> 0 & 1) * 170 + var6;

        if (var5 == 6)
        {
            var7 += 85;
        }

        if (gamesettings->anaglyph)
        {
            int var10 = (var7 * 30 + var8 * 59 + var9 * 11) / 100;
            int var11 = (var7 * 30 + var8 * 70) / 100;
            int var12 = (var7 * 30 + var9 * 70) / 100;
            var7 = var10;
            var8 = var11;
            var9 = var12;
        }

        if (var5 >= 16)
        {
            var7 /= 4;
            var8 /= 4;
            var9 /= 4;
        }

        colorCode[var5] = (var7 & 255) << 16 | (var8 & 255) << 8 | var9 & 255;
    }
}

void FontRenderer::readFontData()
{
    readGlyphSizes();
    readFontTexture(fontTexturePath);
}

void FontRenderer::readFontTexture(const std::string& s)
{
    std::shared_ptr<std::vector<unsigned char>> fontbytes = TexturePackBase::readResource(s);
    if (fontbytes == nullptr)
    {
        throw std::runtime_error("font texture not found: " + s);
    }
    std::shared_ptr<ImageData> bufferedimage = ImageData::load(fontbytes->data(), fontbytes->size());
    if (bufferedimage == nullptr)
    {
        throw std::runtime_error("font texture decode failed: " + s);
    }

    const int var3 = bufferedimage->width;
    const int var4 = bufferedimage->height;
    std::vector<int> var5(static_cast<std::size_t>(var3 * var4));
    bufferedimage->getRGB(var5.data());

    for (int var6 = 0; var6 < 256; ++var6)
    {
        const int var7 = var6 % 16;
        const int var8 = var6 / 16;
        int var9 = 7;

        for (;;)
        {
            if (var9 >= 0)
            {
                const int var10 = var7 * 8 + var9;
                bool var11 = true;

                for (int var12 = 0; var12 < 8 && var11; ++var12)
                {
                    const int var13 = (var8 * 8 + var12) * var3;
                    const int var14 = var5[static_cast<std::size_t>(var10 + var13)] & 255;

                    if (var14 > 0)
                    {
                        var11 = false;
                    }
                }

                if (var11)
                {
                    --var9;
                    continue;
                }
            }

            if (var6 == 32)
            {
                var9 = 2;
            }

            charWidth[var6] = var9 + 2;
            break;
        }
    }
}

void FontRenderer::readGlyphSizes()
{
    std::shared_ptr<std::vector<unsigned char>> glyphbytes = TexturePackBase::readResource("/font/glyph_sizes.bin");
    if (glyphbytes == nullptr)
    {
        throw std::runtime_error("glyph_sizes.bin not found");
    }
    const std::size_t n = glyphbytes->size() < sizeof(glyphWidth) ? glyphbytes->size() : sizeof(glyphWidth);
    for (std::size_t i = 0; i < n; i++)
    {
        glyphWidth[i] = (*glyphbytes)[i];
    }
}

float FontRenderer::renderCharAtPos(int par1, int par2, bool par3)
{
    return par2 == 32 ? 4.0f : (par1 > 0 && !unicodeFlag ? renderDefaultChar(par1 + 32, par3) : renderUnicodeChar(par2, par3));
}

float FontRenderer::renderDefaultChar(int par1, bool par2)
{
    const float var3 = static_cast<float>(par1 % 16 * 8);
    const float var4 = static_cast<float>(par1 / 16 * 8);
    const float var5 = par2 ? 1.0f : 0.0f;
    // Java: this.renderEngine.bindTexture(this.fontTextureName) — the shared
    // engine cache decides whether a real bind is needed.
    renderEngine->bindTexture(fontTextureName);
    const float var6 = static_cast<float>(charWidth[par1]) - 0.01f;
    glBegin(5);
    glTexCoord2f(var3 / 128.0f, var4 / 128.0f);
    glVertex3f(posX + var5, posY, 0.0f);
    glTexCoord2f(var3 / 128.0f, (var4 + 7.99f) / 128.0f);
    glVertex3f(posX - var5, posY + 7.99f, 0.0f);
    glTexCoord2f((var3 + var6) / 128.0f, var4 / 128.0f);
    glVertex3f(posX + var6 + var5, posY, 0.0f);
    glTexCoord2f((var3 + var6) / 128.0f, (var4 + 7.99f) / 128.0f);
    glVertex3f(posX + var6 - var5, posY + 7.99f, 0.0f);
    glEnd();
    return static_cast<float>(charWidth[par1]);
}

void FontRenderer::loadGlyphTexture(int par1)
{
    const std::string var2 = glyphTexturePath(par1);
    std::shared_ptr<std::vector<unsigned char>> bytes = TexturePackBase::readResource(var2);
    if (bytes == nullptr)
    {
        throw std::runtime_error("glyph page not found: " + var2);
    }
    std::shared_ptr<ImageData> bufferedimage = ImageData::load(bytes->data(), bytes->size());
    if (bufferedimage == nullptr)
    {
        throw std::runtime_error("glyph page decode failed: " + var2);
    }
    glyphTextureName[par1] = renderEngine->allocateAndSetupTexture(bufferedimage);
}

float FontRenderer::renderUnicodeChar(int par1, bool par2)
{
    // Java's char is 16-bit.
    if (par1 < 0 || par1 > 0xFFFF || glyphWidth[par1] == 0)
    {
        return 0.0f;
    }

    const int var3 = par1 / 256;
    if (glyphTextureName[var3] == 0)
    {
        loadGlyphTexture(var3);
    }
    // Java func_50105_a: this.renderEngine.bindTexture(var2) with var2 being
    // the glyph page's GL name.
    renderEngine->bindTexture(glyphTextureName[var3]);
    const int var4 = static_cast<int>(glyphWidth[par1] >> 4);
    const int var5 = glyphWidth[par1] & 15;
    const float var6 = static_cast<float>(var4);
    const float var7 = static_cast<float>(var5 + 1);
    const float var8 = static_cast<float>(par1 % 16 * 16) + var6;
    const float var9 = static_cast<float>((par1 & 255) / 16 * 16);
    const float var10 = var7 - var6 - 0.02f;
    const float var11 = par2 ? 1.0f : 0.0f;
    glBegin(5);
    glTexCoord2f(var8 / 256.0f, var9 / 256.0f);
    glVertex3f(posX + var11, posY, 0.0f);
    glTexCoord2f(var8 / 256.0f, (var9 + 15.98f) / 256.0f);
    glVertex3f(posX - var11, posY + 7.99f, 0.0f);
    glTexCoord2f((var8 + var10) / 256.0f, var9 / 256.0f);
    glVertex3f(posX + var10 / 2.0f + var11, posY, 0.0f);
    glTexCoord2f((var8 + var10) / 256.0f, (var9 + 15.98f) / 256.0f);
    glVertex3f(posX + var10 / 2.0f - var11, posY + 7.99f, 0.0f);
    glEnd();
    return (var7 - var6) / 2.0f + 1.0f;
}

int FontRenderer::drawStringWithShadow(const std::string& par1Str, int par2, int par3, int par4)
{
    return drawString(par1Str, par2, par3, par4, true);
}

int FontRenderer::drawString(const std::string& par1Str, int par2, int par3, int par4)
{
    return drawString(par1Str, par2, par3, par4, false);
}

int FontRenderer::drawString(const std::string& par1Str, int par2, int par3, int par4, bool par5)
{
    resetStyles();

    const std::string s = bidiFlag ? bidiReorder(par1Str) : par1Str;

    if (par5)
    {
        const int var6 = renderString(s, par2 + 1, par3 + 1, par4, true);
        const int var7 = renderString(s, par2, par3, par4, false);
        return var6 > var7 ? var6 : var7;
    }

    return renderString(s, par2, par3, par4, false);
}

void FontRenderer::resetStyles()
{
    randomStyle = false;
    boldStyle = false;
    italicStyle = false;
    underlineStyle = false;
    strikethroughStyle = false;
}

std::string FontRenderer::bidiReorder(const std::string& par1Str)
{
    bool hasRtl = false;
    for (std::size_t i = 0; i < par1Str.size();)
    {
        std::size_t adv = 1;
        const int cp = decodeUtf8At(par1Str, i, &adv);
        i += adv;
        if ((cp >= 0x591 && cp <= 0x5EA) || (cp >= 0x5EF && cp <= 0x5F4) || (cp >= 0x600 && cp <= 0x77F) ||
            (cp >= 0xFB1D && cp <= 0xFDFF) || (cp >= 0xFE70 && cp <= 0xFEFC) || cp == 0x200F)
        {
            hasRtl = true;
            break;
        }
    }

    if (!hasRtl)
    {
        return par1Str;
    }

    // Decode to code points.
    std::vector<int> cps;
    for (std::size_t i = 0; i < par1Str.size();)
    {
        std::size_t adv = 1;
        cps.push_back(decodeUtf8At(par1Str, i, &adv));
        i += adv;
    }

    auto isRtl = [](int cp)
    {
        return (cp >= 0x591 && cp <= 0x5EA) || (cp >= 0x5EF && cp <= 0x5F4) || (cp >= 0x600 && cp <= 0x77F) || (cp >= 0xFB1D && cp <= 0xFDFF) || (cp >= 0xFE70 && cp <= 0xFEFC) || cp == 0x200F;
    };
    auto isNeutral = [](int cp)
    {
        return cp == ' ' || cp == '\t' || cp == '\n' || (cp >= 33 && cp <= 47) || (cp >= 58 && cp <= 64) || (cp >= 91 && cp <= 96) || (cp >= 123 && cp <= 126);
    };
    auto isLtr = [&](int cp)
    {
        return !isRtl(cp) && !isNeutral(cp);
    };

    // Partition into runs; a run continues through neutrals until a strong
    // LTR character breaks it.
    std::string out;
    out.reserve(par1Str.size());
    std::size_t i = 0;
    while (i < cps.size())
    {
        std::size_t j = i;
        bool runHasRtl = false;
        while (j < cps.size() && (isNeutral(cps[j]) || isRtl(cps[j])))
        {
            if (isRtl(cps[j]))
            {
                runHasRtl = true;
            }
            j++;
        }

        if (runHasRtl)
        {
            // Reverse the run, mirroring round brackets (Java's odd-level visual reorder).
            for (std::size_t k = j; k > i;)
            {
                k--;
                int cp = cps[k];
                if (cp == 40)
                {
                    cp = 41;
                }
                else if (cp == 41)
                {
                    cp = 40;
                }
                if (cp < 0x80)
                {
                    out += static_cast<char>(cp);
                }
                else if (cp < 0x800)
                {
                    out += static_cast<char>(0xC0 | (cp >> 6));
                    out += static_cast<char>(0x80 | (cp & 0x3F));
                }
                else
                {
                    out += static_cast<char>(0xE0 | (cp >> 12));
                    out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                    out += static_cast<char>(0x80 | (cp & 0x3F));
                }
            }
            i = j;
        }
        else
        {
            // Strong LTR character (plus any neutrals that followed it are picked up by the next iteration).
            int cp = cps[i];
            if (cp < 0x80)
            {
                out += static_cast<char>(cp);
            }
            else if (cp < 0x800)
            {
                out += static_cast<char>(0xC0 | (cp >> 6));
                out += static_cast<char>(0x80 | (cp & 0x3F));
            }
            else
            {
                out += static_cast<char>(0xE0 | (cp >> 12));
                out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (cp & 0x3F));
            }
            i++;
        }
    }

    return out;
}

void FontRenderer::renderStringAtPos(const std::string& par1Str, bool par2)
{
    // Java iterates UTF-16 chars; the port iterates Unicode code points and
    // keeps the same formatting/style behavior.
    std::size_t var3 = 0;
    while (var3 < par1Str.size())
    {
        char formatChar = 0;
        std::size_t formatLength = 0;
        const bool isFormat = readFormatCode(par1Str, var3, formatChar, formatLength);

        if (isFormat)
        {
            const char lowered = lowerFormatCode(formatChar);
            static const std::string formatChars = "0123456789abcdefklmnor";
            const std::size_t found = formatChars.find(lowered);
            int var5 = (found == std::string::npos) ? -1 : static_cast<int>(found);

            if (var5 < 16)
            {
                randomStyle = false;
                boldStyle = false;
                strikethroughStyle = false;
                underlineStyle = false;
                italicStyle = false;

                if (var5 < 0 || var5 > 15)
                {
                    var5 = 15;
                }

                if (par2)
                {
                    var5 += 16;
                }

                const int var6 = colorCode[var5];
                textColor = var6;
                glColor4f(static_cast<float>(var6 >> 16) / 255.0f, static_cast<float>(var6 >> 8 & 255) / 255.0f, static_cast<float>(var6 & 255) / 255.0f, alpha);
            }
            else if (var5 == 16)
            {
                randomStyle = true;
            }
            else if (var5 == 17)
            {
                boldStyle = true;
            }
            else if (var5 == 18)
            {
                strikethroughStyle = true;
            }
            else if (var5 == 19)
            {
                underlineStyle = true;
            }
            else if (var5 == 20)
            {
                italicStyle = true;
            }
            else if (var5 == 21)
            {
                randomStyle = false;
                boldStyle = false;
                strikethroughStyle = false;
                underlineStyle = false;
                italicStyle = false;
                glColor4f(red, blue, green, alpha);
            }

            var3 += formatLength;
        }
        else
        {
            std::size_t charAdvance = 1;
            const int var4 = decodeUtf8At(par1Str, var3, &charAdvance);
            int var5 = -1;
            if (var4 > 0 && var4 <= 0xFF)
            {
                var5 = ChatAllowedCharacters::indexOfCodepoint(var4);
            }

            if (randomStyle && var5 > 0)
            {
                int var6;
                do
                {
                    // Java: nextInt(allowedCharacters.length()) — character
                    // count, not UTF-8 byte count.
                    var6 = field_41064_c.nextInt(static_cast<int>(ChatAllowedCharacters::allowedCodepoints().size()));
                }
                while (var5 != -1 && charWidth[var5 + 32] != charWidth[var6 + 32]);

                var5 = var6;
            }

            const float var11 = unicodeFlag ? 0.5f : 1.0f;
            const bool var7 = (var5 <= 0 || unicodeFlag) && par2;

            if (var7)
            {
                posX -= var11;
                posY -= var11;
            }

            float var8 = renderCharAtPos(var5, var4, italicStyle);

            if (var7)
            {
                posX += var11;
                posY += var11;
            }

            if (boldStyle)
            {
                posX += var11;

                if (var7)
                {
                    posX -= var11;
                    posY -= var11;
                }

                renderCharAtPos(var5, var4, italicStyle);
                posX -= var11;

                if (var7)
                {
                    posX += var11;
                    posY += var11;
                }

                ++var8;
            }

            Tessellator* var9 = &Tessellator::instance;

            if (strikethroughStyle)
            {
                glDisable(3553);
                var9->startDrawingQuads();
                var9->addVertex(posX, posY + static_cast<float>(FONT_HEIGHT / 2), 0.0);
                var9->addVertex(posX + var8, posY + static_cast<float>(FONT_HEIGHT / 2), 0.0);
                var9->addVertex(posX + var8, posY + static_cast<float>(FONT_HEIGHT / 2) - 1.0f, 0.0);
                var9->addVertex(posX, posY + static_cast<float>(FONT_HEIGHT / 2) - 1.0f, 0.0);
                var9->draw();
                glEnable(3553);
            }

            if (underlineStyle)
            {
                glDisable(3553);
                var9->startDrawingQuads();
                const int var10 = underlineStyle ? -1 : 0;
                var9->addVertex(posX + static_cast<float>(var10), posY + static_cast<float>(FONT_HEIGHT), 0.0);
                var9->addVertex(posX + var8, posY + static_cast<float>(FONT_HEIGHT), 0.0);
                var9->addVertex(posX + var8, posY + static_cast<float>(FONT_HEIGHT) - 1.0f, 0.0);
                var9->addVertex(posX + static_cast<float>(var10), posY + static_cast<float>(FONT_HEIGHT) - 1.0f, 0.0);
                var9->draw();
                glEnable(3553);
            }

            posX += static_cast<float>(static_cast<int>(var8));
            var3 += charAdvance;
        }
    }
}

int FontRenderer::renderStringAligned(const std::string& par1Str, int par2, int par3, int par4, int par5, bool par6)
{
    if (bidiFlag)
    {
        const std::string reordered = bidiReorder(par1Str);
        const int var7 = getStringWidth(reordered);
        return renderString(reordered, par2 + par4 - var7, par3, par5, par6);
    }

    return renderString(par1Str, par2, par3, par5, par6);
}

int FontRenderer::renderString(const std::string& par1Str, int par2, int par3, int par4, bool par5)
{
    if (par1Str.empty())
    {
        return 0;
    }

    int color = par4;
    if ((color & 0xfc000000) == 0)
    {
        color |= 0xff000000;
    }

    if (par5)
    {
        color = (color & 0xfcfcfc) >> 2 | color & 0xff000000;
    }

    red = static_cast<float>(color >> 16 & 255) / 255.0f;
    blue = static_cast<float>(color >> 8 & 255) / 255.0f;
    green = static_cast<float>(color & 255) / 255.0f;
    alpha = static_cast<float>(color >> 24 & 255) / 255.0f;
    glColor4f(red, blue, green, alpha);
    posX = static_cast<float>(par2);
    posY = static_cast<float>(par3);
    renderStringAtPos(par1Str, par5);
    return static_cast<int>(posX);
}

int FontRenderer::getStringWidth(const std::string& par1Str)
{
    int var2 = 0;
    bool var3 = false;

    std::size_t var4 = 0;
    while (var4 < par1Str.size())
    {
        char formatChar = 0;
        std::size_t formatLength = 0;
        if (readFormatCode(par1Str, var4, formatChar, formatLength))
        {
            const char lowered = lowerFormatCode(formatChar);
            if (lowered == 'l')
            {
                var3 = true;
            }
            else if (lowered == 'r')
            {
                var3 = false;
            }
            var4 += formatLength;
            continue;
        }

        std::size_t advance = 1;
        const int cp = decodeUtf8At(par1Str, var4, &advance);
        var4 += advance;
        var2 += getCharWidth(cp);

        if (var3)
        {
            ++var2;
        }
    }

    return var2;
}

int FontRenderer::getCharWidth(int par1)
{
    if (par1 == 167)
    {
        return -1;
    }

    if (par1 == 32)
    {
        return 4;
    }

    int var2 = -1;
    if (par1 > 0 && par1 <= 0xFF)
    {
        var2 = ChatAllowedCharacters::indexOfCodepoint(par1);
    }

    if (var2 >= 0 && !unicodeFlag)
    {
        return charWidth[var2 + 32];
    }

    if (par1 >= 0 && par1 < 0x10000 && glyphWidth[par1] != 0)
    {
        int var3 = static_cast<int>(glyphWidth[par1] >> 4);
        int var4 = glyphWidth[par1] & 15;

        if (var4 > 7)
        {
            var4 = 15;
            var3 = 0;
        }

        ++var4;
        return (var4 - var3) / 2 + 1;
    }

    return 0;
}

std::string FontRenderer::trimStringToWidth(const std::string& par1Str, int par2)
{
    return trimStringToWidth(par1Str, par2, false);
}

std::string FontRenderer::trimStringToWidth(const std::string& par1Str, int par2, bool par3)
{
    std::string var4;
    int var5 = 0;
    bool var8 = false;
    bool var9 = false;

    // Collect codepoint byte ranges so reverse mode can walk them backwards.
    std::vector<std::pair<std::size_t, std::size_t>> cps;
    for (std::size_t p = 0; p < par1Str.size();)
    {
        std::size_t advance = 1;
        decodeUtf8At(par1Str, p, &advance);
        cps.push_back(std::make_pair(p, advance));
        p += advance;
    }

    for (int idx = par3 ? static_cast<int>(cps.size()) - 1 : 0; par3 ? idx >= 0 : idx < static_cast<int>(cps.size()); idx += par3 ? -1 : 1)
    {
        if (var5 >= par2)
        {
            break;
        }
        const std::size_t start = cps[static_cast<std::size_t>(idx)].first;
        std::size_t advance = cps[static_cast<std::size_t>(idx)].second;
        const int var11 = decodeUtf8At(par1Str, start, &advance);
        const int var12 = getCharWidth(var11);

        if (var8)
        {
            var8 = false;

            if (var11 != 108 && var11 != 76)
            {
                if (var11 == 114 || var11 == 82)
                {
                    var9 = false;
                }
            }
            else
            {
                var9 = true;
            }
        }
        else if (var12 < 0)
        {
            var8 = true;
        }
        else
        {
            var5 += var12;

            if (var9)
            {
                ++var5;
            }
        }

        if (var5 > par2)
        {
            break;
        }

        if (par3)
        {
            var4.insert(0, par1Str, start, advance);
        }
        else
        {
            var4.append(par1Str, start, advance);
        }
    }

    return var4;
}

std::string FontRenderer::trimStringNewline(const std::string& par1Str)
{
    std::string s = par1Str;
    while (!s.empty() && s[s.size() - 1] == '\n')
    {
        s.erase(s.size() - 1);
    }
    return s;
}

void FontRenderer::drawSplitString(const std::string& par1Str, int par2, int par3, int par4, int par5)
{
    resetStyles();
    textColor = par5;
    const std::string trimmed = trimStringNewline(par1Str);
    renderSplitString(trimmed, par2, par3, par4, false);
}

void FontRenderer::renderSplitString(const std::string& par1Str, int par2, int par3, int par4, bool par5)
{
    const std::vector<std::string> var6 = listFormattedStringToWidth(par1Str, par4);

    for (const std::string& var8 : var6)
    {
        renderStringAligned(var8, par2, par3, par4, textColor, par5);
        par3 += FONT_HEIGHT;
    }
}

int FontRenderer::splitStringWidth(const std::string& par1Str, int par2)
{
    return FONT_HEIGHT * static_cast<int>(listFormattedStringToWidth(par1Str, par2).size());
}

void FontRenderer::setUnicodeFlag(bool par1)
{
    unicodeFlag = par1;
}

bool FontRenderer::getUnicodeFlag() const
{
    return unicodeFlag;
}

void FontRenderer::setBidiFlag(bool par1)
{
    bidiFlag = par1;
}

bool FontRenderer::getBidiFlag() const
{
    return bidiFlag;
}

void FontRenderer::func_44032_a(bool flag)
{
    setUnicodeFlag(flag);
}

void FontRenderer::func_46123_b(bool flag)
{
    setBidiFlag(flag);
}

void FontRenderer::func_40609_a(const std::string& s, int i, int j, int k, int l, bool flag)
{
    // Java func_40612_i: shadowed split string.
    resetStyles();
    textColor = l;
    const std::string trimmed = trimStringNewline(s);
    renderSplitString(trimmed, i, j, k, flag);
}

std::vector<std::string> FontRenderer::listFormattedStringToWidth(const std::string& par1Str, int par2)
{
    const std::string wrapped = wrapFormattedStringToWidth(par1Str, par2);
    // Java String.split("\n") on an empty string returns one empty element,
    // not zero. Callers rely on that for blank lines (the ending poem and the
    // credits are mostly blank-line separated), so an empty input has to keep
    // its single empty line.
    if (wrapped.empty())
    {
        return std::vector<std::string>{std::string()};
    }
    std::vector<std::string> lines;
    std::size_t start = 0;
    for (std::size_t i = 0; i <= wrapped.size(); i++)
    {
        if (i == wrapped.size() || wrapped[i] == '\n')
        {
            lines.push_back(wrapped.substr(start, i - start));
            start = i + 1;
        }
    }
    // Java String.split drops trailing empty segments.
    while (!lines.empty() && lines.back().empty())
    {
        lines.pop_back();
    }
    return lines;
}

std::string FontRenderer::wrapFormattedStringToWidth(const std::string& par1Str, int par2)
{
    const int var3 = sizeStringToWidth(par1Str, par2);

    if (static_cast<int>(par1Str.size()) <= var3)
    {
        return par1Str;
    }

    const std::string var4 = par1Str.substr(0, static_cast<std::size_t>(var3));
    const char var5 = par1Str[static_cast<std::size_t>(var3)];
    const bool var6 = var5 == 32 || var5 == 10;
    const std::string var7 = getFormatFromString(var4) + par1Str.substr(static_cast<std::size_t>(var3 + (var6 ? 1 : 0)));
    return var4 + "\n" + wrapFormattedStringToWidth(var7, par2);
}

int FontRenderer::sizeStringToWidth(const std::string& par1Str, int par2)
{
    const int var3 = static_cast<int>(par1Str.size());
    int var4 = 0;
    int var5 = 0;
    int var6 = -1;

    bool var7 = false;
    while (var5 < var3)
    {
        std::size_t advance = 1;
        const int var8 = decodeUtf8At(par1Str, static_cast<std::size_t>(var5), &advance);
        const int charLen = static_cast<int>(advance);

        if (var8 == 10)
        {
            var6 = var5;
            break;
        }
        else if (var8 == 167)
        {
            if (var5 < var3 - 1)
            {
                var5 += charLen;
                std::size_t codeAdvance = 1;
                const int var9 = decodeUtf8At(par1Str, static_cast<std::size_t>(var5), &codeAdvance);
                const char codeChar = var9 >= 0 && var9 < 0x80 ? static_cast<char>(var9) : '\0';

                if (var9 != 108 && var9 != 76)
                {
                    if (var9 == 114 || var9 == 82 || isFormatColor(codeChar))
                    {
                        var7 = false;
                    }
                }
                else
                {
                    var7 = true;
                }

                var5 += static_cast<int>(codeAdvance);
            }
        }
        else
        {
            if (var8 == 32)
            {
                var6 = var5;
            }

            var4 += getCharWidth(var8);

            if (var7)
            {
                ++var4;
            }

            var5 += charLen;
        }

        if (var4 > par2)
        {
            break;
        }
    }

    return var5 != var3 && var6 != -1 && var6 < var5 ? var6 : var5;
}

bool FontRenderer::isFormatColor(char par0)
{
    return par0 >= 48 && par0 <= 57 || par0 >= 97 && par0 <= 102 || par0 >= 65 && par0 <= 70;
}

bool FontRenderer::isFormatSpecial(char par0)
{
    return par0 >= 107 && par0 <= 111 || par0 >= 75 && par0 <= 79 || par0 == 114 || par0 == 82;
}

std::string FontRenderer::getFormatFromString(const std::string& par0Str)
{
    std::string var1;

    for (std::size_t i = 0; i < par0Str.size();)
    {
        char var4 = 0;
        std::size_t total = 0;
        if (!readFormatCode(par0Str, i, var4, total))
        {
            i++;
            continue;
        }

        if (isFormatColor(var4))
        {
            var1 = std::string("\xc2\xa7") + var4;
        }
        else if (isFormatSpecial(var4))
        {
            var1 = var1 + "\xc2\xa7" + var4;
        }

        i += total;
    }

    return var1;
}

std::string FontRenderer::stripControlCodes(const std::string& s)
{
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size();)
    {
        char code = 0;
        std::size_t total = 0;
        if (readFormatCode(s, i, code, total))
        {
            i += total;
            continue;
        }
        out.push_back(s[i]);
        i++;
    }
    return out;
}

} // namespace RevisionEngine
