#pragma once

#include "client/gui/components/GuiSlot.h"

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class GuiLanguage;

// Language list that selects the active locale.
class GuiSlotLanguage : public GuiSlot
{
public:
    explicit GuiSlotLanguage(GuiLanguage* owner);
    ~GuiSlotLanguage() = default;

protected:
    int getSize() override;
    void elementClicked(int index, bool doubleClick) override;
    bool isSelected(int index) override;
    int getContentHeight() override;
    void drawBackground() override;
    void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) override;

private:
    GuiLanguage* owner;
    std::vector<std::string> languageKeys;
    // Maps locale key -> display name (e.g., "en_US" -> "English (US)").
    std::map<std::string, std::string> languageNames;
};

} // namespace RevisionEngine

