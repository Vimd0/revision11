#pragma once

#include "GuiScreen.h"

#include <mutex>
#include <string>
#include <vector>

namespace RevisionEngine
{

class GuiButton;
class GuiSlotServer;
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

protected:
    void keyTyped(char c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

private:
    void initGuiControls();
    void loadServerList();
    void saveServerList();
    void joinServer(int index);
    void joinServer(ServerNBTStorage* server);
    int parseIntWithDefault(const std::string& s, int defaultValue);
    void drawTooltip(const std::string& text, int mouseX, int mouseY);

    GuiScreen* parentScreen;
    GuiSlotServer* serverSlotContainer;
    std::vector<ServerNBTStorage*> serverList;
    int selectedServer;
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

