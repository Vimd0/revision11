#include "client/renderer/ptexture/TextureWatchFX.h"

#include "client/Minecraft.h"
#include "world/item/Item.h"
#include "client/renderer/RenderEngine.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "util/Random.h"

#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureWatchRandom(0LL);
}

TextureWatchFX::TextureWatchFX(client::Minecraft* minecraft) : TextureFX(Item::pocketSundial->getIconFromDamage(0)), mc(minecraft), watchIconImageData{}, dialImageData{}, field_4222_j(0.0), field_4221_k(0.0)
{
    tileImage = 1;
    const std::vector<int>& items = mc->renderEngine->getTextureContents("/gui/items.png");
    const int x0 = (iconIndex % 16) * 16;
    const int y0 = (iconIndex / 16) * 16;
    for (int i = 0; i < 256; i++)
    {
        const int row = i / 16;
        const int col = i % 16;
        watchIconImageData[i] = items[static_cast<std::size_t>((y0 + row) * 256 + (x0 + col))];
    }
    const std::vector<int>& dial = mc->renderEngine->getTextureContents("/misc/dial.png");
    for (int i = 0; i < 256; i++)
    {
        dialImageData[i] = dial[static_cast<std::size_t>(i)];
    }
}

void TextureWatchFX::onTick()
{
    double d = 0.0;
    if (mc->theWorld != nullptr && mc->thePlayer != nullptr)
    {
        float f = mc->theWorld->getCelestialAngle(1.0f);
        d = -static_cast<double>(f) * 3.141593f * 2.0f;
        if (mc->theWorld->worldProvider->isAlternateDimension)
        {
            d = textureWatchRandom.nextDouble() * 3.1415927410125732 * 2.0;
        }
    }
    double d1;
    for (d1 = d - field_4222_j; d1 < -3.1415926535897931; d1 += 6.2831853071795862)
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
    field_4221_k += d1 * 0.10000000000000001;
    field_4221_k *= 0.80000000000000004;
    field_4222_j += field_4221_k;
    double d2 = std::sin(field_4222_j);
    double d3 = std::cos(field_4222_j);
    for (int i = 0; i < 256; i++)
    {
        int j = watchIconImageData[i] >> 24 & 0xff;
        int k = watchIconImageData[i] >> 16 & 0xff;
        int l = watchIconImageData[i] >> 8 & 0xff;
        int i1 = watchIconImageData[i] >> 0 & 0xff;
        if (k == i1 && l == 0 && i1 > 0)
        {
            double d4 = -((static_cast<double>(i % 16) / 15.0) - 0.5);
            double d5 = (static_cast<double>(i / 16) / 15.0) - 0.5;
            int i2 = k;
            int j2 = static_cast<int>((d4 * d3 + d5 * d2 + 0.5) * 16.0);
            int k2 = static_cast<int>(((d5 * d3 - d4 * d2) + 0.5) * 16.0);
            int l2 = (j2 & 0xf) + (k2 & 0xf) * 16;
            j = dialImageData[l2] >> 24 & 0xff;
            k = ((dialImageData[l2] >> 16 & 0xff) * i2) / 255;
            l = ((dialImageData[l2] >> 8 & 0xff) * i2) / 255;
            i1 = ((dialImageData[l2] >> 0 & 0xff) * i2) / 255;
        }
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
}

} // namespace RevisionEngine
