#include "client/gui/components/GuiTexturePackSlot.h"
#include "client/gui/screens/GuiTexturePacks.h"
#include "client/renderer/Tessellator.h"
#include "client/skins/TexturePackBase.h"
#include "client/skins/TexturePackList.h"
#include "client/renderer/RenderEngine.h"
#include "client/gui/FontRenderer.h"
#include "client/Minecraft.h"
#include "platform/GL.h"

namespace RevisionEngine
{

GuiTexturePackSlot::GuiTexturePackSlot(GuiTexturePacks* guitexturepacks) : GuiSlot(guitexturepacks->mc, guitexturepacks->width, guitexturepacks->height, 32, (guitexturepacks->height - 55) + 4, 36), parentTexturePackGui(guitexturepacks)
{
}

int GuiTexturePackSlot::getSize()
{
    auto list = mc->texturePackList->availableTexturePacks();
    return static_cast<int>(list.size());
}

void GuiTexturePackSlot::elementClicked(int index, bool)
{
    auto list = mc->texturePackList->availableTexturePacks();
    try
    {
        mc->texturePackList->setTexturePack(list[index]);
        mc->renderEngine->refreshTextures();
    }
    catch (...)
    {
        mc->texturePackList->setTexturePack(list[0]);
        mc->renderEngine->refreshTextures();
    }
    // The atlas was rebuilt for this pack here; Done must not rebuild it again
    // from inside its click handler (that second reset blacked the screen out).
    parentTexturePackGui->noteTexturePackApplied();
}

bool GuiTexturePackSlot::isSelected(int index)
{
    auto list = mc->texturePackList->availableTexturePacks();
    return mc->texturePackList->selectedTexturePack == list[index];
}

int GuiTexturePackSlot::getContentHeight()
{
    return getSize() * 36;
}

void GuiTexturePackSlot::drawBackground()
{
    parentTexturePackGui->drawDefaultBackground();
}

void GuiTexturePackSlot::drawSlot(int index, int j, int k, int slotWidth, Tessellator* tessellator)
{
    TexturePackBase* texturepackbase = mc->texturePackList->availableTexturePacks()[index];
    texturepackbase->bindThumbnailTexture(mc);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    tessellator->startDrawingQuads();
    tessellator->setColorOpaque_I(0xffffff);
    tessellator->addVertexWithUV(j, k + slotWidth, 0.0, 0.0, 1.0);
    tessellator->addVertexWithUV(j + 32, k + slotWidth, 0.0, 1.0, 1.0);
    tessellator->addVertexWithUV(j + 32, k, 0.0, 1.0, 0.0);
    tessellator->addVertexWithUV(j, k, 0.0, 0.0, 0.0);
    tessellator->draw();
    mc->fontRenderer->drawStringWithShadow(texturepackbase->texturePackFileName, j + 32 + 2, k + 1, 0xffffff);
    mc->fontRenderer->drawStringWithShadow(texturepackbase->firstDescriptionLine, j + 32 + 2, k + 12, 0x808080);
    mc->fontRenderer->drawStringWithShadow(texturepackbase->secondDescriptionLine, j + 32 + 2, k + 12 + 10, 0x808080);
}

} // namespace RevisionEngine
