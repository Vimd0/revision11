#include "client/renderer/ptexture/TextureWaterFX.h"

#include "world/level/block/Block.h"
#include "util/Random.h"

#include <cstddef>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureWaterRandom(0LL);
}

TextureWaterFX::TextureWaterFX() : TextureFX(Block::waterMoving->blockIndexInTexture), field_1158_g{}, field_1157_h{}, field_1156_i{}, field_1155_j{}, tickCounter(0)
{
}

void TextureWaterFX::onTick()
{
    tickCounter++;
    for (int i = 0; i < 16; i++)
    {
        for (int k = 0; k < 16; k++)
        {
            float f = 0.0f;
            for (int j1 = i - 1; j1 <= i + 1; j1++)
            {
                int k1 = j1 & 0xf;
                int i2 = k & 0xf;
                f += field_1158_g[k1 + i2 * 16];
            }
            field_1157_h[i + k * 16] = f / 3.3f + field_1156_i[i + k * 16] * 0.8f;
        }
    }
    for (int j = 0; j < 16; j++)
    {
        for (int l = 0; l < 16; l++)
        {
            field_1156_i[j + l * 16] += field_1155_j[j + l * 16] * 0.05f;
            if (field_1156_i[j + l * 16] < 0.0f)
            {
                field_1156_i[j + l * 16] = 0.0f;
            }
            field_1155_j[j + l * 16] -= 0.1f;
            if (textureWaterRandom.nextFloat() < 0.050000000000000003f)
            {
                field_1155_j[j + l * 16] = 0.5f;
            }
        }
    }
    for (int m = 0; m < 256; m++)
    {
        float oldH = field_1157_h[m];
        float oldG = field_1158_g[m];
        field_1157_h[m] = oldG;
        field_1158_g[m] = oldH;
    }
    for (int i1 = 0; i1 < 256; i1++)
    {
        float f1 = field_1158_g[i1];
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
