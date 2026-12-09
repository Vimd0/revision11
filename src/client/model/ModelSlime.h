#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Slime model. The texture V offset in the constructor selects the translucent shell
// with 0, or the inner body with eyes and mouth with 16.
class ModelSlime : public ModelBase
{
public:
    explicit ModelSlime(int i);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* slimeBodies;
    ModelRenderer* slimeRightEye; // null for the outer-shell (i == 0) model
    ModelRenderer* slimeLeftEye;
    ModelRenderer* slimeMouth;
};

} // namespace RevisionEngine

