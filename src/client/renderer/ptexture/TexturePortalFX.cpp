#include "client/renderer/ptexture/TexturePortalFX.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockPortal.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>
#include <cstddef>

namespace RevisionEngine
{

TexturePortalFX::TexturePortalFX() : TextureFX(Block::portal->blockIndexInTexture), portalTickCounter(0), portalTextureData{}
{
    RevisionEngine::util::Random random(100LL);
    for (int i = 0; i < 32; i++)
    {
        for (int j = 0; j < 16; j++)
        {
            for (int k = 0; k < 16; k++)
            {
                float f = 0.0f;
                for (int l = 0; l < 2; l++)
                {
                    float f1 = static_cast<float>(l) * 8.0f;
                    float f2 = static_cast<float>(l) * 8.0f;
                    float f3 = ((static_cast<float>(j) - f1) / 16.0f) * 2.0f;
                    float f4 = ((static_cast<float>(k) - f2) / 16.0f) * 2.0f;
                    if (f3 < -1.0f)
                    {
                        f3 += 2.0f;
                    }
                    if (f3 >= 1.0f)
                    {
                        f3 -= 2.0f;
                    }
                    if (f4 < -1.0f)
                    {
                        f4 += 2.0f;
                    }
                    if (f4 >= 1.0f)
                    {
                        f4 -= 2.0f;
                    }
                    float f5 = f3 * f3 + f4 * f4;
                    float f6 = static_cast<float>(std::atan2(static_cast<double>(f4), static_cast<double>(f3))) + ((((static_cast<float>(i) / 32.0f) * 3.141593f * 2.0f - f5 * 10.0f) + static_cast<float>(l * 2)) * static_cast<float>(l * 2 - 1));
                    f6 = (RevisionEngine::util::MathHelper::sin(f6) + 1.0f) / 2.0f;
                    f6 /= f5 + 1.0f;
                    f += f6 * 0.5f;
                }
                f += random.nextFloat() * 0.1f;
                int i1 = static_cast<int>(f * 100.0f + 155.0f);
                int j1 = static_cast<int>(f * f * 200.0f + 55.0f);
                int k1 = static_cast<int>(f * f * f * f * 255.0f);
                int l1 = static_cast<int>(f * 100.0f + 155.0f);
                int i2 = k * 16 + j;
                portalTextureData[i][i2 * 4 + 0] = static_cast<unsigned char>(j1);
                portalTextureData[i][i2 * 4 + 1] = static_cast<unsigned char>(k1);
                portalTextureData[i][i2 * 4 + 2] = static_cast<unsigned char>(i1);
                portalTextureData[i][i2 * 4 + 3] = static_cast<unsigned char>(l1);
            }
        }
    }
}

void TexturePortalFX::onTick()
{
    portalTickCounter++;
    unsigned char* abyte0 = portalTextureData[portalTickCounter & 0x1f];
    for (int i = 0; i < 256; i++)
    {
        int j = abyte0[i * 4 + 0] & 0xff;
        int k = abyte0[i * 4 + 1] & 0xff;
        int l = abyte0[i * 4 + 2] & 0xff;
        int i1 = abyte0[i * 4 + 3] & 0xff;
        if (anaglyphEnabled)
        {
            int j1 = (j * 30 + k * 59 + l * 11) / 100;
            int k1 = (j * 30 + k * 70) / 100;
            int l1 = (j * 30 + l * 70) / 100;
            j = j1;
            k = k1;
            l = l1;
        }
        imageData[static_cast<std::size_t>(i) * 4 + 0] = static_cast<unsigned char>(j);
        imageData[static_cast<std::size_t>(i) * 4 + 1] = static_cast<unsigned char>(k);
        imageData[static_cast<std::size_t>(i) * 4 + 2] = static_cast<unsigned char>(l);
        imageData[static_cast<std::size_t>(i) * 4 + 3] = static_cast<unsigned char>(i1);
    }
}

} // namespace RevisionEngine
