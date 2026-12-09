#pragma once

#include "client/model/ModelQuadruped.h"

namespace RevisionEngine
{

// snout overlay box added to the head at texture offset (16, 16).
class ModelPig : public ModelQuadruped
{
public:
    ModelPig();
    explicit ModelPig(float f);
};

} // namespace RevisionEngine

