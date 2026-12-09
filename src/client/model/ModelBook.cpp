#include "client/model/ModelBook.h"

#include "world/entity/Entity.h"
#include "client/model/ModelRenderer.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ModelBook::ModelBook()
{
    coverRight = new ModelRenderer(this, 0, 0);
    coverRight->addBox(-6.0f, -5.0f, 0.0f, 6, 10, 0);
    coverRight->setRotationPoint(0.0f, 0.0f, -1.0f);
    coverLeft = new ModelRenderer(this, 16, 0);
    coverLeft->addBox(0.0f, -5.0f, 0.0f, 6, 10, 0);
    coverLeft->setRotationPoint(0.0f, 0.0f, 1.0f);
    bookSpine = new ModelRenderer(this, 12, 0);
    bookSpine->addBox(-1.0f, -5.0f, 0.0f, 2, 10, 0);
    bookSpine->rotateAngleY = 1.570796f;
    pagesRight = new ModelRenderer(this, 0, 10);
    pagesRight->addBox(0.0f, -4.0f, -0.99f, 5, 8, 1);
    pagesLeft = new ModelRenderer(this, 12, 10);
    pagesLeft->addBox(0.0f, -4.0f, -0.01f, 5, 8, 1);
    flippingPageRight = new ModelRenderer(this, 24, 10);
    flippingPageRight->addBox(0.0f, -4.0f, 0.0f, 5, 8, 0);
    flippingPageLeft = new ModelRenderer(this, 24, 10);
    flippingPageLeft->addBox(0.0f, -4.0f, 0.0f, 5, 8, 0);
}

void ModelBook::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    setRotationAngles(f, f1, f2, f3, f4, f5);
    coverRight->render(f5);
    coverLeft->render(f5);
    bookSpine->render(f5);
    pagesRight->render(f5);
    pagesLeft->render(f5);
    flippingPageRight->render(f5);
    flippingPageLeft->render(f5);
}

void ModelBook::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f4;
    (void)f5;
    float f6 = (RevisionEngine::util::MathHelper::sin(f * 0.02f) * 0.1f + 1.25f) * f3;
    coverRight->rotateAngleY = 3.141593f + f6;
    coverLeft->rotateAngleY = -f6;
    pagesRight->rotateAngleY = f6;
    pagesLeft->rotateAngleY = -f6;
    flippingPageRight->rotateAngleY = f6 - f6 * 2.0f * f1;
    flippingPageLeft->rotateAngleY = f6 - f6 * 2.0f * f2;
    pagesRight->rotationPointX = RevisionEngine::util::MathHelper::sin(f6);
    pagesLeft->rotationPointX = RevisionEngine::util::MathHelper::sin(f6);
    flippingPageRight->rotationPointX = RevisionEngine::util::MathHelper::sin(f6);
    flippingPageLeft->rotationPointX = RevisionEngine::util::MathHelper::sin(f6);
}

} // namespace RevisionEngine