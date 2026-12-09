#include "client/renderer/ptexture/TextureLavaFlowFX.h"

#include "world/level/block/Block.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cstddef>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureLavaFlowRandom(0LL);
}

TextureLavaFlowFX::TextureLavaFlowFX() : TextureFX(Block::lavaMoving->blockIndexInTexture + 1), field_1143_g{}, field_1142_h{}, field_1141_i{}, field_1140_j{}, field_1139_k(0)
{
    tileSize = 2;
}

void TextureLavaFlowFX::onTick()
{
    field_1139_k++;
    for (int i = 0; i < 16; i++)
    {
        for (int j = 0; j < 16; j++)
        {
            float f = 0.0f;
            int l = static_cast<int>(RevisionEngine::util::MathHelper::sin((static_cast<float>(j) * 3.141593f * 2.0f) / 16.0f) * 1.2f);
            int i1 = static_cast<int>(RevisionEngine::util::MathHelper::sin((static_cast<float>(i) * 3.141593f * 2.0f) / 16.0f) * 1.2f);
            for (int k1 = i - 1; k1 <= i + 1; k1++)
            {
                for (int i2 = j - 1; i2 <= j + 1; i2++)
                {
                    int k2 = (k1 + l) & 0xf;
                    int i3 = (i2 + i1) & 0xf;
                    f += field_1143_g[k2 + i3 * 16];
                }
            }
            field_1142_h[i + j * 16] = f / 10.0f + ((field_1141_i[(i + 0 & 0xf) + (j + 0 & 0xf) * 16] + field_1141_i[(i + 1 & 0xf) + (j + 0 & 0xf) * 16] + field_1141_i[(i + 1 & 0xf) + (j + 1 & 0xf) * 16] + field_1141_i[(i + 0 & 0xf) + (j + 1 & 0xf) * 16]) / 4.0f) * 0.8f;
            field_1141_i[i + j * 16] += field_1140_j[i + j * 16] * 0.01f;
            if (field_1141_i[i + j * 16] < 0.0f)
            {
                field_1141_i[i + j * 16] = 0.0f;
            }
            field_1140_j[i + j * 16] -= 0.06f;
            if (textureLavaFlowRandom.nextFloat() < 0.0050000000000000001f)
            {
                field_1140_j[i + j * 16] = 1.5f;
            }
        }
    }
    for (int m = 0; m < 256; m++)
    {
        float oldH = field_1142_h[m];
        float oldG = field_1143_g[m];
        field_1142_h[m] = oldG;
        field_1143_g[m] = oldH;
    }
    for (int k = 0; k < 256; k++)
    {
        float f1 = field_1143_g[k - (field_1139_k / 3) * 16 & 0xff] * 2.0f;
        if (f1 > 1.0f)
        {
            f1 = 1.0f;
        }
        if (f1 < 0.0f)
        {
            f1 = 0.0f;
        }
        float f2 = f1;
        int j1 = static_cast<int>(f2 * 100.0f + 155.0f);
        int l1 = static_cast<int>(f2 * f2 * 255.0f);
        int j2 = static_cast<int>(f2 * f2 * f2 * f2 * 128.0f);
        if (anaglyphEnabled)
        {
            int l2 = (j1 * 30 + l1 * 59 + j2 * 11) / 100;
            int j3 = (j1 * 30 + l1 * 70) / 100;
            int k3 = (j1 * 30 + j2 * 70) / 100;
            j1 = l2;
            l1 = j3;
            j2 = k3;
        }
        imageData[static_cast<std::size_t>(k) * 4 + 0] = static_cast<unsigned char>(j1);
        imageData[static_cast<std::size_t>(k) * 4 + 1] = static_cast<unsigned char>(l1);
        imageData[static_cast<std::size_t>(k) * 4 + 2] = static_cast<unsigned char>(j2);
        imageData[static_cast<std::size_t>(k) * 4 + 3] = static_cast<unsigned char>(0xff);
    }
}

} // namespace RevisionEngine
