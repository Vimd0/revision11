#include "client/renderer/entity/RenderEnderCrystal.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityEnderCrystal.h"
#include "client/model/ModelEnderCrystal.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

RenderEnderCrystal::RenderEnderCrystal() : Render(), crystalModel(new ModelEnderCrystal(0.0f))
{
    shadowSize = 0.5f;
}

void RenderEnderCrystal::doRender(Entity* entity, double d, double d1, double d2, float, float f1)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    loadTexture("/mob/enderdragon/crystal.png");
    float f2 = static_cast<float>(static_cast<EntityEnderCrystal*>(entity)->field_41032_a) + f1;
    float f3 = MathHelper::sin(f2 * 0.2f) / 2.0f + 0.5f;
    f3 = f3 * f3 + f3;
    crystalModel->render(entity, 0.0f, f2 * 3.0f, f3 * 0.2f, 0.0f, 0.0f, 0.0625f);
    glPopMatrix();
}

} // namespace RevisionEngine
