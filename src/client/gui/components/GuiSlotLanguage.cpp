#include "client/gui/components/GuiSlotLanguage.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiLanguage.h"
#include "client/gui/components/GuiSmallButton.h"
#include "locale/StringTranslate.h"
#include "client/renderer/Tessellator.h"

#include "client/Minecraft.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

GuiSlotLanguage::GuiSlotLanguage(GuiLanguage* owner) : GuiSlot(owner->mc, owner->width, owner->height, 32, (owner->height - 65) + 4, 18), owner(owner)
{
    const auto& langMap = StringTranslate::getInstance()->func_44022_b();
    languageNames = langMap;
    for (const auto& pair : langMap)
    {
        languageKeys.push_back(pair.first);
    }
}

int GuiSlotLanguage::getSize()
{
    return static_cast<int>(languageKeys.size());
}

void GuiSlotLanguage::elementClicked(int index, bool)
{
    StringTranslate::getInstance()->func_44023_a(languageKeys[index]);
    owner->mc->fontRenderer->func_44032_a(StringTranslate::getInstance()->func_46110_d());
    owner->getGameSettings()->language = languageKeys[index];
    owner->mc->fontRenderer->func_46123_b(StringTranslate::func_46109_d(owner->getGameSettings()->language));
    owner->getDoneButton()->displayString = StringTranslate::getInstance()->translateKey("gui.done");
    owner->getGameSettings()->saveOptions();
}

bool GuiSlotLanguage::isSelected(int index)
{
    return languageKeys[index] == StringTranslate::getInstance()->func_44024_c();
}

int GuiSlotLanguage::getContentHeight()
{
    return getSize() * 18;
}

void GuiSlotLanguage::drawBackground()
{
    owner->drawDefaultBackground();
}

void GuiSlotLanguage::drawSlot(int index, int, int y, int, Tessellator*)
{
    // Java GuiSlotLanguage.drawFont: draw the language display name centered,
    // with unicode flag set for the current locale preview, then restore.
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    owner->fontRenderer->func_44032_a(stringtranslate->func_46110_d());
    owner->fontRenderer->func_46123_b(true);
    std::string displayName = languageNames[languageKeys[index]];
    int strWidth = owner->fontRenderer->getStringWidth(displayName);
    owner->fontRenderer->drawStringWithShadow(displayName, owner->width / 2 - strWidth / 2, y + 1, 0xffffff);
    owner->fontRenderer->func_46123_b(StringTranslate::func_46109_d(owner->getGameSettings()->language));
    owner->fontRenderer->func_44032_a(stringtranslate->func_46110_d());
}

} // namespace RevisionEngine
