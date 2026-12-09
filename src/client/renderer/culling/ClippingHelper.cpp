#include "client/renderer/culling/ClippingHelper.h"

namespace RevisionEngine
{

ClippingHelper::ClippingHelper() : frustum{}, projectionMatrix{}, modelviewMatrix{}, clippingMatrix{}
{
}

bool ClippingHelper::isBoxInFrustum(double d, double d1, double d2, double d3, double d4, double d5)
{
    for (int i = 0; i < 6; i++)
    {
        if (static_cast<double>(frustum[i][0]) * d + static_cast<double>(frustum[i][1]) * d1 + static_cast<double>(frustum[i][2]) * d2 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d3 + static_cast<double>(frustum[i][1]) * d1 + static_cast<double>(frustum[i][2]) * d2 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d + static_cast<double>(frustum[i][1]) * d4 + static_cast<double>(frustum[i][2]) * d2 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d3 + static_cast<double>(frustum[i][1]) * d4 + static_cast<double>(frustum[i][2]) * d2 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d + static_cast<double>(frustum[i][1]) * d1 + static_cast<double>(frustum[i][2]) * d5 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d3 + static_cast<double>(frustum[i][1]) * d1 + static_cast<double>(frustum[i][2]) * d5 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d + static_cast<double>(frustum[i][1]) * d4 + static_cast<double>(frustum[i][2]) * d5 + static_cast<double>(frustum[i][3]) <= 0.0 &&
            static_cast<double>(frustum[i][0]) * d3 + static_cast<double>(frustum[i][1]) * d4 + static_cast<double>(frustum[i][2]) * d5 + static_cast<double>(frustum[i][3]) <= 0.0)
        {
            return false;
        }
    }

    return true;
}

} // namespace RevisionEngine
