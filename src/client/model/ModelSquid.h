#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// eight long tentacles fanned out in a circle around it, each pre-rolled
// to point outwards from the body centre.
class ModelSquid : public ModelBase
{
public:
    ModelSquid();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* squidBody;
    ModelRenderer* squidTentacles[8];
};

} // namespace RevisionEngine

