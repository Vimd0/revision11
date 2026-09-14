#pragma once

#include "Gui.h"

#include <string>
#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class ChatLine;
class FontRenderer;
class RenderItem;

class GuiIngame : public Gui
{
public:
    GuiIngame(client::Minecraft* minecraft);
    virtual ~GuiIngame();

    void renderGameOverlay(float partialTicks, bool hasScreen, int mouseX, int mouseY);
    void updateTick();
    void clearChatMessages();
    void addChatMessage(const std::string& s);
    void addChatMessageTranslate(const std::string& s);
    void setRecordPlayingMessage(const std::string& s);

    std::string field_933_a;
    float damageGuiPartialTime;

private:
    void renderBossHealth();
    void renderDebugInfo(int scaledWidth, int scaledHeight);
    void renderPumpkinBlur(int width, int height);
    void renderVignette(float playerBrightness, int width, int height);
    void renderPortalOverlay(float f, int width, int height);
    void renderInventorySlot(int slot, int x, int y, float partialTicks);

    static RenderItem itemRenderer;
    RevisionEngine::util::Random* rand;
    std::vector<ChatLine*> chatMessageList;
    client::Minecraft* mc;
    int updateCounter;
    std::string recordPlaying;
    int recordPlayingUpFor;
    bool recordIsPlaying;
    float prevVignetteBrightness;
    int heldItemHighlight;
};

} // namespace RevisionEngine

