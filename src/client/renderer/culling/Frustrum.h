#pragma once

#include "client/renderer/culling/ICamera.h"

namespace RevisionEngine
{

class ClippingHelper;

// Camera frustum that culls world renderers outside the view.
class Frustrum : public ICamera
{
public:
    Frustrum();

    void setPosition(double d, double d1, double d2) override;
    bool isBoundingBoxInFrustum(const RevisionEngine::util::AxisAlignedBB& axisalignedbb) override;
    bool isBoxInFrustum(double d, double d1, double d2, double d3, double d4, double d5);

private:
    ClippingHelper* clippingHelper;
    double xPosition;
    double yPosition;
    double zPosition;
};

} // namespace RevisionEngine
