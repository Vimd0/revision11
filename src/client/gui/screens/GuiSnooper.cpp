#include "client/gui/screens/GuiSnooper.h"
#include "client/gui/components/GuiSnooperList.h"

#include "client/gui/components/GuiButton.h"
#include "client/Minecraft.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"
#include "client/gui/FontRenderer.h"
#include "client/EnumOptions.h"
#include "client/GameSettings.h"

#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <versionhelpers.h>
#else
#include <thread>
#include <unistd.h>
#endif

namespace RevisionEngine
{

namespace
{
std::string trimString(const std::string& s)
{
    const auto first = s.find_first_not_of(" \t\n\r");
    if (first == std::string::npos)
    {
        return std::string();
    }
    const auto last = s.find_last_not_of(" \t\n\r");
    return s.substr(first, last - first + 1);
}
} // namespace

GuiSnooper::GuiSnooper(GuiScreen* parent, util::GameSettings* gamesettings) : snooperGuiScreen(parent), snooperGameSettings(gamesettings), snooperList(nullptr), buttonAllowSnooping(nullptr)
{
}

GuiSnooper::~GuiSnooper()
{
    delete snooperList;
}

void GuiSnooper::initGui()
{
    snooperTitle = StatCollector::translateToLocal("options.snooper.title");
    const std::string desc = StatCollector::translateToLocal("options.snooper.desc");
    field_74101_n = fontRenderer->listFormattedStringToWidth(desc, width - 30);

    field_74098_c.clear();
    field_74096_d.clear();
    buttonAllowSnooping = new GuiButton(1, width / 2 - 152, height - 30, 150, 20, snooperGameSettings->getKeyBinding(util::EnumOptions::SnooperEnabled));
    controlList.push_back(buttonAllowSnooping);
    controlList.push_back(new GuiButton(2, width / 2 + 2, height - 30, 150, 20, StringTranslate::getInstance()->translateKey("gui.done")));

    collectSnooperStats();

    snooperList = new GuiSnooperList(this);
}

void GuiSnooper::scrollScreen(float amount)
{
    if (snooperList != nullptr)
    {
        snooperList->scrollBy(amount);
    }
}

void GuiSnooper::collectSnooperStats()
{
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%u", static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count() & 0xffffffffu));
    field_74098_c.push_back("snooper_token");
    field_74096_d.push_back(buf);

#ifdef _WIN32
    field_74098_c.push_back("os_name");
    field_74096_d.push_back("Windows");
    field_74098_c.push_back("os_version");
    // GetVersionEx is deprecated; derive the version from versionhelpers.
    const char* osVersion = "older";
    if (IsWindows10OrGreater())
    {
        osVersion = "10+";
    }
    else if (IsWindows8OrGreater())
    {
        osVersion = "8";
    }
    else if (IsWindows7OrGreater())
    {
        osVersion = "7";
    }
    field_74096_d.push_back(osVersion);
#endif

    field_74098_c.push_back("os_architecture");
    field_74096_d.push_back(sizeof(void*) == 8 ? "amd64" : "x86");

    field_74098_c.push_back("version");
    field_74096_d.push_back(client::Minecraft::VERSION);

    field_74098_c.push_back("memory_total");
    field_74096_d.push_back(trimString(std::to_string(0)));
    field_74098_c.push_back("memory_max");
    field_74096_d.push_back(trimString(std::to_string(0)));
    field_74098_c.push_back("memory_free");
    field_74096_d.push_back(trimString(std::to_string(0)));

#ifdef _WIN32
    SYSTEM_INFO sysinfo{};
    GetSystemInfo(&sysinfo);
    field_74098_c.push_back("cpu_cores");
    field_74096_d.push_back(std::to_string(static_cast<int>(sysinfo.dwNumberOfProcessors)));
#else
    field_74098_c.push_back("cpu_cores");
    field_74096_d.push_back(std::to_string(static_cast<int>(std::thread::hardware_concurrency())));
#endif

    const std::size_t valueWidth = static_cast<std::size_t>(width - 220);
    for (std::string& value : field_74096_d)
    {
        value = fontRenderer->trimStringToWidth(value, static_cast<int>(valueWidth));
    }
}

void GuiSnooper::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }

    if (guibutton->id == 2)
    {
        snooperGameSettings->saveOptions();
        mc->displayGuiScreen(snooperGuiScreen);
    }

    if (guibutton->id == 1)
    {
        snooperGameSettings->setOptionValue(util::EnumOptions::SnooperEnabled, 1);
        guibutton->displayString = snooperGameSettings->getKeyBinding(util::EnumOptions::SnooperEnabled);
    }
}

void GuiSnooper::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    snooperList->drawScreen(mouseX, mouseY, partialTicks);
    drawCenteredString(fontRenderer, snooperTitle, width / 2, 8, 0xffffff);
    int var4 = 22;
    for (const std::string& var8 : field_74101_n)
    {
        drawCenteredString(fontRenderer, var8, width / 2, var4, 0x808080);
        var4 += fontRenderer->FONT_HEIGHT;
    }

    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
