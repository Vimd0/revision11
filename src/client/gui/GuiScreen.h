#pragma once

#include "client/gui/Gui.h"

#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class FontRenderer;
class GuiButton;
class GuiParticle;

class GuiScreen : public Gui
{
public:
    GuiScreen();
    virtual ~GuiScreen();

    virtual void drawScreen(int mouseX, int mouseY, float partialTicks);
    virtual void keyTyped(const std::string& c, int keyCode);
    static std::string getClipboardString();
    static void setClipboardString(const std::string& s);
    virtual void mouseClicked(int mouseX, int mouseY, int button);
    virtual void mouseMovedOrUp(int mouseX, int mouseY, int button);
    virtual void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick);
    void getScaledMousePosition(int& x, int& y) const;

    int touchscreenClickCount = 0; // Java field_92018_d: touchscreen event debounce counter.
    void suppressNextTouchRelease();
    virtual void actionPerformed(GuiButton* button);
    void setWorldAndResolution(class client::Minecraft* minecraft, int width, int height);
    virtual void initGui();
    void handleInput();
    virtual void handleMouseInput();
    virtual void handleKeyboardInput();
    virtual void updateScreen();
    virtual void onGuiClosed();
    virtual void drawDefaultBackground();
    void drawWorldBackground(int tint);
    void drawBackground(int tint);
    static void setPanoramaNight(bool night);
    static bool isPanoramaNight();
    virtual bool doesGuiPauseGame();
    virtual void scrollScreen(float amount) { (void)amount; }
    virtual void panScreen(float dx, float dy) { (void)dx; scrollScreen(dy * 0.4f); }
    virtual void rotatePreview(float degrees) { (void)degrees; }
    virtual void animatePreview(int direction) { (void)direction; }
    virtual float previewRotateDeadzone() const { return 0.0f; }
    virtual float previewAnimateDeadzone() const { return 0.0f; }
    virtual void shoulderButton(int direction) { (void)direction; }
    virtual bool isControllerHoldingItem() const { return false; }
    virtual bool keyboardPansScreen() const { return false; }
    virtual void deleteWorld(bool flag, int index);
    virtual void confirmClicked(bool flag, int id);
    virtual void selectNextField();

    client::Minecraft* mc;
    int width;
    int height;
    std::vector<GuiButton*> controlList;
    bool allowUserInput;
    FontRenderer* fontRenderer;
    GuiParticle* guiParticles;

protected:
    GuiButton* selectedButton;

private:
    bool ignoreNextTouchRelease = false;
    void drawConsolePanorama();
};

} // namespace RevisionEngine

