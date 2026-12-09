#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// procedurally-placed body segments plus three wing/antennae plates that
// follow the segment sway computed in setRotationAngles.
class ModelSilverfish : public ModelBase
{
public:
    ModelSilverfish();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    ModelRenderer* silverfishBodyParts[7];
    ModelRenderer* silverfishWings[3];
    float field_35399_c[7];
    static const int silverfishBoxLength[7][3];
    static const int silverfishTexturePositions[7][2];
};

} // namespace RevisionEngine

