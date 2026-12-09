#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Blaze model with a head cube and twelve rods in three orbiting rings.
class ModelBlaze : public ModelBase
{
public:
    ModelBlaze();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    ModelRenderer* field_40323_a[12];
    ModelRenderer* field_40322_b;
};

} // namespace RevisionEngine

