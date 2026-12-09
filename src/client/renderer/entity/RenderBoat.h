#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityBoat;
class ModelBoat;

// Draws a boat with its yaw and the rocking rotation from damage.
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

