#include "renderer/RenderBlaze.h"

#include "renderer/ModelBlaze.h"

namespace RevisionEngine
{

RenderBlaze::RenderBlaze() : RenderLiving(new ModelBlaze(), 0.5f)
{
}

} // namespace RevisionEngine
