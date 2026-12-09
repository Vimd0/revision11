#pragma once

#include <cmath>

#include "client/GameSettings.h"

namespace RevisionEngine
{

// Computes the scaled GUI resolution from the window size and GUI scale.
class ScaledResolution
{
public:
    int scaledWidth;
    int scaledHeight;
    double scaledWidthD;
    double scaledHeightD;
    int scaleFactor;

    ScaledResolution(RevisionEngine::util::GameSettings& gamesettings, int i, int j)
    {
        scaledWidth = i;
        scaledHeight = j;
        scaleFactor = 1;
        int k = gamesettings.guiScale;
        if (k == 0)
        {
            k = 1000;
        }
        for (; scaleFactor < k && scaledWidth / (scaleFactor + 1) >= 320 && scaledHeight / (scaleFactor + 1) >= 240; scaleFactor++)
        {
        }
        scaledWidthD = static_cast<double>(scaledWidth) / static_cast<double>(scaleFactor);
        scaledHeightD = static_cast<double>(scaledHeight) / static_cast<double>(scaleFactor);
        scaledWidth = static_cast<int>(std::ceil(scaledWidthD));
        scaledHeight = static_cast<int>(std::ceil(scaledHeightD));
    }

    int getScaledWidth()
    {
        return scaledWidth;
    }

    int getScaledHeight()
    {
        return scaledHeight;
    }
};

} // namespace RevisionEngine
