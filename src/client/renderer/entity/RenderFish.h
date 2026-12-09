#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityFishHook;

// Draws the fish hook and the fishing line to the angler's hand.
class RenderFish : public Render
{
public:
    RenderFish();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderFishHook(EntityFishHook* entityfishhook, double d, double d1, double d2, float f, float f1);
};

} // namespace RevisionEngine