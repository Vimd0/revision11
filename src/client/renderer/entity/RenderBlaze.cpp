#include "client/renderer/entity/RenderBlaze.h"

#include "client/model/ModelBlaze.h"

namespace RevisionEngine
{

RenderBlaze::RenderBlaze() : RenderLiving(new ModelBlaze(), 0.5f)
{
}

} // namespace RevisionEngine
