#pragma once
#include "client/gui/GuiContainer.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{
namespace util
{
class Random;
}
}

namespace RevisionEngine
{

class ContainerEnchantment;
class InventoryPlayer;
class ModelBook;
class World;

// Enchanting table screen.
class GuiEnchantment : public GuiContainer
{
public:
    GuiEnchantment(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k);

    void onGuiClosed() override;
    void updateScreen() override;

protected:
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
    void drawGuiContainerBackgroundLayer(float f, int i, int j) override;
    void mouseClicked(int i, int j, int k) override;

private:
    void updateBook();

    static ModelBook* field_40220_w;
    RevisionEngine::util::Random* field_40230_x;
    ContainerEnchantment* containerEnchantment;
    int field_40227_h;
    float field_40229_i;
    float field_40225_j;
    float field_40226_k;
    float field_40223_l;
    float field_40224_m;
    float field_40221_n;
    ItemStack* field_40222_o;
};

} // namespace RevisionEngine
