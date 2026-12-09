#include "client/gui/screens/GuiAchievements.h"
#include "client/gui/components/GuiSmallButton.h"
#include "stats/StatFileWriter.h"
#include "locale/StatCollector.h"
#include "stats/AchievementList.h"
#include "stats/Achievement.h"
#include "world/item/Item.h"
#include "world/level/block/Block.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/RenderEngine.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/Tessellator.h"
#include "util/MathHelper.h"
#include "client/GameSettings.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "platform/AppPlatform.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <chrono>
#include <vector>

namespace RevisionEngine
{

int GuiAchievements::guiMapTop;
int GuiAchievements::guiMapLeft;
int GuiAchievements::guiMapBottom;
int GuiAchievements::guiMapRight;

GuiAchievements::GuiAchievements(StatFileWriter* statfilewriter) : achievementsPaneWidth(256), achievementsPaneHeight(202), mouseX(0), mouseY(0), isMouseButtonDown(0), statFileWriter(statfilewriter)
{
    // Java computes these in a static initializer, which runs at class-load
    // (well after AchievementList::func_27374_a populates the display ranges).
    // C++ static init runs before that at program load, so compute them here
    // in the constructor where AchievementList is guaranteed populated.
    guiMapTop = AchievementList::minDisplayColumn * 24 - 112;
    guiMapLeft = AchievementList::minDisplayRow * 24 - 112;
    guiMapBottom = AchievementList::maxDisplayColumn * 24 - 77;
    guiMapRight = AchievementList::maxDisplayRow * 24 - 77;
    const int c = 141;
    const int c1 = 141;
    field_27116_m = guiMapX = field_27112_q = AchievementList::openInventory->displayColumn * 24 - c / 2 - 12;
    field_27115_n = guiMapY = field_27111_r = AchievementList::openInventory->displayRow * 24 - c1 / 2;
}

void GuiAchievements::initGui()
{
    controlList.clear();
    controlList.push_back(new GuiSmallButton(1, width / 2 + 24, height / 2 + 74, 80, 20,
        StatCollector::translateToLocal("gui.done")));
}

void GuiAchievements::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 1)
    {
        mc->displayGuiScreen(nullptr);
        mc->setIngameFocus();
    }
    GuiScreen::actionPerformed(guibutton);
}

void GuiAchievements::keyTyped(const std::string& c, int i)
{
    if (i == mc->gameSettings->keyBindCrafting->keyCode)
    {
        mc->displayGuiScreen(nullptr);
        mc->setIngameFocus();
    }
    else
    {
        GuiScreen::keyTyped(c, i);
    }
}

void GuiAchievements::drawScreen(int i, int j, float f)
{
    if (mc->isMouseButtonDown(0) || touchPanning)
    {
        int k = (width - achievementsPaneWidth) / 2;
        int l = (height - achievementsPaneHeight) / 2;
        int i1 = k + 8;
        int j1 = l + 17;
        if ((isMouseButtonDown == 0 || isMouseButtonDown == 1) &&
            i >= i1 && i < i1 + 224 && j >= j1 && j < j1 + 155)
        {
            if (isMouseButtonDown == 0)
            {
                isMouseButtonDown = 1;
            }
            else
            {
                guiMapX -= i - mouseX;
                guiMapY -= j - mouseY;
                field_27112_q = field_27116_m = guiMapX;
                field_27111_r = field_27115_n = guiMapY;
            }
            mouseX = i;
            mouseY = j;
        }
        if (field_27112_q < static_cast<double>(guiMapTop))
        {
            field_27112_q = guiMapTop;
        }
        if (field_27111_r < static_cast<double>(guiMapLeft))
        {
            field_27111_r = guiMapLeft;
        }
        if (field_27112_q >= static_cast<double>(guiMapBottom))
        {
            field_27112_q = guiMapBottom - 1;
        }
        if (field_27111_r >= static_cast<double>(guiMapRight))
        {
            field_27111_r = guiMapRight - 1;
        }
    }
    else
    {
        isMouseButtonDown = 0;
    }
    drawDefaultBackground();
    genAchievementBackground(i, j, f);
    glDisable(2896);
    glDisable(2929);
    func_27110_k();
    glEnable(2896);
    glEnable(2929);
}

void GuiAchievements::panScreen(float dx, float dy)
{
    if (dx == 0.0f && dy == 0.0f)
    {
        return;
    }
    constexpr double panSpeed = 6.0;
    guiMapX -= static_cast<double>(dx) * panSpeed;
    guiMapY += static_cast<double>(dy) * panSpeed;
    if (guiMapX < guiMapTop)
    {
        guiMapX = guiMapTop;
    }
    if (guiMapY < guiMapLeft)
    {
        guiMapY = guiMapLeft;
    }
    if (guiMapX >= guiMapBottom)
    {
        guiMapX = guiMapBottom - 1;
    }
    if (guiMapY >= guiMapRight)
    {
        guiMapY = guiMapRight - 1;
    }
    field_27112_q = field_27116_m = guiMapX;
    field_27111_r = field_27115_n = guiMapY;
}

void GuiAchievements::mouseClicked(int mouseX, int mouseY, int button)
{
    if (platform::AppPlatform::get().isTouchscreen() && button == 0)
    {
        const int k = (width - achievementsPaneWidth) / 2 + 8;
        const int l = (height - achievementsPaneHeight) / 2 + 17;
        if (mouseX >= k && mouseX < k + 224 && mouseY >= l && mouseY < l + 155)
        {
            touchPanning = true;
            isMouseButtonDown = 1;
            this->mouseX = mouseX;
            this->mouseY = mouseY;
            return;
        }
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiAchievements::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    if (touchPanning)
    {
        guiMapX -= mouseX - this->mouseX;
        guiMapY -= mouseY - this->mouseY;
        field_27112_q = field_27116_m = guiMapX;
        field_27111_r = field_27115_n = guiMapY;
        if (field_27112_q < guiMapTop) field_27112_q = guiMapTop;
        if (field_27111_r < guiMapLeft) field_27111_r = guiMapLeft;
        if (field_27112_q >= guiMapBottom) field_27112_q = guiMapBottom - 1;
        if (field_27111_r >= guiMapRight) field_27111_r = guiMapRight - 1;
        this->mouseX = mouseX;
        this->mouseY = mouseY;
        return;
    }
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
}

void GuiAchievements::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (touchPanning)
    {
        touchPanning = false;
        isMouseButtonDown = 0;
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

void GuiAchievements::updateScreen()
{
    field_27116_m = guiMapX;
    field_27115_n = guiMapY;
    double d = field_27112_q - guiMapX;
    double d1 = field_27111_r - guiMapY;
    if (d * d + d1 * d1 < 4.0)
    {
        guiMapX += d;
        guiMapY += d1;
    }
    else
    {
        guiMapX += d * 0.85;
        guiMapY += d1 * 0.85;
    }
}

void GuiAchievements::func_27110_k()
{
    int i = (width - achievementsPaneWidth) / 2;
    int j = (height - achievementsPaneHeight) / 2;
    fontRenderer->drawString("Achievements", i + 15, j + 5, 0x404040);
}

void GuiAchievements::genAchievementBackground(int i, int j, float f)
{
    int k = util::MathHelper::floor_double(field_27116_m + (guiMapX - field_27116_m) * static_cast<double>(f));
    int l = util::MathHelper::floor_double(field_27115_n + (guiMapY - field_27115_n) * static_cast<double>(f));
    if (k < guiMapTop) k = guiMapTop;
    if (l < guiMapLeft) l = guiMapLeft;
    if (k >= guiMapBottom) k = guiMapBottom - 1;
    if (l >= guiMapRight) l = guiMapRight - 1;

    int i1 = mc->renderEngine->getTexture("/terrain.png");
    int j1 = mc->renderEngine->getTexture("/achievement/bg.png");
    int k1 = (width - achievementsPaneWidth) / 2;
    int l1 = (height - achievementsPaneHeight) / 2;
    int i2 = k1 + 16;
    int j2 = l1 + 17;
    zLevel = 0.0f;
    glDepthFunc(518);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -200.0f);
    glEnable(3553);
    glDisable(2896);
    glEnable(32826);
    glEnable(2903);
    mc->renderEngine->bindTexture(i1);

    int k2 = (k + 288) >> 4;
    int i3 = (l + 288) >> 4;
    int j3 = (k + 288) % 16;
    int i4 = (l + 288) % 16;

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    for (int l7 = 0; l7 * 16 - i4 < 155; l7++)
    {
        float f5 = 0.6f - (static_cast<float>(i3 + l7) / 25.0f) * 0.3f;
        if (f5 < 0.0f) f5 = 0.0f;
        tessellator.setColorRGBA_F(f5, f5, f5, 1.0f);
        for (int i8 = 0; i8 * 16 - j3 < 224; i8++)
        {
            long long seed = 1234 + k2 + i8;
            long long seed2 = seed;
            seed2 = seed2 * 6364136223846793005LL + 1442695040888963407LL;
            seed2 = seed2 * 6364136223846793005LL + 1442695040888963407LL;
            seed2 = seed2 * 6364136223846793005LL + 1442695040888963407LL;
            int j8 = static_cast<int>((static_cast<unsigned int>(seed2 >> 16)) % (1 + i3 + l7)) + (i3 + l7) / 2;
            int k8 = Block::sand->blockIndexInTexture;
            if (j8 > 37 || i3 + l7 == 35)
            {
                k8 = Block::bedrock->blockIndexInTexture;
            }
            else if (j8 == 22)
            {
                if (((static_cast<unsigned int>(seed2 >> 16)) % 2) == 0)
                {
                    k8 = Block::oreDiamond->blockIndexInTexture;
                }
                else
                {
                    k8 = Block::oreRedstone->blockIndexInTexture;
                }
            }
            else if (j8 == 10)
            {
                k8 = Block::oreIron->blockIndexInTexture;
            }
            else if (j8 == 8)
            {
                k8 = Block::oreCoal->blockIndexInTexture;
            }
            else if (j8 > 4)
            {
                k8 = Block::stone->blockIndexInTexture;
            }
            else if (j8 > 0)
            {
                k8 = Block::dirt->blockIndexInTexture;
            }
            const float u0 = static_cast<float>(k8 % 16) * 0.0625f;
            const float v0 = static_cast<float>(k8 >> 4) * 0.0625f;
            const int tx = (i2 + i8 * 16) - j3;
            const int ty = (j2 + l7 * 16) - i4;
            tessellator.addVertexWithUV(tx, ty + 16, zLevel, u0, v0 + 0.0625f);
            tessellator.addVertexWithUV(tx + 16, ty + 16, zLevel, u0 + 0.0625f, v0 + 0.0625f);
            tessellator.addVertexWithUV(tx + 16, ty, zLevel, u0 + 0.0625f, v0);
            tessellator.addVertexWithUV(tx, ty, zLevel, u0, v0);
        }
    }

    tessellator.draw();

    glEnable(2929);
    glDepthFunc(515);
    glDisable(3553);
    glEnable(3042);
    glBlendFunc(770, 771);

    // The unlock state of every achievement is resolved once for the frame
    // instead of being re-queried by each of the passes that draw it.
    const int achievementCount = static_cast<int>(AchievementList::achievementList.size());
    std::vector<char> unlockedFlags(static_cast<std::size_t>(achievementCount), 0);
    std::vector<char> unlockableFlags(static_cast<std::size_t>(achievementCount), 0);
    for (int l2 = 0; l2 < achievementCount; l2++)
    {
        Achievement* cachedAchievement = AchievementList::achievementList[l2];
        unlockedFlags[l2] = statFileWriter->hasAchievementUnlocked(cachedAchievement) ? 1 : 0;
        unlockableFlags[l2] = statFileWriter->canUnlockAchievement(cachedAchievement) ? 1 : 0;
    }

    const long long now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    const double pulse = std::sin((static_cast<double>(now % 600LL) / 600.0) * 3.1415926535897931 * 2.0);

    const auto addSolidRect = [&tessellator, this](int left, int top, int right, int bottom, int color)
    {
        const float a = static_cast<float>((color >> 24) & 0xff) / 255.0f;
        const float r = static_cast<float>((color >> 16) & 0xff) / 255.0f;
        const float g = static_cast<float>((color >> 8) & 0xff) / 255.0f;
        const float b = static_cast<float>(color & 0xff) / 255.0f;
        tessellator.setColorRGBA_F(r, g, b, a);
        tessellator.addVertex(left, bottom, zLevel);
        tessellator.addVertex(right, bottom, zLevel);
        tessellator.addVertex(right, top, zLevel);
        tessellator.addVertex(left, top, zLevel);
    };

    tessellator.startDrawingQuads();
    for (int l2 = 0; l2 < achievementCount; l2++)
    {
        Achievement* achievement1 = AchievementList::achievementList[l2];
        if (achievement1->parentAchievement == nullptr) continue;
        int k3 = (achievement1->displayColumn * 24 - k) + 11 + i2;
        int j4 = (achievement1->displayRow * 24 - l) + 11 + j2;
        int k4 = (achievement1->parentAchievement->displayColumn * 24 - k) + 11 + i2;
        int i5 = (achievement1->parentAchievement->displayRow * 24 - l) + 11 + j2;
        int l5 = 0;
        if (unlockedFlags[l2] != 0)
        {
            l5 = 0xff707070;
        }
        else if (unlockableFlags[l2] != 0)
        {
            l5 = 0x0000FF00 + ((pulse <= 0.6 ? 0x82 : 0xFF) << 24);
        }
        else
        {
            l5 = 0xff000000;
        }
        addSolidRect(std::min(k3, k4), j4, std::max(k3, k4) + 1, j4 + 1, l5);
        addSolidRect(k4, std::min(j4, i5) + 1, k4 + 1, std::max(j4, i5), l5);
    }
    tessellator.draw();

    glEnable(3553);
    glDisable(3042);

    Achievement* achievement = nullptr;
    RenderItem renderitem;
    RenderHelper::func_41089_c();
    glDisable(2896);
    glEnable(32826);
    glEnable(2903);

    for (int l3 = 0; l3 < static_cast<int>(AchievementList::achievementList.size()); l3++)
    {
        Achievement* achievement3 = AchievementList::achievementList[l3];
        int l4 = achievement3->displayColumn * 24 - k;
        int j5 = achievement3->displayRow * 24 - l;
        if (l4 < -24 || j5 < -24 || l4 > 224 || j5 > 155) continue;

        if (unlockedFlags[l3] != 0)
        {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        else if (unlockableFlags[l3] != 0)
        {
            const float f2 = pulse >= 0.6 ? 0.8f : 0.6f;
            glColor4f(f2, f2, f2, 1.0f);
        }
        else
        {
            glColor4f(0.3f, 0.3f, 0.3f, 1.0f);
        }

        mc->renderEngine->bindTexture(j1);
        int i6 = i2 + l4;
        int k6 = j2 + j5;
        if (achievement3->getSpecial())
        {
            drawTexturedModalRect(i6 - 2, k6 - 2, 26, 202, 26, 26);
        }
        else
        {
            drawTexturedModalRect(i6 - 2, k6 - 2, 0, 202, 26, 26);
        }

        if (unlockableFlags[l3] == 0)
        {
            glColor4f(0.1f, 0.1f, 0.1f, 1.0f);
            renderitem.field_27004_a = false;
        }
        glEnable(2896);
        glEnable(2884);
        renderitem.renderItemIntoGUI(mc->fontRenderer, mc->renderEngine, achievement3->theItemStack, i6 + 3, k6 + 3);
        glDisable(2896);
        if (unlockableFlags[l3] == 0)
        {
            renderitem.field_27004_a = true;
        }
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

        if (i >= i2 && j >= j2 && i < i2 + 224 && j < j2 + 155 &&
            i >= i6 && i <= i6 + 22 && j >= k6 && j <= k6 + 22)
        {
            achievement = achievement3;
        }
    }

    glDisable(2929);
    glEnable(3042);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(j1);
    drawTexturedModalRect(k1, l1, 0, 0, achievementsPaneWidth, achievementsPaneHeight);
    glPopMatrix();
    zLevel = 0.0f;
    glDepthFunc(515);
    glDisable(2929);
    glEnable(3553);
    GuiScreen::drawScreen(i, j, f);

    if (achievement != nullptr)
    {
        std::string s = StatCollector::translateToLocal(achievement->func_44020_i());
        std::string s1 = achievement->getDescription();
        int k5 = i + 12;
        int j6 = j - 4;
        if (statFileWriter->canUnlockAchievement(achievement))
        {
            int l6 = std::max(fontRenderer->getStringWidth(s), 120);
            int j7 = fontRenderer->splitStringWidth(s1, l6);
            if (statFileWriter->hasAchievementUnlocked(achievement))
            {
                j7 += 12;
            }
            drawGradientRect(k5 - 3, j6 - 3, k5 + l6 + 3, j6 + j7 + 3 + 12, 0xc0000000, 0xc0000000);
            fontRenderer->drawSplitString(s1, k5, j6 + 12, l6, 0xffa0a0a0);
            if (statFileWriter->hasAchievementUnlocked(achievement))
            {
                fontRenderer->drawStringWithShadow(StatCollector::translateToLocal("achievement.taken"), k5, j6 + j7 + 4, 0xff9090ff);
            }
        }
        else
        {
            int i7 = std::max(fontRenderer->getStringWidth(s), 120);
            std::string s2 = StatCollector::translateToLocalFormatted("achievement.requires", {StatCollector::translateToLocal(achievement->parentAchievement->func_44020_i())});
            int k7 = fontRenderer->splitStringWidth(s2, i7);
            drawGradientRect(k5 - 3, j6 - 3, k5 + i7 + 3, j6 + k7 + 12 + 3, 0xc0000000, 0xc0000000);
            fontRenderer->drawSplitString(s2, k5, j6 + 12, i7, 0xff705050);
        }
        fontRenderer->drawStringWithShadow(s, k5, j6,
            statFileWriter->canUnlockAchievement(achievement) ? (achievement->getSpecial() ? -128 : -1) : (achievement->getSpecial() ? 0xff808040 : 0xff808080));
    }
    glEnable(2929);
    glEnable(2896);
    RenderHelper::disableStandardItemLighting();
}

bool GuiAchievements::doesGuiPauseGame()
{
    return true;
}

} // namespace RevisionEngine
