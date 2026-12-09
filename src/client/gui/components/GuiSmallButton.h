#pragma once

#include "client/gui/components/GuiButton.h"

#include <string>

namespace RevisionEngine::util
{
    enum class EnumOptions;
}

namespace RevisionEngine
{

class FontRenderer;

// Compact button that can carry an options enum.
class GuiSmallButton : public GuiButton
{
public:
    GuiSmallButton(int id, int x, int y, const std::string& text);
    GuiSmallButton(int id, int x, int y, int width, int height, const std::string& text);
    GuiSmallButton(int id, int x, int y, util::EnumOptions* options, const std::string& text);
    virtual ~GuiSmallButton() = default;

    util::EnumOptions* returnEnumOptions() const { return enumOptions; }

private:
    util::EnumOptions* enumOptions;
};

} // namespace RevisionEngine

