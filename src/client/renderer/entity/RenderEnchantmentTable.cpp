#include "client/renderer/entity/RenderEnchantmentTable.h"

#include "platform/GL.h"
#include "client/model/ModelBook.h"
#include "world/level/block/entity/TileEntityEnchantmentTable.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderEnchantmentTable::RenderEnchantmentTable()
{
    field_40450_a = new ModelBook();
}

void RenderEnchantmentTable::func_40449_a(TileEntityEnchantmentTable* tileentityenchantmenttable, double d, double d1, double d2, float f)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d) + 0.5f, static_cast<float>(d1) + 0.75f, static_cast<float>(d2) + 0.5f);
    float f1 = static_cast<float>(tileentityenchantmenttable->field_40068_a) + f;
    glTranslatef(0.0f, 0.1f + RevisionEngine::util::MathHelper::sin(f1 * 0.1f) * 0.01f, 0.0f);
    float f2;
    for (f2 = tileentityenchantmenttable->field_40069_h - tileentityenchantmenttable->field_40067_p; f2 >= 3.141593f; f2 -= 6.283185f)
    {
    }
    while (f2 < -3.141593f)
    {
        f2 += 6.283185f;
    }
    float f3 = tileentityenchantmenttable->field_40067_p + f2 * f;
    glRotatef((-f3 * 180.0f) / 3.141593f, 0.0f, 1.0f, 0.0f);
    glRotatef(80.0f, 0.0f, 0.0f, 1.0f);
    bindTextureByName("/item/book.png");
    float f4 = tileentityenchantmenttable->field_40065_c + (tileentityenchantmenttable->field_40063_b - tileentityenchantmenttable->field_40065_c) * f + 0.25f;
    float f5 = tileentityenchantmenttable->field_40065_c + (tileentityenchantmenttable->field_40063_b - tileentityenchantmenttable->field_40065_c) * f + 0.75f;
    f4 = (f4 - static_cast<float>(RevisionEngine::util::MathHelper::func_40346_b(f4))) * 1.6f - 0.3f;
    f5 = (f5 - static_cast<float>(RevisionEngine::util::MathHelper::func_40346_b(f5))) * 1.6f - 0.3f;
    if (f4 < 0.0f)
    {
        f4 = 0.0f;
    }
    if (f5 < 0.0f)
    {
        f5 = 0.0f;
    }
    if (f4 > 1.0f)
    {
        f4 = 1.0f;
    }
    if (f5 > 1.0f)
    {
        f5 = 1.0f;
    }
    float f6 = tileentityenchantmenttable->field_40060_g + (tileentityenchantmenttable->field_40059_f - tileentityenchantmenttable->field_40060_g) * f;
    field_40450_a->render(nullptr, f1, f4, f5, f6, 0.0f, 0.0625f);
    glPopMatrix();
}

void RenderEnchantmentTable::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    func_40449_a(static_cast<TileEntityEnchantmentTable*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine

