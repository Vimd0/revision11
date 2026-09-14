#include "renderer/RenderZombie.h"

#include "renderer/ModelZombie.h"

namespace RevisionEngine
{

RenderZombie::RenderZombie() : RenderBiped(new ModelZombie(), 0.5f)
{
}

} // namespace RevisionEngine
