#include "client/renderer/entity/RenderSkeleton.h"

#include "client/model/ModelSkeleton.h"

namespace RevisionEngine
{

RenderSkeleton::RenderSkeleton() : RenderBiped(new ModelSkeleton(), 0.5f)
{
}

} // namespace RevisionEngine
