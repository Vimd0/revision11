#include "renderer/TextureCompassFX.h"

#include "client/Minecraft.h"
#include "world/ChunkCoordinates.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "renderer/RenderEngine.h"
#include "world/World.h"
#include "world/WorldProvider.h"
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

TextureCompassFX::TextureCompassFX(client::Minecraft* minecraft) : TextureFX(Item::compass->getIconFromDamage(0)), mc(minecraft), compassIconImageData{}, field_4229_i(0.0), field_4228_j(0.0)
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
}

void TextureCompassFX::onTick()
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

    double d = 0.0;
    if (mc->theWorld != nullptr && mc->thePlayer != nullptr)
    {
        ChunkCoordinates chunkcoordinates = mc->theWorld->getSpawnPoint();
        double d2 = static_cast<double>(chunkcoordinates.posX) - mc->thePlayer->posX;
        double d4 = static_cast<double>(chunkcoordinates.posZ) - mc->thePlayer->posZ;
        d = (static_cast<double>(mc->thePlayer->rotationYaw - 90.0f) * 3.1415926535897931) / 180.0 - std::atan2(d4, d2);
        if (mc->theWorld->worldProvider->isAlternateDimension)
        {
            d = textureCompassRandom.nextDouble() * 3.1415927410125732 * 2.0;
        }
    }
    double d1;
    for (d1 = d - field_4229_i; d1 < -3.1415926535897931; d1 += 6.2831853071795862)
    {
    }
    for (; d1 >= 3.1415926535897931; d1 -= 6.2831853071795862)
    {
    }
    if (d1 < -1.0)
    {
        d1 = -1.0;
    }
    if (d1 > 1.0)
    {
        d1 = 1.0;
    }
    field_4228_j += d1 * 0.10000000000000001;
    field_4228_j *= 0.80000000000000004;
    field_4229_i += field_4228_j;
    double d3 = std::sin(field_4229_i);
    double d5 = std::cos(field_4229_i);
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
            int i6 = (i4 * 30 + k4 * 70) / 100;
            int k6 = (i4 * 30 + i5 * 70) / 100;
            i4 = k5;
            k4 = i6;
            i5 = k6;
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
        int j5 = j2 < 0 ? 100 : 20;
        int c1 = 0xff;
        if (anaglyphEnabled)
        {
            int l5 = (j4 * 30 + l4 * 59 + j5 * 11) / 100;
            int j6 = (j4 * 30 + l4 * 70) / 100;
            int l6 = (j4 * 30 + j5 * 70) / 100;
            j4 = l5;
            l4 = j6;
            j5 = l6;
        }
        imageData[static_cast<std::size_t>(l3) * 4 + 0] = static_cast<unsigned char>(j4);
        imageData[static_cast<std::size_t>(l3) * 4 + 1] = static_cast<unsigned char>(l4);
        imageData[static_cast<std::size_t>(l3) * 4 + 2] = static_cast<unsigned char>(j5);
        imageData[static_cast<std::size_t>(l3) * 4 + 3] = static_cast<unsigned char>(c1);
    }
}

} // namespace RevisionEngine
