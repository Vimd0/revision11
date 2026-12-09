#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// Open book model with covers, pages and a flipping page that wobble over time.
class ModelBook : public ModelBase
{
public:
    ModelRenderer* coverRight;
    ModelRenderer* coverLeft;
    ModelRenderer* pagesRight;
    ModelRenderer* pagesLeft;
    ModelRenderer* flippingPageRight;
    ModelRenderer* flippingPageLeft;
    ModelRenderer* bookSpine;

    ModelBook();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

