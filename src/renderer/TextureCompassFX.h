#pragma once

#include "renderer/TextureFX.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class TextureCompassFX : public TextureFX
{
public:
    explicit TextureCompassFX(client::Minecraft* minecraft);

    void onTick() override;

private:
    client::Minecraft* mc;
    int compassIconImageData[256];
    double field_4229_i;
    double field_4228_j;
};

} // namespace RevisionEngine
