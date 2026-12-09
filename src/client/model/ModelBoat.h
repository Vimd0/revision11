#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

class ModelBoat : public ModelBase
{
public:
    ModelBoat();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* boatSides[5];
};

} // namespace RevisionEngine

