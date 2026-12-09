#pragma once

#include <cstddef>
#include <vector>

#include "client/model/PositionTextureVertex.h"

namespace RevisionEngine
{

class Tessellator;

// Four-vertex quad with texture coordinates that can flip its face normal.
class TexturedQuad
{
public:
    std::vector<PositionTextureVertex*> vertexPositions;
    int nVertices;

    TexturedQuad(const std::vector<PositionTextureVertex*>& apositiontexturevertex);
    TexturedQuad(std::vector<PositionTextureVertex*>& apositiontexturevertex, int i, int j, int k, int l, float f, float f1);
    void flipFace();
    void draw(Tessellator& tessellator, float f, bool flipFaceNormalY = false);

    bool getInvertNormal() const
    {
        return invertNormal;
    }

private:
    bool invertNormal;
};

} // namespace RevisionEngine
