#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityCreeper;
class ModelBase;

// Draws a creeper with its swell scale and the charged flash overlay.
class RenderCreeper : public RenderLiving
{
public:
    RenderCreeper();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
    int getColorMultiplier(EntityLiving* entityliving, float f, float f1) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    int inheritRenderPass(EntityLiving* entityliving, int i, float f) override;

private:
    ModelBase* field_27008_a;
    void updateCreeperScale(EntityCreeper* entitycreeper, float f);
    int updateCreeperColorMultiplier(EntityCreeper* entitycreeper, float f, float f1);
    int func_27006_a(EntityCreeper* entitycreeper, int i, float f);
    int func_27007_b(EntityCreeper* entitycreeper, int i, float f);
    float setCreeperFlashTime(EntityCreeper* entitycreeper, float f);
    bool getPowered(EntityCreeper* entitycreeper);
};

} // namespace RevisionEngine
