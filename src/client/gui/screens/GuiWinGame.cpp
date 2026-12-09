#include "client/gui/screens/GuiWinGame.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "platform/GL.h"
#include "client/Minecraft.h"
#include "client/Session.h"
#include "client/sound/SoundManager.h"
#include "locale/StringTranslate.h"
#include "client/GameSettings.h"
#include "platform/AppPlatform.h"

namespace RevisionEngine
{

GuiWinGame::GuiWinGame() : updateCounter(0), field_41042_d(0), field_41043_e(0.5f), creditsOnly(false), trailerStarted(false)
{
}

GuiWinGame::GuiWinGame(bool creditsOnlyMode) : GuiWinGame()
{
    creditsOnly = creditsOnlyMode;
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

void GuiWinGame::mouseClicked(int mouseX, int mouseY, int button)
{
    const bool touchInput = mc != nullptr && mc->gameSettings != nullptr && platform::AppPlatform::get().usesTouchscreen(mc->gameSettings->touchscreen);
    if (touchInput && button == 0)
    {
        func_41041_e();
        return;
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiWinGame::func_41041_e()
{
    if (creditsOnly)
    {
        if (mc->sndManager != nullptr)
        {
            mc->sndManager->stopMenuTrailer();
        }
        mc->displayGuiScreen(nullptr);
        return;
    }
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

float GuiWinGame::contentScrollTicks() const
{
    const int contentTop = creditsOnly ? 30 : (height + 50);
    const int creditsGap = creditsOnly ? 70 : 200;
    return (float)(contentTop + creditsGap + field_41042_d + height - 226) / field_41043_e;
}

void GuiWinGame::updateScreen()
{
    updateCounter++;
    if ((float)updateCounter > contentScrollTicks())
    {
        func_41041_e();
    }
}

void GuiWinGame::initGui()
{
    if (creditsOnly && !trailerStarted)
    {
        trailerStarted = true;
        if (mc->sndManager != nullptr)
        {
            mc->sndManager->playMenuTrailer();
        }
    }

    if (!field_41044_b.empty())
    {
        return;
    }

    std::string line;

    if (!creditsOnly)
    {
        // Read the win screen text from resource root
        std::vector<std::string> winLines;
        StringTranslate::loadJsonStringList(StringTranslate::resourcePath("title/win.json"), winLines);

        const std::string obfChars = "\xc2\xa7" "f\xc2\xa7" "k\xc2\xa7" "a\xc2\xa7" "b";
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
                line = s2 + "\xc2\xa7" "f\xc2\xa7" "k" + randomStr + s3;
            }

            const std::vector<std::string> wrapped = fontRenderer->listFormattedStringToWidth(line, 274);
            field_41044_b.insert(field_41044_b.end(), wrapped.begin(), wrapped.end());
            field_41044_b.push_back("");
        }
    }

    // The end poem is separated from the credits by a few blank lines; the
    // title-screen credits begin with their first line instead.
    if (!creditsOnly)
    {
        for (int j = 0; j < 8; j++)
        {
            field_41044_b.push_back("");
        }
    }

    auto appendCreditsFile = [&](const char* path)
    {
        std::vector<std::string> creditsLines;
        StringTranslate::loadJsonStringList(StringTranslate::resourcePath(path), creditsLines);
        for (size_t idx = 0; idx < creditsLines.size(); idx++)
        {
            line = creditsLines[idx];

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

            const std::vector<std::string> wrapped = fontRenderer->listFormattedStringToWidth(line, 274);
            field_41044_b.insert(field_41044_b.end(), wrapped.begin(), wrapped.end());
            field_41044_b.push_back("");
        }
    };

    if (creditsOnly)
    {
        // The title-screen credits match the selected title logo.
        const int logoType = mc->gameSettings != nullptr ? mc->gameSettings->logo : 0;
        appendCreditsFile(logoType == 1 ? "title/credits_rev11.json" : "title/credits.json");
    }
    else
    {
        // The Ender Dragon ending shows the Revision11 credits too.
        appendCreditsFile("title/credits.json");
        appendCreditsFile("title/credits_rev11.json");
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
    fontRenderer->FONT_HEIGHT = 9;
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
    float f5 = contentScrollTicks();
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
    int l = creditsOnly ? 30 : (height + 50);
    float f1 = -((float)updateCounter + partialTicks) * field_41043_e;

    glPushMatrix();
    glTranslatef(0.0f, f1, 0.0f);
    const int logoType = mc->gameSettings != nullptr ? mc->gameSettings->logo : 0;
    if (logoType == 2)
    {
        drawTitleBlockLogo(mc, k + wrapWidth / 2, l + 22);
    }
    else
    {
        const bool revision11Logo = logoType == 1;
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture(revision11Logo ? "/title/revlogo.png" : "/title/mclogo.png"));
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        drawTexturedModalRect(k + (revision11Logo ? 2 : 0), l + 0, 0, 0, 155, 44);
        drawTexturedModalRect(k + 155 + (revision11Logo ? -11 : 0), l + 0, 0, 45, 155, 44);
    }
    tessellator->setColorOpaque_I(0xffffff);
    fontRenderer->FONT_HEIGHT = 12;
    int i1 = l + (creditsOnly ? 70 : 200);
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
                // Java sets the seed once per line per update and lets the
                // shadow pass consume the random obfuscation stream before the
                // normal pass, so both passes shimmer together.
                fontRenderer->field_41064_c.setSeed((long)j1 * 0xfca99533L + (long)(updateCounter / 4));
                fontRenderer->func_40609_a(s, k + 1, i1 + 1, wrapWidth, 0xffffff, true);
                fontRenderer->func_40609_a(s, k, i1, wrapWidth, 0xffffff, false);
            }
        }
        i1 += l1;
    }
    fontRenderer->FONT_HEIGHT = 9;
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

