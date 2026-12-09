#include "client/model/ModelBox.h"

#include "client/model/ModelRenderer.h"
#include "client/renderer/Tessellator.h"
#include "client/model/TexturedQuad.h"

#include <algorithm>

namespace RevisionEngine
{

ModelBox::ModelBox(ModelRenderer* modelrenderer, int i, int j, float f, float f1, float f2, int k, int l, int i1, float f3) : field_40678_a(f), field_40676_b(f1), field_40677_c(f2), field_40674_d(f + static_cast<float>(k)) , field_40675_e(f1 + static_cast<float>(l)) , field_40672_f(f2 + static_cast<float>(i1)) , field_40679_h(8), field_40680_i(6)
{
    float f4 = f + static_cast<float>(k);
    float f5 = f1 + static_cast<float>(l);
    float f6 = f2 + static_cast<float>(i1);
    f -= f3;
    f1 -= f3;
    f2 -= f3;
    f4 += f3;
    f5 += f3;
    f6 += f3;
    if (modelrenderer->mirror)
    {
        const float f7 = f4;
        f4 = f;
        f = f7;
    }
    PositionTextureVertex* positiontexturevertex = new PositionTextureVertex(f, f1, f2, 0.0f, 0.0f);
    PositionTextureVertex* positiontexturevertex1 = new PositionTextureVertex(f4, f1, f2, 0.0f, 8.0f);
    PositionTextureVertex* positiontexturevertex2 = new PositionTextureVertex(f4, f5, f2, 8.0f, 8.0f);
    PositionTextureVertex* positiontexturevertex3 = new PositionTextureVertex(f, f5, f2, 8.0f, 0.0f);
    PositionTextureVertex* positiontexturevertex4 = new PositionTextureVertex(f, f1, f6, 0.0f, 0.0f);
    PositionTextureVertex* positiontexturevertex5 = new PositionTextureVertex(f4, f1, f6, 0.0f, 8.0f);
    PositionTextureVertex* positiontexturevertex6 = new PositionTextureVertex(f4, f5, f6, 8.0f, 8.0f);
    PositionTextureVertex* positiontexturevertex7 = new PositionTextureVertex(f, f5, f6, 8.0f, 0.0f);
    field_40679_h[0] = positiontexturevertex;
    field_40679_h[1] = positiontexturevertex1;
    field_40679_h[2] = positiontexturevertex2;
    field_40679_h[3] = positiontexturevertex3;
    field_40679_h[4] = positiontexturevertex4;
    field_40679_h[5] = positiontexturevertex5;
    field_40679_h[6] = positiontexturevertex6;
    field_40679_h[7] = positiontexturevertex7;
    std::vector<PositionTextureVertex*> quad0{positiontexturevertex5, positiontexturevertex1, positiontexturevertex2, positiontexturevertex6};
    field_40680_i[0] = new TexturedQuad(quad0, i + i1 + k, j + i1, i + i1 + k + i1, j + i1 + l, modelrenderer->textureWidth, modelrenderer->textureHeight);
    std::vector<PositionTextureVertex*> quad1{positiontexturevertex, positiontexturevertex4, positiontexturevertex7, positiontexturevertex3};
    field_40680_i[1] = new TexturedQuad(quad1, i + 0, j + i1, i + i1, j + i1 + l, modelrenderer->textureWidth, modelrenderer->textureHeight);
    std::vector<PositionTextureVertex*> quad2{positiontexturevertex5, positiontexturevertex4, positiontexturevertex, positiontexturevertex1};
    field_40680_i[2] = new TexturedQuad(quad2, i + i1, j + 0, i + i1 + k, j + i1, modelrenderer->textureWidth, modelrenderer->textureHeight);
    std::vector<PositionTextureVertex*> quad3{positiontexturevertex2, positiontexturevertex3, positiontexturevertex7, positiontexturevertex6};
    field_40680_i[3] = new TexturedQuad(quad3, i + i1 + k, j + i1, i + i1 + k + k, j + 0, modelrenderer->textureWidth, modelrenderer->textureHeight);
    std::vector<PositionTextureVertex*> quad4{positiontexturevertex1, positiontexturevertex, positiontexturevertex3, positiontexturevertex2};
    field_40680_i[4] = new TexturedQuad(quad4, i + i1, j + i1, i + i1 + k, j + i1 + l, modelrenderer->textureWidth, modelrenderer->textureHeight);
    std::vector<PositionTextureVertex*> quad5{positiontexturevertex4, positiontexturevertex5, positiontexturevertex6, positiontexturevertex7};
    field_40680_i[5] = new TexturedQuad(quad5, i + i1 + k + i1, j + i1, i + i1 + k + i1 + k, j + i1 + l, modelrenderer->textureWidth, modelrenderer->textureHeight);
    if (modelrenderer->mirror)
    {
        for (std::size_t j1 = 0; j1 < field_40680_i.size(); j1++)
        {
            field_40680_i[j1]->flipFace();
        }
    }
}

void ModelBox::func_40670_a(Tessellator& tessellator, float f, bool flipFaceNormalY)
{
    for (std::size_t i = 0; i < field_40680_i.size(); i++)
    {
        field_40680_i[i]->draw(tessellator, f, flipFaceNormalY);
    }
}

ModelBox* ModelBox::func_40671_a(const std::string& s)
{
    field_40673_g = s;
    return this;
}

void ModelBox::flipFaceVertically(std::size_t face)
{
    if (face >= field_40680_i.size())
    {
        return;
    }
    TexturedQuad* quad = field_40680_i[face];
    if (quad == nullptr || quad->vertexPositions.empty())
    {
        return;
    }
    float minV = quad->vertexPositions[0]->texturePositionY;
    float maxV = minV;
    for (PositionTextureVertex* vertex : quad->vertexPositions)
    {
        minV = std::min(minV, vertex->texturePositionY);
        maxV = std::max(maxV, vertex->texturePositionY);
    }
    for (PositionTextureVertex* vertex : quad->vertexPositions)
    {
        vertex->texturePositionY = minV + maxV - vertex->texturePositionY;
    }
}

} // namespace RevisionEngine
