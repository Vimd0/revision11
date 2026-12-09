#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated flowing water texture.
class TextureWaterFlowFX : public TextureFX
{
public:
    TextureWaterFlowFX();

    void onTick() override;

protected:
    float field_1138_g[256];
    float field_1137_h[256];
    float field_1136_i[256];
    float field_1135_j[256];

private:
    int tickCounter;
};

} // namespace RevisionEngine
