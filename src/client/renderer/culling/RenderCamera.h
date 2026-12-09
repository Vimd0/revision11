#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityCamera;

class RenderCamera : public Render
{
public:
    RenderCamera();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

    static float getFlashTime(const EntityCamera& camera, float partialTicks);
};

} // namespace RevisionEngine
