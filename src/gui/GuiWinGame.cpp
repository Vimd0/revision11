#include "GuiWinGame.h"
#include "renderer/FontRenderer.h"
#include "renderer/RenderEngine.h"
#include "renderer/Tessellator.h"
#include "renderer/TexturePackBase.h"
#include "world/World.h"
#include "platform/GL.h"
#include "client/Minecraft.h"
#include "common/Session.h"

#include <sstream>

namespace RevisionEngine
{

GuiWinGame::GuiWinGame() : updateCounter(0), field_41042_d(0), field_41043_e(0.5f)
{
}

bool GuiWinGame::doesGuiPauseGame()
{
    return true;
}

void GuiWinGame::keyTyped(const std::string&, int key)
{
    if (key == 1)
    {
        func_41041_e();
    }
}

void GuiWinGame::actionPerformed(GuiButton*)
{
}

void GuiWinGame::func_41041_e()
{
    if (mc->theWorld != nullptr && mc->theWorld->multiplayerWorld)
    {
        // deferred: EntityClientPlayerMP respawn path
        // EntityClientPlayerMP* entityclientplayermp = (EntityClientPlayerMP*)mc->thePlayer;
        // entityclientplayermp->sendInventoryChanged();
        // entityclientplayermp->sendQueue.addToSendQueue(new Packet9Respawn(...));
    }
    else
    {
        mc->displayGuiScreen(nullptr);
        if (mc->theWorld != nullptr)
        {
            // overworld via Minecraft.respawn -> usePortal(0) when the End's
            // WorldProviderEnd.canRespawnHere() returns false.
            mc->respawn(mc->theWorld->multiplayerWorld, 0, true);
        }
    }
}

void GuiWinGame::updateScreen()
{
    updateCounter++;
    float f = (float)(field_41042_d + height + height + 24) / field_41043_e;
    if ((float)updateCounter > f)
    {
        func_41041_e();
    }
}

void GuiWinGame::initGui()
{
    if (!field_41044_b.empty())
    {
        return;
    }

    std::string line;

    // Read win.txt from resource root
    auto winData = TexturePackBase::readResource("title/win.txt");
    std::vector<std::string> winLines;
    if (winData != nullptr)
    {
        std::string winStr(winData->begin(), winData->end());
        std::istringstream winStream(winStr);
        while (std::getline(winStream, line))
        {
            if (!line.empty() && line.back() == '\r')
            {
                line.pop_back();
            }
            winLines.push_back(line);
        }
    }

    std::string obfChars = "\247f\247k\247a\247b";
    util::Random random(0x7bf7d3L);

    for (size_t idx = 0; idx < winLines.size(); idx++)
    {
        line = winLines[idx];

        // Replace PLAYERNAME
        size_t pos;
        while ((pos = line.find("PLAYERNAME")) != std::string::npos)
        {
            line.replace(pos, 10, mc->session->username);
        }

        // Process obfuscated character sequences
        while ((pos = line.find(obfChars)) != std::string::npos)
        {
            std::string s2 = line.substr(0, pos);
            std::string s3 = line.substr(pos + obfChars.length());
            int count = random.nextInt(4) + 3;
            std::string randomStr = "XXXXXXXX";
            randomStr = randomStr.substr(0, count);
            line = s2 + "\247f\247k" + randomStr + s3;
        }

        if (line.length() == 0)
        {
            field_41044_b.push_back(line);
        }
        field_41044_b.push_back(line);
    }

    for (int j = 0; j < 16; j++)
    {
        field_41044_b.push_back("");
    }

    auto creditsData = TexturePackBase::readResource("title/credits.txt");
    if (creditsData != nullptr)
    {
        std::string creditsStr(creditsData->begin(), creditsData->end());
        std::istringstream creditsStream(creditsStr);
        while (std::getline(creditsStream, line))
        {
            if (!line.empty() && line.back() == '\r')
            {
                line.pop_back();
            }

            // Replace PLAYERNAME
            size_t pos;
            while ((pos = line.find("PLAYERNAME")) != std::string::npos)
            {
                line.replace(pos, 10, mc->session->username);
            }

            // Replace tabs with 4 spaces
            while ((pos = line.find('\t')) != std::string::npos)
            {
                line.replace(pos, 1, "    ");
            }

            if (line.length() == 0)
            {
                field_41044_b.push_back(line);
            }
            field_41044_b.push_back(line);
        }
    }

    // Calculate wrapped line heights
    int wrapWidth = 274; // 0x0112
    fontRenderer->FONT_HEIGHT = 12;
    field_41045_c.resize(field_41044_b.size());
    for (size_t k = 0; k < field_41044_b.size(); k++)
    {
        field_41045_c[k] = fontRenderer->splitStringWidth(field_41044_b[k], wrapWidth);
        field_41042_d += field_41045_c[k];
    }
    fontRenderer->FONT_HEIGHT = 8;
}

void GuiWinGame::func_41040_b(int, int, float partialTicks)
{
    Tessellator* tessellator = &Tessellator::instance;
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("%blur%/gui/background.png"));
    tessellator->startDrawingQuads();
    tessellator->setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
    float f1 = 0.0f - ((float)updateCounter + partialTicks) * 0.5f * field_41043_e;
    float f2 = (float)height - ((float)updateCounter + partialTicks) * 0.5f * field_41043_e;
    float f3 = 0.015625f;
    float f4 = (((float)updateCounter + partialTicks) - 0.0f) * 0.02f;
    float f5 = (float)(field_41042_d + height + height + 24) / field_41043_e;
    float f6 = (f5 - 20.0f - ((float)updateCounter + partialTicks)) * 0.005f;
    if (f6 < f4)
    {
        f4 = f6;
    }
    if (f4 > 1.0f)
    {
        f4 = 1.0f;
    }
    f4 *= f4;
    f4 = (f4 * 96.0f) / 255.0f;
    tessellator->setColorOpaque_F(f4, f4, f4);
    tessellator->addVertexWithUV(0.0, height, zLevel, 0.0, f1 * f3);
    tessellator->addVertexWithUV((float)width, height, zLevel, (float)width * f3, f1 * f3);
    tessellator->addVertexWithUV((float)width, 0.0, zLevel, (float)width * f3, f2 * f3);
    tessellator->addVertexWithUV(0.0, 0.0, zLevel, 0.0, f2 * f3);
    tessellator->draw();
}

void GuiWinGame::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    func_41040_b(mouseX, mouseY, partialTicks);
    Tessellator* tessellator = &Tessellator::instance;
    int wrapWidth = 274; // 0x0112
    int k = width / 2 - wrapWidth / 2;
    int l = height + 50;
    float f1 = -((float)updateCounter + partialTicks) * field_41043_e;

    glPushMatrix();
    glTranslatef(0.0f, f1, 0.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/title/mclogo.png"));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    drawTexturedModalRect(k + 0, l + 0, 0, 0, 155, 44);
    drawTexturedModalRect(k + 155, l + 0, 0, 45, 155, 44);
    tessellator->setColorOpaque_I(0xffffff);
    fontRenderer->FONT_HEIGHT = 12;
    int i1 = l + 200;
    for (size_t j1 = 0; j1 < field_41044_b.size(); j1++)
    {
        int l1 = field_41045_c[j1];
        if (j1 == field_41044_b.size() - 1)
        {
            float f2 = ((float)i1 + f1) - (float)(height / 2 - l1 / 2);
            if (f2 < 0.0f)
            {
                glTranslatef(0.0f, -f2, 0.0f);
            }
        }
        if ((float)i1 + f1 + (float)l1 + 8.0f > 0.0f && (float)i1 + f1 < (float)height)
        {
            const std::string& s = field_41044_b[j1];
            if (s.substr(0, 3) == "[C]")
            {
                std::string centered = s.substr(3);
                fontRenderer->drawStringWithShadow(centered, k + (wrapWidth - fontRenderer->getStringWidth(centered)) / 2, i1, 0xffffff);
            }
            else
            {
                fontRenderer->field_41064_c.setSeed((long)j1 * 0xfca99533L + (long)(updateCounter / 4));
                fontRenderer->func_40609_a(s, k + 1, i1 + 1, wrapWidth, 0xffffff, true);
                fontRenderer->field_41064_c.setSeed((long)j1 * 0xfca99533L + (long)(updateCounter / 4));
                fontRenderer->func_40609_a(s, k, i1, wrapWidth, 0xffffff, false);
            }
        }
        i1 += l1;
    }
    fontRenderer->FONT_HEIGHT = 8;
    glPopMatrix();

    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("%blur%/misc/vignette.png"));
    glEnable(3042);
    glBlendFunc(0, 769);
    tessellator->startDrawingQuads();
    tessellator->setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
    tessellator->addVertexWithUV(0.0, height, zLevel, 0.0, 1.0);
    tessellator->addVertexWithUV((float)width, height, zLevel, 1.0, 1.0);
    tessellator->addVertexWithUV((float)width, 0.0, zLevel, 1.0, 0.0);
    tessellator->addVertexWithUV(0.0, 0.0, zLevel, 0.0, 0.0);
    tessellator->draw();
    glDisable(3042);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

