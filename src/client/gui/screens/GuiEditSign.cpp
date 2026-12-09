#include "client/gui/screens/GuiEditSign.h"

#include "world/level/block/Block.h"
#include "client/gui/screens/ChatAllowedCharacters.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/renderer/tileentity/TileEntityRenderer.h"
#include "world/level/block/entity/TileEntitySign.h"
#include "util/Utf8.h"

#include "platform/GL.h"
#include "platform/AppPlatform.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiEditSign::GuiEditSign(TileEntitySign* tileentitysign) : screenTitle("Edit sign message:"), entitySign(tileentitysign), updateCounter(0), editLine(0), keyboardVisible(false)
{
}

void GuiEditSign::initGui()
{
    // Java: Keyboard.enableRepeatEvents(true) — no-op, see GuiChat.cpp.
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 120, "Done"));
    platform::setTextInputActive(true, false);
    keyboardVisible = true;
}

void GuiEditSign::onGuiClosed()
{
    platform::setTextInputActive(false);
    keyboardVisible = false;
    // Java: Keyboard.enableRepeatEvents(false) — no-op, see GuiChat.cpp.
    // Java: if (mc.theWorld.multiplayerWorld) send Packet130UpdateSign
    // → deferred: multiplayer packets not yet ported.
}

void GuiEditSign::updateScreen()
{
    updateCounter++;
}

void GuiEditSign::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0)
    {
        const bool onSign = mouseX >= width / 2 - 48 && mouseX < width / 2 + 48 &&
            mouseY >= 16 && mouseY < 100;
        if (onSign)
        {
            if (!keyboardVisible)
            {
                platform::setTextInputActive(true, false);
                keyboardVisible = true;
            }
        }
        else if (keyboardVisible)
        {
            platform::setTextInputActive(false);
            keyboardVisible = false;
        }
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiEditSign::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 0)
    {
        entitySign->onInventoryChanged();
        mc->displayGuiScreen(nullptr);
    }
}

void GuiEditSign::keyTyped(const std::string& c, int i)
{
    if (i == 200)
    {
        editLine = editLine - 1 & 3;
    }
    if (i == 208 || i == 28)
    {
        editLine = editLine + 1 & 3;
    }
    std::string& line = entitySign->signText[editLine];
    if (i == 14 && !line.empty())
    {
        // Java drops the last char; pop one whole UTF-8 code point
        // (the old manual byte chop split multi-byte sequences in half).
        line.erase(utf8::prevBoundary(line, line.size()));
    }
    if (!c.empty() && ChatAllowedCharacters::isAllowedCharacter(utf8::codePointAt(c, 0)) &&
        utf8::length(line) < 15)
    {
        // Java: signText[editLine].length() < 15 counts chars; count code
        // points, and append the whole typed code point (c carries one).
        line += c;
    }
}

void GuiEditSign::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, screenTitle, width / 2, 40, 0xffffff);
    glPushMatrix();
    glTranslatef(static_cast<float>(width / 2), 0.0f, 50.0f);
    float f1 = 93.75f;
    glScalef(-f1, -f1, -f1);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    Block* block = entitySign->getBlockType();
    if (block == Block::signPost)
    {
        float f2 = static_cast<float>(entitySign->getBlockMetadata() * 360) / 16.0f;
        glRotatef(f2, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, -1.0625f, 0.0f);
    }
    else
    {
        int k = entitySign->getBlockMetadata();
        float f3 = 0.0f;
        if (k == 2)
        {
            f3 = 180.0f;
        }
        if (k == 4)
        {
            f3 = 90.0f;
        }
        if (k == 5)
        {
            f3 = -90.0f;
        }
        glRotatef(f3, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, -1.0625f, 0.0f);
    }
    if ((updateCounter / 6) % 2 == 0)
    {
        entitySign->lineBeingEdited = editLine;
    }
    TileEntityRenderer::instance->renderTileEntityAt(entitySign, -0.5, -0.75, -0.5, 0.0f);
    entitySign->lineBeingEdited = -1;
    glPopMatrix();
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
