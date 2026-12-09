#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated fire texture used by burning blocks.
class TextureFlamesFX : public TextureFX
{
public:
    explicit TextureFlamesFX(int i);

    void onTick() override;

protected:
    float field_1133_g[320];
    float field_1132_h[320];
};

} // namespace RevisionEngine
