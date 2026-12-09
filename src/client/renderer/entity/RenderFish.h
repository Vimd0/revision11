#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityFishHook;

// billboard quad from /particles.png (tile 1,2), and the fishing line as a
// black GL line strip from the angler's casting hand down to the bobber.
class RenderFish : public Render
{
public:
    RenderFish();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderFishHook(EntityFishHook* entityfishhook, double d, double d1, double d2, float f, float f1);
};

} // namespace RevisionEngine