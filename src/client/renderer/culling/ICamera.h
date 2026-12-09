#pragma once

#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

// Interface for objects that test whether a box is inside the view.
class ICamera
{
public:
    virtual ~ICamera() = default;
    virtual bool isBoundingBoxInFrustum(const RevisionEngine::util::AxisAlignedBB& axisalignedbb) = 0;
    virtual void setPosition(double d, double d1, double d2) = 0;
};

} // namespace RevisionEngine
