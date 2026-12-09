#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Minecart model built from the base and side boxes.
class ModelMinecart : public ModelBase
{
public:
    ModelMinecart();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* sideModels[7];
};

} // namespace RevisionEngine

