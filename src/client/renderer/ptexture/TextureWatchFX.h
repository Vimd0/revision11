#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

// Animated clock texture that follows the time of day.
class TextureWatchFX : public TextureFX
{
public:
    explicit TextureWatchFX(client::Minecraft* minecraft);

    void onTick() override;

private:
    client::Minecraft* mc;
    int watchIconImageData[256];
    int dialImageData[256];
    double field_4222_j;
    double field_4221_k;
};

} // namespace RevisionEngine
