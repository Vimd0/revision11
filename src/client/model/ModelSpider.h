#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class Entity;
class ModelRenderer;

// eight individually-posed legs whose walk cycle is driven from setRotationAngles.
class ModelSpider : public ModelBase
{
public:
    ModelRenderer* spiderHead;
    ModelRenderer* spiderNeck;
    ModelRenderer* spiderBody;
    ModelRenderer* spiderLeg1;
    ModelRenderer* spiderLeg2;
    ModelRenderer* spiderLeg3;
    ModelRenderer* spiderLeg4;
    ModelRenderer* spiderLeg5;
    ModelRenderer* spiderLeg6;
    ModelRenderer* spiderLeg7;
    ModelRenderer* spiderLeg8;

    ModelSpider();

    void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5) override;
    void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

