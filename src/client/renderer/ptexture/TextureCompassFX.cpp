#include "client/renderer/ptexture/TextureCompassFX.h"

#include "client/Minecraft.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "client/renderer/RenderEngine.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>
#include <cstddef>
#include <vector>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureCompassRandom(0LL);
}

TextureCompassFX* TextureCompassFX::compassTexture = nullptr;

TextureCompassFX::TextureCompassFX(client::Minecraft* minecraft) : TextureFX(Item::compass->getIconFromDamage(0)), mc(minecraft), compassIconImageData{}, currentAngle(0.0), angleDelta(0.0)
{
    tileImage = 1;
    const std::vector<int>& items = mc->renderEngine->getTextureContents("/gui/items.png");
    const int x0 = (iconIndex % 16) * 16;
    const int y0 = (iconIndex / 16) * 16;
    for (int i = 0; i < 256; i++)
    {
        const int row = i / 16;
        const int col = i % 16;
        compassIconImageData[i] = items[static_cast<std::size_t>((y0 + row) * 256 + (x0 + col))];
    }
    compassTexture = this;
}

void TextureCompassFX::onTick()
{
    updateAnimation();
}

void TextureCompassFX::updateAnimation()
{
    if (mc->theWorld != nullptr && mc->thePlayer != nullptr)
    {
        updateCompass(mc->theWorld, mc->thePlayer->posX, mc->thePlayer->posZ, static_cast<double>(mc->thePlayer->rotationYaw), false, false);
    }
    else
    {
        updateCompass(nullptr, 0.0, 0.0, 0.0, true, false);
    }
}

void TextureCompassFX::updateCompass(World* world, double posX, double posZ, double yaw, bool randomize, bool interpolate)
{
    double targetAngle = 0.0;
    if (world != nullptr && !randomize)
    {
        ChunkCoordinates chunkcoordinates = world->getSpawnPoint();
        const double spawnDeltaX = static_cast<double>(chunkcoordinates.posX) - posX;
        const double spawnDeltaZ = static_cast<double>(chunkcoordinates.posZ) - posZ;
        yaw = std::fmod(yaw, 360.0);
        targetAngle = (yaw - 90.0) * 3.1415926535897931 / 180.0 - std::atan2(spawnDeltaZ, spawnDeltaX);
        if (world->worldProvider->isAlternateDimension)
        {
            targetAngle = textureCompassRandom.nextDouble() * 3.1415927410125732 * 2.0;
        }
    }

    if (interpolate)
    {
        currentAngle = targetAngle;
    }
    else
    {
        double diff;
        for (diff = targetAngle - currentAngle; diff < -3.1415926535897931; diff += 6.2831853071795862)
        {
        }
        for (; diff >= 3.1415926535897931; diff -= 6.2831853071795862)
        {
        }
        if (diff < -1.0)
        {
            diff = -1.0;
        }
        if (diff > 1.0)
        {
            diff = 1.0;
        }
        angleDelta += diff * 0.10000000000000001;
        angleDelta *= 0.80000000000000004;
        currentAngle += angleDelta;
    }

    render();
}

void TextureCompassFX::render()
{
    for (int i = 0; i < 256; i++)
    {
        int j = compassIconImageData[i] >> 24 & 0xff;
        int k = compassIconImageData[i] >> 16 & 0xff;
        int l = compassIconImageData[i] >> 8 & 0xff;
        int i1 = compassIconImageData[i] >> 0 & 0xff;
        if (anaglyphEnabled)
        {
            int j1 = (k * 30 + l * 59 + i1 * 11) / 100;
            int k1 = (k * 30 + l * 70) / 100;
            int l1 = (k * 30 + i1 * 70) / 100;
            k = j1;
            l = k1;
            i1 = l1;
        }
        imageData[static_cast<std::size_t>(i) * 4 + 0] = static_cast<unsigned char>(k);
        imageData[static_cast<std::size_t>(i) * 4 + 1] = static_cast<unsigned char>(l);
        imageData[static_cast<std::size_t>(i) * 4 + 2] = static_cast<unsigned char>(i1);
        imageData[static_cast<std::size_t>(i) * 4 + 3] = static_cast<unsigned char>(j);
    }

    const double d3 = std::sin(currentAngle);
    const double d5 = std::cos(currentAngle);
    for (int i2 = -4; i2 <= 4; i2++)
    {
        int k2 = static_cast<int>(8.5 + d5 * static_cast<double>(i2) * 0.29999999999999999);
        int i3 = static_cast<int>(7.5 - d3 * static_cast<double>(i2) * 0.29999999999999999 * 0.5);
        int k3 = i3 * 16 + k2;
        int i4 = 100;
        int k4 = 100;
        int i5 = 100;
        int c = 0xff;
        if (anaglyphEnabled)
        {
            int k5 = (i4 * 30 + k4 * 59 + i5 * 11) / 100;
            int k6 = (i4 * 30 + k4 * 70) / 100;
            int l6 = (i4 * 30 + i5 * 70) / 100;
            i4 = k5;
            k4 = k6;
            i5 = l6;
        }
        imageData[static_cast<std::size_t>(k3) * 4 + 0] = static_cast<unsigned char>(i4);
        imageData[static_cast<std::size_t>(k3) * 4 + 1] = static_cast<unsigned char>(k4);
        imageData[static_cast<std::size_t>(k3) * 4 + 2] = static_cast<unsigned char>(i5);
        imageData[static_cast<std::size_t>(k3) * 4 + 3] = static_cast<unsigned char>(c);
    }

    for (int j2 = -8; j2 <= 16; j2++)
    {
        int l2 = static_cast<int>(8.5 + d3 * static_cast<double>(j2) * 0.29999999999999999);
        int j3 = static_cast<int>(7.5 + d5 * static_cast<double>(j2) * 0.29999999999999999 * 0.5);
        int l3 = j3 * 16 + l2;
        int j4 = j2 < 0 ? 100 : 255;
        int l4 = j2 < 0 ? 100 : 20;
        int l5 = j2 < 0 ? 100 : 20;
        int c1 = 0xff;
        if (anaglyphEnabled)
        {
            int l6 = (j4 * 30 + l4 * 59 + l5 * 11) / 100;
            int m4 = (j4 * 30 + l4 * 70) / 100;
            int m5 = (j4 * 30 + l5 * 70) / 100;
            j4 = l6;
            l4 = m4;
            l5 = m5;
        }
        imageData[static_cast<std::size_t>(l3) * 4 + 0] = static_cast<unsigned char>(j4);
        imageData[static_cast<std::size_t>(l3) * 4 + 1] = static_cast<unsigned char>(l4);
        imageData[static_cast<std::size_t>(l3) * 4 + 2] = static_cast<unsigned char>(l5);
        imageData[static_cast<std::size_t>(l3) * 4 + 3] = static_cast<unsigned char>(c1);
    }
}

} // namespace RevisionEngine
