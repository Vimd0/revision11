#include "client/renderer/entity/RenderCaveSpider.h"

namespace RevisionEngine
{

// RenderCaveSpider is not a distinct renderer in the reference: RenderManager
// registers EntityCaveSpider -> RenderSpider, so the shadow size stays at the
// RenderSpider value (1.0F) rather than a separate 0.7F.
RenderCaveSpider::RenderCaveSpider() : RenderSpider()
{
}

} // namespace RevisionEngine
