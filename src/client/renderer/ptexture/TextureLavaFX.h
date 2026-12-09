#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated still lava texture.
class TextureLavaFX : public TextureFX
{
public:
    TextureLavaFX();

    void onTick() override;

protected:
    float field_1147_g[256];
    float field_1146_h[256];
    float field_1145_i[256];
    float field_1144_j[256];
};

} // namespace RevisionEngine
