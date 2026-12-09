#pragma once

#include "client/renderer/Render.h"

#include <string>

namespace RevisionEngine
{

class EntityLiving;
class ModelBase;

// Base renderer for living entities: model, render passes, labels and equipped items.
class RenderLiving : public Render
{
public:
    RenderLiving(ModelBase* modelbase, float f);
    ~RenderLiving() override = default;

    void setRenderPassModel(ModelBase* modelbase);
    virtual void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1);
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    virtual void renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5);
    virtual void renderLivingAt(EntityLiving* entityliving, double d, double d1, double d2);
    virtual void rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2);
    virtual float renderSwingProgress(EntityLiving* entityliving, float f);
    virtual float handleRotationFloat(EntityLiving* entityliving, float f);
    virtual void renderEquippedItems(EntityLiving* entityliving, float f);
    virtual int inheritRenderPass(EntityLiving* entityliving, int i, float f);
    virtual int shouldRenderPass(EntityLiving* entityliving, int i, float f);
    virtual float getDeathMaxRotation(EntityLiving* entityliving);
    virtual int getColorMultiplier(EntityLiving* entityliving, float f, float f1);
    virtual void preRenderCallback(EntityLiving* entityliving, float f);
    virtual void passSpecialRender(EntityLiving* entityliving, double d, double d1, double d2);
    void renderLivingLabel(EntityLiving* entityliving, const std::string& s, double d, double d1, double d2, int i);
    void syncRenderPassState();

    ModelBase* mainModel;
    ModelBase* renderPassModel;
};

} // namespace RevisionEngine

