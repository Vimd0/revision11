#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Ender crystal model with the rotating outer frame and the inner cube.
class ModelEnderCrystal : public ModelBase
{
public:
    explicit ModelEnderCrystal(float f);

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    ModelRenderer* field_41057_g;
    ModelRenderer* field_41058_h;
    ModelRenderer* field_41059_i;
};

} // namespace RevisionEngine
