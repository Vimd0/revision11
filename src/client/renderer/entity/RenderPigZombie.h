#pragma once

#include "client/renderer/entity/RenderBiped.h"

namespace RevisionEngine
{

class ModelZombie;
class ModelBiped;

// Draws a zombie pigman with its golden sword.
class RenderPigZombie : public RenderBiped
{
public:
    RenderPigZombie();

protected:
    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;

private:
    ModelBiped* playerModel;
    ModelZombie* zombieModel;
};

} // namespace RevisionEngine
