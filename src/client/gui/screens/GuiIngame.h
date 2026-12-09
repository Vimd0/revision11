#pragma once

#include "client/gui/Gui.h"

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

class ChatClickData;
class ChatLine;
class FontRenderer;
class ItemStack;
class RenderItem;

// Geometry of the circular touch feedback indicator. Kept in GUI pixels so
// the ring scales with the HUD and can be clamped to any viewport.
struct TouchFeedbackRingGeometry
{
    float centerX = 0.0f;
    float centerY = 0.0f;
    float outerRadius = 0.0f;
    float innerEdge = 0.0f;
};

TouchFeedbackRingGeometry computeTouchFeedbackRingGeometry(int pointerX, int pointerY, int viewportWidth, int viewportHeight);

// In-game HUD: hotbar, health, chat and debug overlays.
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
    void forgetItemStack(ItemStack* stack);
    bool highlightStackIsLive() const;

    // GuiNewChat surface
    void drawChat(int updateCounter);
    void refreshChat();
    void resetScroll();
    void scroll(int amount);
    void addToSentMessages(const std::string& s);
    std::vector<std::string>& getSentMessages();
    int getSentHistorySize() const;
    ChatClickData* func_73766_a(int mouseX, int mouseY);

    int getChatWidth();
    int getChatHeight();
    float getChatScale() const;
    int getVisibleLineCount();
    static int chatWidthFromSetting(float width);
    static int chatHeightFromSetting(float height);
    int getUpdateCounter() const;

    std::string field_933_a;
    float damageGuiPartialTime;

private:
    void renderBossHealth();
    void renderDebugInfo(int scaledWidth, int scaledHeight);
    void renderAnimatedCharacter(int scaledWidth, int scaledHeight, float partialTicks);
    void renderPumpkinBlur(int width, int height);
    void renderVignette(float playerBrightness, int width, int height);
    void renderPortalOverlay(float f, int width, int height);
    void renderInventorySlot(int slot, int x, int y, float partialTicks);
    void renderTouchControls(int scaledWidth, int scaledHeight);
    void renderTouchFeedback(int scaledWidth, int scaledHeight);
    bool getChatOpen() const;

    static RenderItem itemRenderer;
    RevisionEngine::util::Random* rand;
    std::vector<ChatLine*> chatMessageList;
    client::Minecraft* mc;
    int updateCounter;
    std::string recordPlaying;
    int recordPlayingUpFor;
    bool recordIsPlaying;
    float prevVignetteBrightness;

    int animatedCharacterTimer;
    float hudAlpha;
    int hudOpacityTimer;
    int lastSelectedSlot;
    int lastHotbarSelectionSequence;

    // Java 1.5.2 GuiIngame: remaining ticks the held item name stays visible and the stack that name belongs to.
    int remainingHighlightTicks;
    ItemStack* highlightingItemStack;

    // GuiNewChat state
    std::vector<std::string> sentMessages;
    std::vector<ChatLine*> chatLines;
    int scrollOffset = 0;   // Java field_73768_d
    bool isScrolled = false; // Java field_73769_e
};

} // namespace RevisionEngine
