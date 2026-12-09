#pragma once

#include "client/gui/components/GuiButton.h"

namespace RevisionEngine::util
{
    enum class EnumOptions;
}

namespace RevisionEngine
{

// Slider button that edits a floating-point option.
class GuiSlider : public GuiButton
{
public:
    GuiSlider(int id, int x, int y, util::EnumOptions* options, const std::string& text, float value);
    ~GuiSlider() = default;

    void mouseDragged(client::Minecraft* minecraft, int mouseX, int mouseY) override;
    bool mousePressed(client::Minecraft* minecraft, int mouseX, int mouseY) override;
    void mouseReleased(int mouseX, int mouseY) override;

    float sliderValue;
    bool dragging;

protected:
    int getHoverState(bool mouseOver) override;

private:
    util::EnumOptions* idFloat;
};

} // namespace RevisionEngine

