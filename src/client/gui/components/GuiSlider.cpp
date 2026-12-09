#include "client/gui/components/GuiSlider.h"

#include "client/Minecraft.h"
#include "client/EnumOptions.h"

#include "platform/GL.h"
#include "client/renderer/RenderEngine.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

GuiSlider::GuiSlider(int buttonId, int x, int y, util::EnumOptions* options, const std::string& text, float value) : GuiButton(buttonId, x, y, 150, 20, text), sliderValue(1.0f), dragging(false), idFloat(options)
{
    sliderValue = value;
}

int GuiSlider::getHoverState(bool)
{
    return 0;
}

void GuiSlider::mouseDragged(client::Minecraft* minecraft, int mouseX, int)
{
    if (!visible)
    {
        return;
    }
    if (dragging)
    {
        sliderValue = static_cast<float>(mouseX - (xPosition + 4)) / static_cast<float>(width - 8);
        if (sliderValue < 0.0f)
        {
            sliderValue = 0.0f;
        }
        if (sliderValue > 1.0f)
        {
            sliderValue = 1.0f;
        }
        minecraft->gameSettings->setOptionFloatValue(*idFloat, sliderValue);
        displayString = minecraft->gameSettings->getKeyBinding(*idFloat);
    }

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    drawTexturedModalRect(xPosition + static_cast<int>(sliderValue * static_cast<float>(width - 8)), yPosition, 0, 66, 4, 20);
    drawTexturedModalRect(xPosition + static_cast<int>(sliderValue * static_cast<float>(width - 8)) + 4, yPosition, 196, 66, 4, 20);
}

bool GuiSlider::mousePressed(client::Minecraft* minecraft, int mouseX, int mouseY)
{
    if (GuiButton::mousePressed(minecraft, mouseX, mouseY))
    {
        sliderValue = static_cast<float>(mouseX - (xPosition + 4)) / static_cast<float>(width - 8);
        if (sliderValue < 0.0f)
        {
            sliderValue = 0.0f;
        }
        if (sliderValue > 1.0f)
        {
            sliderValue = 1.0f;
        }
        minecraft->gameSettings->setOptionFloatValue(*idFloat, sliderValue);
        displayString = minecraft->gameSettings->getKeyBinding(*idFloat);
        dragging = true;
        return true;
    }
    return false;
}

void GuiSlider::mouseReleased(int, int)
{
    dragging = false;
}

} // namespace RevisionEngine
