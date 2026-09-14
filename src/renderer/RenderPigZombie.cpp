#include "renderer/RenderPigZombie.h"

#include "renderer/ModelZombie.h"

namespace RevisionEngine
{

RenderPigZombie::RenderPigZombie() : RenderBiped(new ModelZombie(), 0.5f)
{
}

} // namespace RevisionEngine
