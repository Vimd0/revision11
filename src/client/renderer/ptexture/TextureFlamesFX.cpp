#include "client/renderer/ptexture/TextureFlamesFX.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "util/Random.h"

#include <cstddef>

namespace RevisionEngine
{

namespace
{
RevisionEngine::util::Random textureFlamesRandom(0LL);
}

TextureFlamesFX::TextureFlamesFX(int i) : TextureFX(Block::fire->blockIndexInTexture + i * 16), field_1133_g{}, field_1132_h{}
{
}

void TextureFlamesFX::onTick()
{
    for (int i = 0; i < 16; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            int l = 18;
            float f1 = field_1133_g[i + ((j + 1) % 20) * 16] * static_cast<float>(l);
            for (int i1 = i - 1; i1 <= i + 1; i1++)
            {
                for (int k1 = j; k1 <= j + 1; k1++)
                {
                    int i2 = i1;
                    int k2 = k1;
                    if (i2 >= 0 && k2 >= 0 && i2 < 16 && k2 < 20)
                    {
                        f1 += field_1133_g[i2 + k2 * 16];
                    }
                    l++;
                }
            }
            field_1132_h[i + j * 16] = f1 / (static_cast<float>(l) * 1.06f);
            if (j >= 19)
            {
                field_1132_h[i + j * 16] = static_cast<float>(textureFlamesRandom.nextDouble() * textureFlamesRandom.nextDouble() * textureFlamesRandom.nextDouble() * 4.0 + textureFlamesRandom.nextDouble() * 0.10000000149011612 + 0.20000000298023224);
            }
        }
    }
    for (int m = 0; m < 320; m++)
    {
        float oldH = field_1132_h[m];
        float oldG = field_1133_g[m];
        field_1132_h[m] = oldG;
        field_1133_g[m] = oldH;
    }
    for (int k = 0; k < 256; k++)
    {
        float f = field_1133_g[k] * 1.8f;
        if (f > 1.0f)
        {
            f = 1.0f;
        }
        if (f < 0.0f)
        {
            f = 0.0f;
        }
        float f2 = f;
        int j1 = static_cast<int>(f2 * 155.0f + 100.0f);
        int l1 = static_cast<int>(f2 * f2 * 255.0f);
        int j2 = static_cast<int>(f2 * f2 * f2 * f2 * f2 * f2 * f2 * f2 * f2 * f2 * 255.0f);
        int c = 0xff;
        if (f2 < 0.5f)
        {
            c = 0;
        }
        f2 = (f2 - 0.5f) * 2.0f;
        if (anaglyphEnabled)
        {
            int l2 = (j1 * 30 + l1 * 59 + j2 * 11) / 100;
            int i3 = (j1 * 30 + l1 * 70) / 100;
            int j3 = (j1 * 30 + j2 * 70) / 100;
            j1 = l2;
            l1 = i3;
            j2 = j3;
        }
        imageData[static_cast<std::size_t>(k) * 4 + 0] = static_cast<unsigned char>(j1);
        imageData[static_cast<std::size_t>(k) * 4 + 1] = static_cast<unsigned char>(l1);
        imageData[static_cast<std::size_t>(k) * 4 + 2] = static_cast<unsigned char>(j2);
        imageData[static_cast<std::size_t>(k) * 4 + 3] = static_cast<unsigned char>(c);
    }
}

} // namespace RevisionEngine
