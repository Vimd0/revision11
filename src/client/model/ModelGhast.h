#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// nine tentacles hanging from a 3x3 grid on its underside, each with a
// random length drawn from a fixed-seed Random (1660L).
class ModelGhast : public ModelBase
{
public:
    ModelGhast();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

    ModelRenderer* body;
    ModelRenderer* tentacles[9];
};

} // namespace RevisionEngine

