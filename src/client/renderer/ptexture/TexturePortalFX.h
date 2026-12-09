#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

// Animated nether portal texture.
class TexturePortalFX : public TextureFX
{
public:
    TexturePortalFX();

    void onTick() override;

private:
    int portalTickCounter;
    unsigned char portalTextureData[32][1024];
};

} // namespace RevisionEngine
