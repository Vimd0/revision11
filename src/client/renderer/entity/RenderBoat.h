#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityBoat;
class ModelBoat;

// ModelBoat, applying the interpolated yaw plus the damage/time-since-hit
// rocking rotation around the X axis.
class RenderBoat : public Render
{
public:
    RenderBoat();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void renderBoat(EntityBoat* entityboat, double d, double d1, double d2, float f, float f1);

    ModelBoat* modelBoat;
};

} // namespace RevisionEngine

