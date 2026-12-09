#pragma once

#include "util/Random.h"

#include <string>
#include <vector>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class RenderEngine;
class Tessellator;

// Draws text with the bitmap font, colors and formatting codes.
class FontRenderer
{
public:
    int fontTextureName;
    int FONT_HEIGHT;
    util::Random field_41064_c;

    FontRenderer(util::GameSettings* gamesettings, const std::string& s, RenderEngine* renderengine, bool flag);

    int drawStringWithShadow(const std::string& s, int i, int j, int k);
    int drawString(const std::string& s, int i, int j, int k);
    int drawString(const std::string& s, int i, int j, int k, bool shadow);
    int getStringWidth(const std::string& s);
    int getCharWidth(int c);
    std::string trimStringToWidth(const std::string& s, int width);
    std::string trimStringToWidth(const std::string& s, int width, bool reverse);
    void drawSplitString(const std::string& s, int i, int j, int k, int l);
    int splitStringWidth(const std::string& s, int i);
    std::vector<std::string> listFormattedStringToWidth(const std::string& s, int width);

    static std::string stripControlCodes(const std::string& s);

    void func_40609_a(const std::string& s, int i, int j, int k, int l, bool flag);

    void setUnicodeFlag(bool flag);
    void setBidiFlag(bool flag);
    void func_44032_a(bool flag);
    void func_46123_b(bool flag);

private:
    int charWidth[256] {};
    unsigned char glyphWidth[0x10000] {};
    int colorCode[32] {};
    std::string fontTexturePath;
    int glyphTextureName[256] {};
    RenderEngine* renderEngine;
    float posX;
    float posY;
    bool unicodeFlag;
    bool bidiFlag;
    float red;
    float green;
    float blue;
    float alpha;
    int textColor;
    bool randomStyle;
    bool boldStyle;
    bool italicStyle;
    bool underlineStyle;
    bool strikethroughStyle;

    void readFontData();
    void readFontTexture(const std::string& s);
    void readGlyphSizes();
    float renderCharAtPos(int asciiIndex, int c, bool italic);
    float renderDefaultChar(int index, bool italic);
    void loadGlyphTexture(int page);
    float renderUnicodeChar(int c, bool italic);
    void resetStyles();
    void renderStringAtPos(const std::string& s, bool shadow);
    int renderStringAligned(const std::string& s, int x, int y, int width, int color, bool shadow);
    int renderString(const std::string& s, int x, int y, int color, bool shadow);
    std::string bidiReorder(const std::string& s);
    std::string trimStringNewline(const std::string& s);
    void renderSplitString(const std::string& s, int x, int y, int width, bool shadow);
    std::string wrapFormattedStringToWidth(const std::string& s, int width);
    int sizeStringToWidth(const std::string& s, int width);

    static bool isFormatColor(char c);
    static bool isFormatSpecial(char c);
    static std::string getFormatFromString(const std::string& s);
};

} // namespace RevisionEngine
