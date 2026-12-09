#pragma once

#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

// Vertex with a 3D position and a texture coordinate.
class PositionTextureVertex
{
public:
    RevisionEngine::util::Vec3D* vector3D;
    float texturePositionX;
    float texturePositionY;

    PositionTextureVertex(float f, float f1, float f2, float f3, float f4);
    PositionTextureVertex* setTexturePosition(float f, float f1);
    PositionTextureVertex(PositionTextureVertex* positiontexturevertex, float f, float f1);
    PositionTextureVertex(RevisionEngine::util::Vec3D* vec3d, float f, float f1);
};

} // namespace RevisionEngine
