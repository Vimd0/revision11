#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

class NetClientHandler;

// Loading screen shown while terrain arrives from the server.
class GuiDownloadTerrain : public GuiScreen
{
public:
    explicit GuiDownloadTerrain(NetClientHandler* netHandler);
    ~GuiDownloadTerrain() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    NetClientHandler* netHandler;
    int updateCounter;
};

} // namespace RevisionEngine

