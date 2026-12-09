#include "client/model/TexturedQuad.h"

#include "client/renderer/RenderHelper.h"
#include "client/renderer/Tessellator.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

TexturedQuad::TexturedQuad(const std::vector<PositionTextureVertex*>& apositiontexturevertex)
{
    nVertices = 0;
    invertNormal = false;
    vertexPositions = apositiontexturevertex;
    nVertices = static_cast<int>(apositiontexturevertex.size());
}

TexturedQuad::TexturedQuad(std::vector<PositionTextureVertex*>& apositiontexturevertex, int i, int j, int k, int l, float f, float f1)
{
    nVertices = 0;
    invertNormal = false;
    vertexPositions = apositiontexturevertex;
    nVertices = static_cast<int>(apositiontexturevertex.size());
    const float f2 = 0.0f / f;
    const float f3 = 0.0f / f1;
    vertexPositions[0] = vertexPositions[0]->setTexturePosition(static_cast<float>(k) / f - f2, static_cast<float>(j) / f1 + f3);
    vertexPositions[1] = vertexPositions[1]->setTexturePosition(static_cast<float>(i) / f + f2, static_cast<float>(j) / f1 + f3);
    vertexPositions[2] = vertexPositions[2]->setTexturePosition(static_cast<float>(i) / f + f2, static_cast<float>(l) / f1 - f3);
    vertexPositions[3] = vertexPositions[3]->setTexturePosition(static_cast<float>(k) / f - f2, static_cast<float>(l) / f1 - f3);
}

void TexturedQuad::flipFace()
{
    std::vector<PositionTextureVertex*> apositiontexturevertex(vertexPositions.size());
    for (std::size_t i = 0; i < vertexPositions.size(); i++)
    {
        apositiontexturevertex[i] = vertexPositions[vertexPositions.size() - i - 1];
    }
    vertexPositions = apositiontexturevertex;
}

void TexturedQuad::draw(Tessellator& tessellator, float f, bool flipFaceNormalY)
{
    RevisionEngine::util::Vec3D* vec3d = vertexPositions[1]->vector3D->subtract(*vertexPositions[0]->vector3D);
    RevisionEngine::util::Vec3D* vec3d1 = vertexPositions[1]->vector3D->subtract(*vertexPositions[2]->vector3D);
    RevisionEngine::util::Vec3D* vec3d2 = vec3d1->crossProduct(*vec3d)->normalize();
    tessellator.startDrawingQuads();
    if (invertNormal)
    {
        tessellator.setNormal(static_cast<float>(-vec3d2->xCoord), static_cast<float>(-vec3d2->yCoord), static_cast<float>(-vec3d2->zCoord));
    }
    else
    {
        tessellator.setNormal(static_cast<float>(vec3d2->xCoord), static_cast<float>(vec3d2->yCoord), static_cast<float>(vec3d2->zCoord));
    }
    if (RenderHelper::guiItemShading)
    {
        // Console: chests and other model shapes take the same per-face split as the block cubes.
        float faceY = static_cast<float>(vec3d2->yCoord) * (invertNormal ? -1.0f : 1.0f);
        if (flipFaceNormalY)
        {
            faceY = -faceY;
        }
        const float shade = RenderHelper::guiItemFaceShade(faceY);
        tessellator.setColorOpaque_F(shade, shade, shade);
    }
    for (int i = 0; i < 4; i++)
    {
        PositionTextureVertex* positiontexturevertex = vertexPositions[i];
        tessellator.addVertexWithUV(static_cast<float>(positiontexturevertex->vector3D->xCoord) * f, static_cast<float>(positiontexturevertex->vector3D->yCoord) * f, static_cast<float>(positiontexturevertex->vector3D->zCoord) * f, positiontexturevertex->texturePositionX, positiontexturevertex->texturePositionY);
    }

    tessellator.draw();
}

} // namespace RevisionEngine
