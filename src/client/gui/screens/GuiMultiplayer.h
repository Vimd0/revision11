#pragma once

#include "client/gui/GuiScreen.h"

#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace RevisionEngine
{

class GuiButton;
class GuiSlotServer;
class LanServer;
class ServerNBTStorage;

class GuiMultiplayer : public GuiScreen
{
public:
    GuiMultiplayer(GuiScreen* parent);
    ~GuiMultiplayer() override;

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void deleteWorld(bool confirmed, int index) override;

    static std::mutex& getLock();
    static int getThreadsPending();
    static void incrementThreadsPending();
    static void decrementThreadsPending();
    static void pollServer(ServerNBTStorage* servernbtstorage);
    void joinServer(int index);
    int getServerListSize() const;
    int getLanServerCount() const;
    std::string getLanAddress(int index) const;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void scrollScreen(float amount) override;

private:
    void initGuiControls();
    void loadServerList();
    void saveServerList();
    void joinServer(ServerNBTStorage* server);
    static int parseIntWithDefault(const std::string& s, int defaultValue);
    void drawTooltip(const std::string& text, int mouseX, int mouseY);

    GuiScreen* parentScreen;
    GuiSlotServer* serverSlotContainer;
    std::vector<std::shared_ptr<ServerNBTStorage>> serverList;
    std::vector<std::shared_ptr<LanServer>> listofLanServers;
    int selectedServer;
    int ticksOpened;
    GuiButton* buttonEdit;
    GuiButton* buttonSelect;
    GuiButton* buttonDelete;
    bool deleteClicked;
    bool addClicked;
    bool editClicked;
    bool directClicked;
    std::string tooltipText;
    ServerNBTStorage* tempServer;

    // Statics for GuiSlotServer access (package-private in Java).
    static std::mutex lock;
    static int threadsPending;

    friend class GuiSlotServer;
};

} // namespace RevisionEngine

