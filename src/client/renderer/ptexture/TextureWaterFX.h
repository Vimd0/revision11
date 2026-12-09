#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated still water texture.
class TextureWaterFX : public TextureFX
{
public:
    TextureWaterFX();

    void onTick() override;

protected:
    float field_1158_g[256];
    float field_1157_h[256];
    float field_1156_i[256];
    float field_1155_j[256];

private:
    int tickCounter;
};

} // namespace RevisionEngine
