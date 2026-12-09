#include "client/renderer/entity/RenderZombie.h"

#include "client/model/ModelZombie.h"

namespace RevisionEngine
{

RenderZombie::RenderZombie() : RenderBiped(new ModelZombie(), 0.5f)
{
}

} // namespace RevisionEngine
