#include "renderer/RenderSkeleton.h"

#include "renderer/ModelSkeleton.h"

namespace RevisionEngine
{

RenderSkeleton::RenderSkeleton() : RenderBiped(new ModelSkeleton(), 0.5f)
{
}

} // namespace RevisionEngine
