#include "client/model/ModelSheep2.h"

#include "world/entity/animal/EntitySheep.h"
#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

ModelSheep2::ModelSheep2() : ModelQuadruped(12, 0.0f), field_44017_o(0.0f)
{
    head = new ModelRenderer(this, 0, 0);
    head->addBox(-3.0f, -4.0f, -6.0f, 6, 6, 8, 0.0f);
    head->setRotationPoint(0.0f, 6.0f, -8.0f);
    body = new ModelRenderer(this, 28, 8);
    body->addBox(-4.0f, -10.0f, -7.0f, 8, 16, 6, 0.0f);
    body->setRotationPoint(0.0f, 5.0f, 2.0f);
}

void ModelSheep2::setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2)
{
    ModelQuadruped::setLivingAnimations(entityliving, f, f1, f2);
    head->rotationPointY = 6.0f + static_cast<EntitySheep*>(entityliving)->func_44003_c(f2) * 9.0f;
    field_44017_o = static_cast<EntitySheep*>(entityliving)->func_44002_d(f2);
}

void ModelSheep2::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    ModelQuadruped::setRotationAngles(f, f1, f2, f3, f4, f5);
    head->rotateAngleX = field_44017_o;
}

} // namespace RevisionEngine
