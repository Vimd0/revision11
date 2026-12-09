#include "client/renderer/ptexture/TextureWaterFlowFX.h"

#include "world/level/block/Block.h"
#include "util/Random.h"

#include <cstddef>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureWaterFlowRandom(0LL);
}

TextureWaterFlowFX::TextureWaterFlowFX() : TextureFX(Block::waterMoving->blockIndexInTexture + 1), field_1138_g{}, field_1137_h{}, field_1136_i{}, field_1135_j{}, tickCounter(0)
{
    tileSize = 2;
}

void TextureWaterFlowFX::onTick()
{
    tickCounter++;
    for (int i = 0; i < 16; i++)
    {
        for (int k = 0; k < 16; k++)
        {
            float f = 0.0f;
            for (int j1 = k - 2; j1 <= k; j1++)
            {
                int k1 = i & 0xf;
                int i2 = j1 & 0xf;
                f += field_1138_g[k1 + i2 * 16];
            }
            field_1137_h[i + k * 16] = f / 3.2f + field_1136_i[i + k * 16] * 0.8f;
        }
    }
    for (int j = 0; j < 16; j++)
    {
        for (int l = 0; l < 16; l++)
        {
            field_1136_i[j + l * 16] += field_1135_j[j + l * 16] * 0.05f;
            if (field_1136_i[j + l * 16] < 0.0f)
            {
                field_1136_i[j + l * 16] = 0.0f;
            }
            field_1135_j[j + l * 16] -= 0.3f;
            if (textureWaterFlowRandom.nextFloat() < 0.20000000000000001f)
            {
                field_1135_j[j + l * 16] = 0.5f;
            }
        }
    }
    for (int m = 0; m < 256; m++)
    {
        float oldH = field_1137_h[m];
        float oldG = field_1138_g[m];
        field_1137_h[m] = oldG;
        field_1138_g[m] = oldH;
    }
    for (int i1 = 0; i1 < 256; i1++)
    {
        float f1 = field_1138_g[i1 - tickCounter * 16 & 0xff];
        if (f1 > 1.0f)
        {
            f1 = 1.0f;
        }
        if (f1 < 0.0f)
        {
            f1 = 0.0f;
        }
        float f2 = f1 * f1;
        int l1 = static_cast<int>(32.0f + f2 * 32.0f);
        int j2 = static_cast<int>(50.0f + f2 * 64.0f);
        int k2 = 255;
        int l2 = static_cast<int>(146.0f + f2 * 50.0f);
        if (anaglyphEnabled)
        {
            int i3 = (l1 * 30 + j2 * 59 + k2 * 11) / 100;
            int j3 = (l1 * 30 + j2 * 70) / 100;
            int k3 = (l1 * 30 + k2 * 70) / 100;
            l1 = i3;
            j2 = j3;
            k2 = k3;
        }
        imageData[static_cast<std::size_t>(i1) * 4 + 0] = static_cast<unsigned char>(l1);
        imageData[static_cast<std::size_t>(i1) * 4 + 1] = static_cast<unsigned char>(j2);
        imageData[static_cast<std::size_t>(i1) * 4 + 2] = static_cast<unsigned char>(k2);
        imageData[static_cast<std::size_t>(i1) * 4 + 3] = static_cast<unsigned char>(l2);
    }
}

} // namespace RevisionEngine
