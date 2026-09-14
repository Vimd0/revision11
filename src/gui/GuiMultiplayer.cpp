#include "GuiMultiplayer.h"
#include "GuiButton.h"
#include "GuiSlotServer.h"
#include "GuiMainMenu.h"
#include "GuiScreenAddServer.h"
#include "GuiScreenServerList.h"
#include "GuiConnecting.h"
#include "GuiYesNo.h"
#include "world/ServerNBTStorage.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"
#include "common/StatCollector.h"
#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "client/Minecraft.h"

#include <algorithm>
#include <cstdio>
#include <sstream>

namespace RevisionEngine
{

std::mutex GuiMultiplayer::lock;
int GuiMultiplayer::threadsPending = 0;

GuiMultiplayer::GuiMultiplayer(GuiScreen* parent) : parentScreen(parent), serverSlotContainer(nullptr), selectedServer(-1), buttonEdit(nullptr), buttonSelect(nullptr), buttonDelete(nullptr), deleteClicked(false), addClicked(false), editClicked(false), directClicked(false), tempServer(nullptr)
{
}

GuiMultiplayer::~GuiMultiplayer()
{
    for (auto* s : serverList)
    {
        delete s;
    }
    serverList.clear();
}

void GuiMultiplayer::initGui()
{
    loadServerList();
    controlList.clear();
    serverSlotContainer = new GuiSlotServer(this);
    initGuiControls();
}

void GuiMultiplayer::initGuiControls()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(buttonEdit = new GuiButton(7, width / 2 - 154, height - 28, 70, 20, stringtranslate->translateKey("selectServer.edit")));
    controlList.push_back(buttonDelete = new GuiButton(2, width / 2 - 74, height - 28, 70, 20, stringtranslate->translateKey("selectServer.delete")));
    controlList.push_back(buttonSelect = new GuiButton(1, width / 2 - 154, height - 52, 100, 20, stringtranslate->translateKey("selectServer.select")));
    controlList.push_back(new GuiButton(4, width / 2 - 50, height - 52, 100, 20, stringtranslate->translateKey("selectServer.direct")));
    controlList.push_back(new GuiButton(3, width / 2 + 4 + 50, height - 52, 100, 20, stringtranslate->translateKey("selectServer.add")));
    controlList.push_back(new GuiButton(8, width / 2 + 4, height - 28, 70, 20, stringtranslate->translateKey("selectServer.refresh")));
    controlList.push_back(new GuiButton(0, width / 2 + 4 + 76, height - 28, 75, 20, stringtranslate->translateKey("gui.cancel")));
    bool flag = selectedServer >= 0 && selectedServer < static_cast<int>(serverList.size());
    buttonSelect->enabled = flag;
    buttonEdit->enabled = flag;
    buttonDelete->enabled = flag;
}

void GuiMultiplayer::loadServerList()
{
    try
    {
        nbt::NBTTagCompound* nbt = nbt::CompressedStreamTools::writeMapToFileUncompressed(
            mc->dataDir + "/servers.dat");
        if (nbt == nullptr)
        {
            return;
        }
        nbt::NBTTagList* nbttaglist = nbt->getTagList("servers");
        serverList.clear();
        for (int i = 0; i < nbttaglist->tagCount(); i++)
        {
            nbt::NBTTagCompound* entry =
                dynamic_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
            if (entry != nullptr)
            {
                serverList.push_back(ServerNBTStorage::createServerNBTStorage(entry));
            }
        }
        delete nbt;
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "GuiMultiplayer: failed to load servers.dat: %s\n", e.what());
    }
}

void GuiMultiplayer::saveServerList()
{
    try
    {
        nbt::NBTTagList* nbttaglist = new nbt::NBTTagList();
        for (int i = 0; i < static_cast<int>(serverList.size()); i++)
        {
            nbttaglist->setTag(serverList[i]->getCompoundTag());
        }
        nbt::NBTTagCompound* nbt = new nbt::NBTTagCompound();
        nbt->setTag("servers", nbttaglist);
        nbt::CompressedStreamTools::saveMapToFileWithBackup(*nbt, mc->dataDir + "/servers.dat");
        delete nbt;
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "GuiMultiplayer: failed to save servers.dat: %s\n", e.what());
    }
}

void GuiMultiplayer::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false) — no-op.
}

void GuiMultiplayer::updateScreen()
{
}

void GuiMultiplayer::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 2)
    {
        // Delete server
        if (selectedServer >= 0 && selectedServer < static_cast<int>(serverList.size()))
        {
            std::string s = serverList[selectedServer]->name;
            if (!s.empty())
            {
                deleteClicked = true;
                StringTranslate* stringtranslate = StringTranslate::getInstance();
                std::string s1 = stringtranslate->translateKey("selectServer.deleteQuestion");
                std::string s2 = "'" + s + "' " + stringtranslate->translateKey("selectServer.deleteWarning");
                std::string s3 = stringtranslate->translateKey("selectServer.deleteButton");
                std::string s4 = stringtranslate->translateKey("gui.cancel");
                GuiYesNo* guiyesno = new GuiYesNo(this, s1, s2, s3, s4, selectedServer);
                mc->displayGuiScreen(guiyesno);
            }
        }
    }
    else if (guibutton->id == 1)
    {
        joinServer(selectedServer);
    }
    else if (guibutton->id == 4)
    {
        // Direct connect
        directClicked = true;
        mc->displayGuiScreen(new GuiScreenServerList(this, tempServer = new ServerNBTStorage(StatCollector::translateToLocal("selectServer.defaultName"), "")));
    }
    else if (guibutton->id == 3)
    {
        // Add server
        addClicked = true;
        mc->displayGuiScreen(new GuiScreenAddServer(this, tempServer = new ServerNBTStorage(StatCollector::translateToLocal("selectServer.defaultName"), "")));
    }
    else if (guibutton->id == 7)
    {
        // Edit server
        editClicked = true;
        ServerNBTStorage* servernbtstorage = serverList[selectedServer];
        mc->displayGuiScreen(new GuiScreenAddServer(this, tempServer = new ServerNBTStorage(servernbtstorage->name, servernbtstorage->host)));
    }
    else if (guibutton->id == 0)
    {
        mc->displayGuiScreen(parentScreen);
    }
    else if (guibutton->id == 8)
    {
        // Refresh — re-create the screen
        mc->displayGuiScreen(new GuiMultiplayer(parentScreen));
    }
    else
    {
        serverSlotContainer->actionPerformed(guibutton);
    }
}

void GuiMultiplayer::deleteWorld(bool confirmed, int index)
{
    if (deleteClicked)
    {
        deleteClicked = false;
        if (confirmed && index >= 0 && index < static_cast<int>(serverList.size()))
        {
            delete serverList[index];
            serverList.erase(serverList.begin() + index);
            saveServerList();
        }
        mc->displayGuiScreen(this);
    }
    else if (directClicked)
    {
        directClicked = false;
        if (confirmed)
        {
            joinServer(tempServer);
        }
        else
        {
            mc->displayGuiScreen(this);
        }
    }
    else if (addClicked)
    {
        addClicked = false;
        if (confirmed)
        {
            serverList.push_back(tempServer);
            saveServerList();
        }
        else
        {
            delete tempServer;
        }
        tempServer = nullptr;
        mc->displayGuiScreen(this);
    }
    else if (editClicked)
    {
        editClicked = false;
        if (confirmed && selectedServer >= 0
            && selectedServer < static_cast<int>(serverList.size()))
        {
            ServerNBTStorage* servernbtstorage = serverList[selectedServer];
            servernbtstorage->name = tempServer->name;
            servernbtstorage->host = tempServer->host;
            saveServerList();
        }
        delete tempServer;
        tempServer = nullptr;
        mc->displayGuiScreen(this);
    }
}

int GuiMultiplayer::parseIntWithDefault(const std::string& s, int defaultValue)
{
    try
    {
        return std::stoi(s);
    }
    catch (...)
    {
        return defaultValue;
    }
}

void GuiMultiplayer::keyTyped(char c, int)
{
    if (c == '\r')
    {
        actionPerformed(controlList[2]);
    }
}

void GuiMultiplayer::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiMultiplayer::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    tooltipText.clear();
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    serverSlotContainer->drawScreen(mouseX, mouseY, partialTicks);
    drawCenteredString(fontRenderer, stringtranslate->translateKey("multiplayer.title"), width / 2, 20, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
    if (!tooltipText.empty())
    {
        drawTooltip(tooltipText, mouseX, mouseY);
    }
}

void GuiMultiplayer::drawTooltip(const std::string& s, int mouseX, int mouseY)
{
    if (s.empty())
    {
        return;
    }
    int k = mouseX + 12;
    int l = mouseY - 12;
    int i1 = fontRenderer->getStringWidth(s);
    drawGradientRect(k - 3, l - 3, k + i1 + 3, l + 8 + 3, 0xc0000000, 0xc0000000);
    fontRenderer->drawStringWithShadow(s, k, l, -1);
}

void GuiMultiplayer::joinServer(int index)
{
    if (index >= 0 && index < static_cast<int>(serverList.size()))
    {
        joinServer(serverList[index]);
    }
}

void GuiMultiplayer::joinServer(ServerNBTStorage* servernbtstorage)
{
    std::string s = servernbtstorage->host;

    // Parse IPv4/IPv6 host:port
    std::string host;
    int port = 25565;

    if (!s.empty() && s[0] == '[')
    {
        // IPv6: [host]:port or [host]
        size_t closeBracket = s.find(']');
        if (closeBracket != std::string::npos)
        {
            host = s.substr(1, closeBracket - 1);
            std::string remainder = s.substr(closeBracket + 1);
            // trim
            auto start = remainder.find_first_not_of(" \t");
            if (start != std::string::npos && remainder[start] == ':')
            {
                std::string portStr = remainder.substr(start + 1);
                port = parseIntWithDefault(portStr, 25565);
            }
        }
        else
        {
            host = s;
        }
    }
    else
    {
        // host:port or just host
        size_t lastColon = s.rfind(':');
        if (lastColon != std::string::npos)
        {
            host = s.substr(0, lastColon);
            std::string portStr = s.substr(lastColon + 1);
            port = parseIntWithDefault(portStr, 25565);
        }
        else
        {
            host = s;
        }
    }

    mc->displayGuiScreen(new GuiConnecting(mc, host, port));
}

} // namespace RevisionEngine
