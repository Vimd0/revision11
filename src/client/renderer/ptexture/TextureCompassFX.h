#pragma once

#include "client/renderer/ptexture/TextureFX.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class World;

// Animated compass texture that points to the world spawn.
class TextureCompassFX : public TextureFX
{
public:
    static TextureCompassFX* compassTexture;

    explicit TextureCompassFX(client::Minecraft* minecraft);

    void onTick() override;

    void updateAnimation();
    void updateCompass(World* world, double posX, double posZ, double yaw, bool randomize, bool interpolate);

    double currentAngle;
    double angleDelta;

private:
    void render();

    client::Minecraft* mc;
    int compassIconImageData[256];
};

} // namespace RevisionEngine
