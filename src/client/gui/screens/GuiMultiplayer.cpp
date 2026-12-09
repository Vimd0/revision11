#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiSlotServer.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/screens/GuiScreenAddServer.h"
#include "client/gui/screens/GuiScreenServerList.h"
#include "client/gui/screens/GuiConnecting.h"
#include "client/gui/screens/GuiYesNo.h"
#include "world/level/storage/ServerNBTStorage.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"
#include "locale/StatCollector.h"
#include "client/gui/screens/ChatAllowedCharacters.h"
#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "network/DataStream.h"
#include "network/packet/Packet.h"
#include "network/Socket.h"
#include "server/LanServer.h"
#include "server/LanServerList.h"
#include "server/ThreadLanServerFind.h"
#include "client/Minecraft.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <sstream>

namespace RevisionEngine
{

std::mutex GuiMultiplayer::lock;
int GuiMultiplayer::threadsPending = 0;

std::mutex& GuiMultiplayer::getLock()
{
    return lock;
}

int GuiMultiplayer::getThreadsPending()
{
    return threadsPending;
}

void GuiMultiplayer::incrementThreadsPending()
{
    threadsPending++;
}

void GuiMultiplayer::decrementThreadsPending()
{
    threadsPending--;
}

void GuiMultiplayer::pollServer(ServerNBTStorage* servernbtstorage)
{
    const std::string& s = servernbtstorage->host;

    // Parse IPv4/IPv6 host:port (same rules as joinServer).
    std::string host;
    int port = 25565;

    if (!s.empty() && s[0] == '[')
    {
        const std::size_t closeBracket = s.find(']');
        if (closeBracket != std::string::npos)
        {
            host = s.substr(1, closeBracket - 1);
            const std::string remainder = s.substr(closeBracket + 1);
            const std::size_t start = remainder.find_first_not_of(" \t");
            if (start != std::string::npos && remainder[start] == ':')
            {
                port = parseIntWithDefault(remainder.substr(start + 1), 25565);
            }
        }
        else
        {
            host = s;
        }
    }
    else
    {
        const std::size_t lastColon = s.rfind(':');
        if (lastColon != std::string::npos)
        {
            host = s.substr(0, lastColon);
            port = parseIntWithDefault(s.substr(lastColon + 1), 25565);
        }
        else
        {
            host = s;
        }
    }

    Socket socket;
    socket.connect(host, static_cast<unsigned short>(port));
    socket.setTrafficClass(18);
    socket.setTimeout(3000);

    const std::uint8_t request = 254;
    socket.write(&request, 1);

    std::uint8_t response = 0;
    if (socket.read(&response, 1) != 1)
    {
        throw std::runtime_error("Connection timed out");
    }
    if (response != 255)
    {
        throw std::runtime_error("Bad message");
    }

    DataInputBuffer reader([&socket](std::uint8_t* buffer, std::size_t length) {
        return socket.read(buffer, length);
    });
    std::string s4 = Packet::readString(reader, 256);

    for (std::size_t k = 0; k < s4.size(); ++k)
    {
        if (s4[k] != static_cast<char>(0xA7) && ChatAllowedCharacters::getAllowedCharacters().find(s4[k]) == std::string::npos)
        {
            s4[k] = '?';
        }
    }

    // String.split("\247") — split on the section-sign character.
    std::vector<std::string> as1;
    std::string current;
    for (std::size_t k = 0; k < s4.size(); ++k)
    {
        if (s4[k] == static_cast<char>(0xA7))
        {
            as1.push_back(current);
            current.clear();
        }
        else
        {
            current.push_back(s4[k]);
        }
    }
    as1.push_back(current);

    std::string greeting = as1.empty() ? "" : as1[0];
    int playersOnline = -1;
    int playersMax = -1;
    if (as1.size() > 1)
    {
        playersOnline = parseIntWithDefault(as1[1], -1);
    }
    if (as1.size() > 2)
    {
        playersMax = parseIntWithDefault(as1[2], -1);
    }
    servernbtstorage->motd = "\247" "7" + greeting;
    if (playersOnline >= 0 && playersMax > 0)
    {
        servernbtstorage->playerCount = "\247" "7" + std::to_string(playersOnline) + "\247" "8/\247" "7" + std::to_string(playersMax);
    }
    else
    {
        servernbtstorage->playerCount = "\247" "8???";
    }
    socket.close();
}

GuiMultiplayer::GuiMultiplayer(GuiScreen* parent) : parentScreen(parent), serverSlotContainer(nullptr), selectedServer(-1), ticksOpened(0), buttonEdit(nullptr), buttonSelect(nullptr), buttonDelete(nullptr), deleteClicked(false), addClicked(false), editClicked(false), directClicked(false), tempServer(nullptr)
{
}

GuiMultiplayer::~GuiMultiplayer()
{
    serverList.clear();
}

void GuiMultiplayer::initGui()
{
    loadServerList();
    LanServerList::getInstance().clear();
    ThreadLanServerFind::start();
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
    bool flag = selectedServer >= 0 && selectedServer < serverSlotContainer->getSize();
    buttonSelect->enabled = flag;
    bool flagInternet = selectedServer >= 0 && selectedServer < static_cast<int>(serverList.size());
    buttonEdit->enabled = flagInternet;
    buttonDelete->enabled = flagInternet;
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
                serverList.push_back(std::shared_ptr<ServerNBTStorage>(ServerNBTStorage::createServerNBTStorage(entry)));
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
    ThreadLanServerFind::stop();
}

void GuiMultiplayer::updateScreen()
{
    ticksOpened++;
    if (LanServerList::getInstance().getWasUpdated())
    {
        listofLanServers = LanServerList::getInstance().getLanServers();
        LanServerList::getInstance().setWasNotUpdated();
    }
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
        ServerNBTStorage* servernbtstorage = serverList[selectedServer].get();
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
            serverList.push_back(std::shared_ptr<ServerNBTStorage>(tempServer));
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
ServerNBTStorage* servernbtstorage = serverList[selectedServer].get();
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

void GuiMultiplayer::keyTyped(const std::string& c, int)
{
    if (c == "\r")
    {
        actionPerformed(controlList[2]);
    }
}

void GuiMultiplayer::mouseClicked(int mouseX, int mouseY, int button)
{
    // Start the list gesture before the base class may act on a button and
    // replace this screen (desktop presses fire actionPerformed immediately).
    if (button == 0 && serverSlotContainer != nullptr)
    {
        serverSlotContainer->touchDown(mouseX, mouseY);
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiMultiplayer::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (clickedButton == 0 && serverSlotContainer != nullptr)
    {
        serverSlotContainer->touchDrag(mouseX, mouseY);
    }
}

void GuiMultiplayer::scrollScreen(float amount)
{
    if (serverSlotContainer != nullptr)
    {
        serverSlotContainer->scrollBy(amount);
    }
}

void GuiMultiplayer::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && serverSlotContainer != nullptr &&
        serverSlotContainer->touchUp(mouseX, mouseY))
    {
        // A double-click may have joined a server and replaced this screen.
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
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
        joinServer(serverList[index].get());
        return;
    }
    const int lanIndex = index - static_cast<int>(serverList.size());
    if (lanIndex >= 0 && lanIndex < static_cast<int>(listofLanServers.size()))
    {
        const std::shared_ptr<LanServer> lan = listofLanServers[lanIndex];
        ServerNBTStorage* storage = new ServerNBTStorage(lan->getServerMotd(), lan->getServerIpPort());
        joinServer(storage);
        delete storage;
    }
}

int GuiMultiplayer::getServerListSize() const
{
    return static_cast<int>(serverList.size());
}

int GuiMultiplayer::getLanServerCount() const
{
    return static_cast<int>(listofLanServers.size());
}

std::string GuiMultiplayer::getLanAddress(int index) const
{
    if (index < 0 || index >= static_cast<int>(listofLanServers.size()))
    {
        return "";
    }
    return listofLanServers[index]->getServerIpPort();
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
