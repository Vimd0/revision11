#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// two-page, hinge, rim and cover boxes of the floating open book, with the
// page-flip / wobble driven by setRotationAngles.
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

