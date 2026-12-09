#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "client/model/PositionTextureVertex.h"

namespace RevisionEngine
{

class ModelRenderer;
class Tessellator;
class TexturedQuad;

// Textured box of a model part, built from texture offsets and a box size.
class ModelBox
{
public:
    const float field_40678_a;
    const float field_40676_b;
    const float field_40677_c;
    const float field_40674_d;
    const float field_40675_e;
    const float field_40672_f;
    std::string field_40673_g;

    ModelBox(ModelRenderer* modelrenderer, int i, int j, float f, float f1, float f2, int k, int l, int i1, float f3);
    void func_40670_a(Tessellator& tessellator, float f, bool flipFaceNormalY = false);
    ModelBox* func_40671_a(const std::string& s);
    void flipFaceVertically(std::size_t face);

    // Harness accessors for Java's private arrays.
    PositionTextureVertex* getVertex(std::size_t i) const
    {
        return field_40679_h[i];
    }

    TexturedQuad* getQuad(std::size_t i) const
    {
        return field_40680_i[i];
    }

private:
    std::vector<PositionTextureVertex*> field_40679_h;
    std::vector<TexturedQuad*> field_40680_i;
};

} // namespace RevisionEngine
