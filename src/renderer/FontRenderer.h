#pragma once

#include "util/Random.h"

#include <string>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class RenderEngine;

class FontRenderer
{
public:
    int fontTextureName;
    int FONT_HEIGHT;
    util::Random field_41064_c;

    FontRenderer(util::GameSettings* gamesettings, const std::string& s, RenderEngine* renderengine, bool flag);

    void drawStringWithShadow(const std::string& s, int i, int j, int k);
    void drawString(const std::string& s, int i, int j, int k);
    int getStringWidth(const std::string& s);
    void drawSplitString(const std::string& s, int i, int j, int k, int l);
    void func_40609_a(const std::string& s, int i, int j, int k, int l, bool flag);
    int splitStringWidth(const std::string& s, int i);
    void func_44032_a(bool flag);
    void func_46123_b(bool flag);

private:
    int charWidth[512];
    signed char field_44036_e[0x10000] {};
    int field_44034_f[256] {};
    int field_44035_g[32] {};
    int field_44038_h;
    RenderEngine* field_44039_i;
    float field_46126_j;
    float field_46127_k;
    bool field_44037_j;
    bool field_46125_m;

    void func_44031_a(int i);
    void func_44030_b(int i);
    void func_44033_a(int c);
    std::string func_46121_b(const std::string& s);
    void func_44029_a(const std::string& s, bool flag);
    void renderString(const std::string& s, int i, int j, int k, bool flag);
    void func_46124_b(const std::string& s, int i, int j, int k, int l);
    void func_46122_b(const std::string& s, int i, int j, int k, int l, bool flag);
};

} // namespace RevisionEngine
