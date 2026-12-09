#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated flowing lava texture.
class TextureLavaFlowFX : public TextureFX
{
public:
    TextureLavaFlowFX();

    void onTick() override;

protected:
    float field_1143_g[256];
    float field_1142_h[256];
    float field_1141_i[256];
    float field_1140_j[256];
    int field_1139_k;
};

} // namespace RevisionEngine
