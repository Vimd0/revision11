#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine
{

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
