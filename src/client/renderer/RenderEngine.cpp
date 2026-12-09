#include "client/renderer/RenderEngine.h"

#include "client/renderer/GLAllocation.h"
#include "client/renderer/PatchManager.h"
#include "client/renderer/ptexture/TextureFX.h"
#include "client/skins/TexturePackBase.h"
#include "client/skins/TexturePackList.h"

#include "platform/GL.h"
#include "client/GameSettings.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <queue>
#include <system_error>
#include <vector>


namespace RevisionEngine
{

namespace
{
std::shared_ptr<std::vector<unsigned char>> readFileBytes(const std::string& path)
{
    std::ifstream in(std::filesystem::path(path), std::ios::binary | std::ios::ate);
    if (!in)
    {
        return nullptr;
    }
    const std::streamoff size = in.tellg();
    if (size <= 0)
    {
        return nullptr;
    }
    in.seekg(0, std::ios::beg);
    std::shared_ptr<std::vector<unsigned char>> bytes = std::make_shared<std::vector<unsigned char>>(static_cast<std::size_t>(size));
    in.read(reinterpret_cast<char*>(bytes->data()), size);
    if (!in)
    {
        return nullptr;
    }
    return bytes;
}

constexpr int kMipLevels = 2;

void bleedTransparentPixels(std::vector<unsigned char>& pixels, int width, int height, int tileWidth = 0, int tileHeight = 0)
{
    const int regionWidth = tileWidth > 0 ? tileWidth : width;
    const int regionHeight = tileHeight > 0 ? tileHeight : height;

    for (int regionY = 0; regionY < height; regionY += regionHeight)
    {
        for (int regionX = 0; regionX < width; regionX += regionWidth)
        {
            const int w = std::min(regionWidth, width - regionX);
            const int h = std::min(regionHeight, height - regionY);
            const int count = w * h;
            std::vector<unsigned char> colours(static_cast<std::size_t>(count) * 3);
            std::vector<unsigned char> filled(static_cast<std::size_t>(count), 0);
            std::queue<int> frontier;

            for (int y = 0; y < h; y++)
            {
                for (int x = 0; x < w; x++)
                {
                    const int local = y * w + x;
                    const std::size_t source = (static_cast<std::size_t>(regionY + y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(regionX + x)) * 4;
                    colours[static_cast<std::size_t>(local) * 3 + 0] = pixels[source + 0];
                    colours[static_cast<std::size_t>(local) * 3 + 1] = pixels[source + 1];
                    colours[static_cast<std::size_t>(local) * 3 + 2] = pixels[source + 2];
                    if (pixels[source + 3] != 0)
                    {
                        filled[static_cast<std::size_t>(local)] = 1;
                        frontier.push(local);
                    }
                }
            }

            if (frontier.empty())
            {
                continue;
            }

            static const int offsets[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
            while (!frontier.empty())
            {
                const int local = frontier.front();
                frontier.pop();
                const int x = local % w;
                const int y = local / w;
                for (const auto& offset : offsets)
                {
                    const int nx = x + offset[0];
                    const int ny = y + offset[1];
                    if (nx < 0 || nx >= w || ny < 0 || ny >= h)
                    {
                        continue;
                    }
                    const int next = ny * w + nx;
                    if (filled[static_cast<std::size_t>(next)] != 0)
                    {
                        continue;
                    }
                    filled[static_cast<std::size_t>(next)] = 1;
                    for (int channel = 0; channel < 3; channel++)
                    {
                        colours[static_cast<std::size_t>(next) * 3 + channel] = colours[static_cast<std::size_t>(local) * 3 + channel];
                    }
                    frontier.push(next);
                }
            }

            for (int y = 0; y < h; y++)
            {
                for (int x = 0; x < w; x++)
                {
                    const int local = y * w + x;
                    const std::size_t target = (static_cast<std::size_t>(regionY + y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(regionX + x)) * 4;
                    pixels[target + 0] = colours[static_cast<std::size_t>(local) * 3 + 0];
                    pixels[target + 1] = colours[static_cast<std::size_t>(local) * 3 + 1];
                    pixels[target + 2] = colours[static_cast<std::size_t>(local) * 3 + 2];
                }
            }
        }
    }
}

std::vector<unsigned char> downsampleRgba(const std::vector<unsigned char>& src, int srcWidth, int srcHeight, int& dstWidth, int& dstHeight)
{
    dstWidth = std::max(1, srcWidth >> 1);
    dstHeight = std::max(1, srcHeight >> 1);
    std::vector<unsigned char> dst(static_cast<std::size_t>(dstWidth) * static_cast<std::size_t>(dstHeight) * 4);

    auto pixel = [&](int x, int y) -> const unsigned char* {x = std::min(std::max(x, 0), srcWidth - 1);
        y = std::min(std::max(y, 0), srcHeight - 1);
        return &src[(static_cast<std::size_t>(y) * static_cast<std::size_t>(srcWidth) + static_cast<std::size_t>(x)) * 4];
    };

    for (int y = 0; y < dstHeight; y++)
    {
        for (int x = 0; x < dstWidth; x++)
        {
            int alphaSum = 0;
            int r = 0;
            int g = 0;
            int b = 0;
            int plainR = 0;
            int plainG = 0;
            int plainB = 0;
            for (int yy = 0; yy < 2; yy++)
            {
                for (int xx = 0; xx < 2; xx++)
                {
                    const unsigned char* p = pixel(x * 2 + xx, y * 2 + yy);
                    const int a = p[3];
                    alphaSum += a;
                    r += p[0] * a;
                    g += p[1] * a;
                    b += p[2] * a;
                    plainR += p[0];
                    plainG += p[1];
                    plainB += p[2];
                }
            }
            unsigned char* out = &dst[(static_cast<std::size_t>(y) * static_cast<std::size_t>(dstWidth) + static_cast<std::size_t>(x)) * 4];
            out[3] = static_cast<unsigned char>((alphaSum + 2) / 4);
            if (alphaSum > 0)
            {
                out[0] = static_cast<unsigned char>((r + alphaSum / 2) / alphaSum);
                out[1] = static_cast<unsigned char>((g + alphaSum / 2) / alphaSum);
                out[2] = static_cast<unsigned char>((b + alphaSum / 2) / alphaSum);
            }
            else
            {
                // Keep the colour even when the whole 2x2 block is transparent;
                // the alpha remains zero, but a later linear mip blend must not
                // pull black into the visible edge.
                out[0] = static_cast<unsigned char>((plainR + 2) / 4);
                out[1] = static_cast<unsigned char>((plainG + 2) / 4);
                out[2] = static_cast<unsigned char>((plainB + 2) / 4);
            }
        }
    }
    return dst;
}
} // namespace


RenderEngine::RenderEngine(TexturePackList* texturepacklist, util::GameSettings* gamesettings) : clampTexture(false), blurTexture(false), boundTexture(-1), textureMap(), textureContentsMap(), textureNameToImageMap(), singleIntBuffer(), imageData(), textureList(), options(gamesettings), texturePack(texturepacklist), missingTextureImage(), blurredGlintTexture(-1), squaredGlintTexture(-1), squaredGlintBuilding(false), opaqueHotbarTexture(-1)
{
    singleIntBuffer = GLAllocation::createDirectIntBuffer(1);
    imageData = GLAllocation::createDirectByteBuffer(0x1000000);
    missingTextureImage = ImageData::create(64, 64);
    missingTextureImage->fillRect(0, 0, 64, 64, static_cast<int>(0xFFFFFFFF));
    for (int y = 0; y < 64; y += 8)
    {
        missingTextureImage->fillRect(0, y, 64, 1, static_cast<int>(0xFF000000));
    }
    for (int x = 0; x < 64; x += 8)
    {
        missingTextureImage->fillRect(x, 0, 1, 64, static_cast<int>(0xFF000000));
    }
    PatchManager::instance().reload();
}

const std::vector<int>& RenderEngine::getTextureContents(const std::string& s)
{
    TexturePackBase* texturepackbase = texturePack->selectedTexturePack;
    std::map<std::string, std::vector<int>>::iterator cached = textureContentsMap.find(s);
    if (cached != textureContentsMap.end())
    {
        return cached->second;
    }
    try
    {
        std::shared_ptr<ImageData> bufferedimage;
        if (s.rfind("##", 0) == 0)
        {
            bufferedimage = unwrapImageByColumns(readTextureImage(texturepackbase->getResourceAsStream(s.substr(2))));
        }
        else if (s.rfind("%clamp%", 0) == 0)
        {
            clampTexture = true;
            bufferedimage = readTextureImage(texturepackbase->getResourceAsStream(s.substr(7)));
            clampTexture = false;
        }
        else if (s.rfind("%blur%", 0) == 0)
        {
            blurTexture = true;
            clampTexture = true;
            bufferedimage = readTextureImage(texturepackbase->getResourceAsStream(s.substr(6)));
            clampTexture = false;
            blurTexture = false;
        }
        else
        {
            std::shared_ptr<std::vector<unsigned char>> inputstream = texturepackbase->getResourceAsStream(s);
            if (inputstream == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            else
            {
                bufferedimage = readTextureImage(inputstream);
            }
        }
        if (bufferedimage == nullptr)
        {
            bufferedimage = missingTextureImage;
        }
        applyTexturePatches(s, bufferedimage);
        std::vector<int> ai = getImageContentsAndAllocate(bufferedimage);
        textureContentsMap[s] = ai;
        return textureContentsMap[s];
    }
    catch (...)
    {
        std::fprintf(stderr, "RenderEngine: failed to read texture contents %s\n", s.c_str());
    }
    std::vector<int> ai2 = getImageContentsAndAllocate(missingTextureImage);
    textureContentsMap[s] = ai2;
    return textureContentsMap[s];
}

std::vector<int> RenderEngine::getImageContentsAndAllocate(const std::shared_ptr<ImageData>& bufferedimage)
{
    std::vector<int> ai(static_cast<std::size_t>(bufferedimage->width * bufferedimage->height));
    bufferedimage->getRGB(ai.data());
    return ai;
}

void RenderEngine::getImageContents(const std::shared_ptr<ImageData>& bufferedimage, std::vector<int>& ai)
{
    const std::size_t size = static_cast<std::size_t>(bufferedimage->width) * static_cast<std::size_t>(bufferedimage->height);
    if (ai.size() != size)
    {
        ai.resize(size);
    }
    bufferedimage->getRGB(ai.data());
}

int RenderEngine::getTexture(const std::string& s)
{
    TexturePackBase* texturepackbase = texturePack->selectedTexturePack;
    std::map<std::string, int>::iterator integer = textureMap.find(s);
    if (integer != textureMap.end())
    {
        return integer->second;
    }
    try
    {
        singleIntBuffer.clear();
        GLAllocation::generateTextureNames(singleIntBuffer);
        int i = singleIntBuffer.get(0);
        const bool mipmap = shouldMipmapTexture(s);
        auto setupLoadedTexture = [&](const std::shared_ptr<ImageData>& bufferedimage)
        {
            if (bufferedimage != nullptr && bufferedimage != missingTextureImage)
            {
                applyTexturePatches(s, bufferedimage);
                setupTexture(bufferedimage, i, mipmap);
                return;
            }
            setupTexture(missingTextureImage, i, mipmap);
        };
        if (s.rfind("##", 0) == 0)
        {
            std::shared_ptr<ImageData> bufferedimage = unwrapImageByColumns(readTextureImage(texturepackbase->getResourceAsStream(s.substr(2))));
            if (bufferedimage == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            setupLoadedTexture(bufferedimage);
        }
        else if (s.rfind("%clamp%", 0) == 0)
        {
            clampTexture = true;
            std::shared_ptr<ImageData> bufferedimage = readTextureImage(texturepackbase->getResourceAsStream(s.substr(7)));
            if (bufferedimage == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            setupLoadedTexture(bufferedimage);
            clampTexture = false;
        }
        else if (s.rfind("%blur%", 0) == 0)
        {
            blurTexture = true;
            std::shared_ptr<ImageData> bufferedimage = readTextureImage(texturepackbase->getResourceAsStream(s.substr(6)));
            if (bufferedimage == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            setupLoadedTexture(bufferedimage);
            blurTexture = false;
        }
        else if (s.rfind("%blurclamp%", 0) == 0)
        {
            blurTexture = true;
            clampTexture = true;
            std::shared_ptr<ImageData> bufferedimage = readTextureImage(texturepackbase->getResourceAsStream(s.substr(11)));
            if (bufferedimage == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            setupLoadedTexture(bufferedimage);
            blurTexture = false;
            clampTexture = false;
        }
        else if (s.rfind("%file%", 0) == 0)
        {
            std::shared_ptr<std::vector<unsigned char>> inputstream = readFileBytes(s.substr(6));
            std::shared_ptr<ImageData> bufferedimage;
            if (inputstream == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            else
            {
                bufferedimage = readTextureImage(inputstream);
                if (bufferedimage == nullptr)
                {
                    bufferedimage = missingTextureImage;
                }
            }
            setupLoadedTexture(bufferedimage);
        }
        else
        {
            std::shared_ptr<std::vector<unsigned char>> inputstream = texturepackbase->getResourceAsStream(s);
            std::shared_ptr<ImageData> bufferedimage;
            if (inputstream == nullptr)
            {
                bufferedimage = missingTextureImage;
            }
            else
            {
                bufferedimage = readTextureImage(inputstream);
                if (bufferedimage == nullptr)
                {
                    bufferedimage = missingTextureImage;
                }
            }
            setupLoadedTexture(bufferedimage);
        }
        textureMap[s] = i;
        return i;
    }
    catch (...)
    {
        std::fprintf(stderr, "RenderEngine: failed to set up texture %s\n", s.c_str());
    }
    GLAllocation::generateTextureNames(singleIntBuffer);
    int j = singleIntBuffer.get(0);
    setupTexture(missingTextureImage, j);
    textureMap[s] = j;
    return j;
}

std::shared_ptr<ImageData> RenderEngine::unwrapImageByColumns(const std::shared_ptr<ImageData>& bufferedimage)
{
    int i = bufferedimage->width / 16;
    std::shared_ptr<ImageData> bufferedimage1 = ImageData::create(16, bufferedimage->height * i);
    for (int j = 0; j < i; j++)
    {
        bufferedimage1->drawImage(*bufferedimage, -j * 16, j * bufferedimage->height);
    }
    return bufferedimage1;
}

int RenderEngine::allocateAndSetupTexture(const std::shared_ptr<ImageData>& bufferedimage)
{
    singleIntBuffer.clear();
    GLAllocation::generateTextureNames(singleIntBuffer);
    int i = singleIntBuffer.get(0);
    setupTexture(bufferedimage, i);
    textureNameToImageMap.addKey(i, bufferedimage);
    return i;
}

void RenderEngine::setupTexture(const std::shared_ptr<ImageData>& bufferedimage, int i, bool mipmap)
{
    bindTexture(i);
    if (mipmap)
    {
        // Console: nearest inside a level, linear blend between the levels the
        // hardware picks as the texture shrinks with distance.
        glTexParameteri(3553, 10241, 9986);
        glTexParameteri(3553, 10240, 9728);
    }
    else
    {
        glTexParameteri(3553, 10241, 9728);
        glTexParameteri(3553, 10240, 9728);
    }
    if (blurTexture)
    {
        glTexParameteri(3553, 10241, 9729);
        glTexParameteri(3553, 10240, 9729);
    }
    if (clampTexture)
    {
        // GLES 1.1 has no GL_CLAMP (10496); it only accepts
        // GL_CLAMP_TO_EDGE (33071). Using the desktop enum leaves the
        // default GL_REPEAT active on Android, which tiles clamped textures
        // such as misc/shadow.png into a visible grid.
        glTexParameteri(3553, 10242, 33071);
        glTexParameteri(3553, 10243, 33071);
    }
    else
    {
        glTexParameteri(3553, 10242, 10497);
        glTexParameteri(3553, 10243, 10497);
    }
    const int j = bufferedimage->width;
    const int k = bufferedimage->height;
    std::vector<int> ai(static_cast<std::size_t>(j * k));
    std::vector<unsigned char> abyte0(static_cast<std::size_t>(j * k * 4));
    bufferedimage->getRGB(ai.data());
    for (int l = 0; l < j * k; l++)
    {
        int j1 = ai[static_cast<std::size_t>(l)] >> 24 & 0xff;
        int l1 = ai[static_cast<std::size_t>(l)] >> 16 & 0xff;
        int j2 = ai[static_cast<std::size_t>(l)] >> 8 & 0xff;
        int l2 = ai[static_cast<std::size_t>(l)] & 0xff;
        if (options != nullptr && options->anaglyph)
        {
            int j3 = (l1 * 30 + j2 * 59 + l2 * 11) / 100;
            int l3 = (l1 * 30 + j2 * 70) / 100;
            int j4 = (l1 * 30 + l2 * 70) / 100;
            l1 = j3;
            j2 = l3;
            l2 = j4;
        }
        abyte0[static_cast<std::size_t>(l * 4 + 0)] = static_cast<unsigned char>(l1);
        abyte0[static_cast<std::size_t>(l * 4 + 1)] = static_cast<unsigned char>(j2);
        abyte0[static_cast<std::size_t>(l * 4 + 2)] = static_cast<unsigned char>(l2);
        abyte0[static_cast<std::size_t>(l * 4 + 3)] = static_cast<unsigned char>(j1);
    }

    if (mipmap)
    {
        bleedTransparentPixels(abyte0, j, k, 16, 16);
    }

    imageData.clear();
    imageData.put(abyte0.data(), abyte0.size());
    imageData.position = 0;
    imageData.limit = abyte0.size();
    RevisionEngine::platform::glTexImage2D(3553, 0, 6408, j, k, 0, 6408, 5121, imageData);
    if (mipmap)
    {
        uploadMipmaps(abyte0, j, k);
    }
}

bool RenderEngine::shouldMipmapTexture(const std::string& s) const
{
    // Only the block atlas draws the distant world. HUD, item, entity and map
    // textures keep their existing filtering so text and icons stay normal.
    return options != nullptr && options->mipmapping && (s == "/terrain.png" || s == "terrain.png");
}

void RenderEngine::uploadMipmaps(const std::vector<unsigned char>& base, int width, int height)
{
    int levels = 0;

    while (levels < kMipLevels && (width >> (levels + 1)) >= 1 && (height >> (levels + 1)) >= 1)
    {
        ++levels;
    }
    if (levels <= 0)
    {
        return;
    }

    // The levels past this one do not exist; without the cap a mipmapped
    // texture with an incomplete chain samples black at high LOD.
    glTexParameteri(3553, 33085, levels);

    std::vector<unsigned char> src = base;
    int srcWidth = width;
    int srcHeight = height;
    for (int level = 1; level <= levels; ++level)
    {
        int dstWidth = 0;
        int dstHeight = 0;
        std::vector<unsigned char> dst = downsampleRgba(src, srcWidth, srcHeight, dstWidth, dstHeight);
        imageData.clear();
        imageData.put(dst.data(), dst.size());
        imageData.position = 0;
        imageData.limit = dst.size();
        RevisionEngine::platform::glTexImage2D(3553, level, 6408, dstWidth, dstHeight, 0, 6408, 5121, imageData);
        src.swap(dst);
        srcWidth = dstWidth;
        srcHeight = dstHeight;
    }
}

void RenderEngine::uploadTileMipmaps(int x, int y, const unsigned char* tile)
{
    // A 16x16 block texture is one atlas cell. Its levels sit at the matching
    // (x >> level, y >> level) corner of each level per-tile update of the stitched atlas.
    std::vector<unsigned char> src(tile, tile + 16 * 16 * 4);
    bleedTransparentPixels(src, 16, 16);
    int srcWidth = 16;
    int srcHeight = 16;
    for (int level = 1; level <= kMipLevels; ++level)
    {
        int dstWidth = 0;
        int dstHeight = 0;
        std::vector<unsigned char> dst = downsampleRgba(src, srcWidth, srcHeight, dstWidth, dstHeight);
        imageData.clear();
        imageData.put(dst.data(), dst.size());
        imageData.position = 0;
        imageData.limit = dst.size();
        RevisionEngine::platform::glTexSubImage2D(3553, level, x >> level, y >> level, dstWidth, dstHeight, 6408, 5121, imageData);
        src.swap(dst);
        srcWidth = dstWidth;
        srcHeight = dstHeight;
    }
}

void RenderEngine::createTextureFromBytes(int ai[], int i, int j, int k)
{
    bindTexture(k);
    glTexParameteri(3553, 10241, 9728);
    glTexParameteri(3553, 10240, 9728);
    if (blurTexture)
    {
        glTexParameteri(3553, 10241, 9729);
        glTexParameteri(3553, 10240, 9729);
    }
    if (clampTexture)
    {
        // GLES 1.1 has no GL_CLAMP (10496); it only accepts
        // GL_CLAMP_TO_EDGE (33071). Using the desktop enum leaves the
        // default GL_REPEAT active on Android, which tiles clamped textures
        // such as misc/shadow.png into a visible grid.
        glTexParameteri(3553, 10242, 33071);
        glTexParameteri(3553, 10243, 33071);
    }
    else
    {
        glTexParameteri(3553, 10242, 10497);
        glTexParameteri(3553, 10243, 10497);
    }
    std::vector<unsigned char> abyte0(static_cast<std::size_t>(i * j * 4));
    for (int l = 0; l < i * j; l++)
    {
        int i1 = ai[l] >> 24 & 0xff;
        int j1 = ai[l] >> 16 & 0xff;
        int k1 = ai[l] >> 8 & 0xff;
        int l1 = ai[l] & 0xff;
        if (options != nullptr && options->anaglyph)
        {
            int i2 = (j1 * 30 + k1 * 59 + l1 * 11) / 100;
            int j2 = (j1 * 30 + k1 * 70) / 100;
            int k2 = (j1 * 30 + l1 * 70) / 100;
            j1 = i2;
            k1 = j2;
            l1 = k2;
        }
        abyte0[static_cast<std::size_t>(l * 4 + 0)] = static_cast<unsigned char>(j1);
        abyte0[static_cast<std::size_t>(l * 4 + 1)] = static_cast<unsigned char>(k1);
        abyte0[static_cast<std::size_t>(l * 4 + 2)] = static_cast<unsigned char>(l1);
        abyte0[static_cast<std::size_t>(l * 4 + 3)] = static_cast<unsigned char>(i1);
    }

    imageData.clear();
    imageData.put(abyte0.data(), abyte0.size());
    imageData.position = 0;
    imageData.limit = abyte0.size();
    RevisionEngine::platform::glTexSubImage2D(3553, 0, 0, 0, i, j, 6408, 5121, imageData);
}

void RenderEngine::deleteTexture(int i)
{
    // A deleted texture name can be reallocated by the driver; drop the
    // stale cache entry so the next bindTexture issues a real GL bind.
    if (i == boundTexture)
    {
        boundTexture = -1;
    }
    textureNameToImageMap.removeObject(i);
    singleIntBuffer.clear();
    singleIntBuffer.put(static_cast<unsigned int>(i));
    singleIntBuffer.flip();
    RevisionEngine::platform::glDeleteTextures(singleIntBuffer);
}

void RenderEngine::deleteTexture(const std::string& s)
{
    std::map<std::string, int>::iterator it = textureMap.find(s);
    if (it != textureMap.end())
    {
        deleteTexture(it->second);
        textureMap.erase(it);
    }
    textureContentsMap.erase(s);
}

void RenderEngine::registerTextureFX(TextureFX* texturefx)
{
    textureList.push_back(texturefx);
    // The first tick writes the effect image over the stock terrain/items tile.
    // With dynamic textures disabled those tiles have to stay untouched, so the
    // first upload waits until updateDynamicTextures runs (option turned on).
    if (options == nullptr || options->dynamicTextures)
    {
        texturefx->onTick();
    }
}

void RenderEngine::updateDynamicTextures()
{
    // Dynamic textures off: never upload an effect image, so the blocks keep
    // the stock terrain.png tiles. Animated textures off: the single frame
    // uploaded at registration stays on screen but is no longer advanced.
    if (options != nullptr && (!options->dynamicTextures || !options->animatedTextures))
    {
        return;
    }
    int i = -1;
    for (TextureFX* texturefx : textureList)
    {
        texturefx->anaglyphEnabled = options->anaglyph;
        texturefx->onTick();
        const bool mipmappedTile = texturefx->tileImage == 0 && options != nullptr && options->mipmapping;
        std::vector<unsigned char> tileData;
        const unsigned char* tilePixels = texturefx->imageData.data();
        if (mipmappedTile)
        {
            // Animated textures need the same level-0 edge colours as the
            // static atlas; the mip levels alone are not enough.
            tileData.assign(texturefx->imageData.begin(), texturefx->imageData.end());
            bleedTransparentPixels(tileData, 16, 16);
            tilePixels = tileData.data();
        }
        imageData.clear();
        imageData.put(tilePixels, texturefx->imageData.size());
        imageData.position = 0;
        imageData.limit = texturefx->imageData.size();
        if (texturefx->iconIndex != i)
        {
            texturefx->bindImage(this);
            i = texturefx->iconIndex;
        }
        for (int k = 0; k < texturefx->tileSize; k++)
        {
            for (int l = 0; l < texturefx->tileSize; l++)
            {
                RevisionEngine::platform::glTexSubImage2D(3553, 0, (texturefx->iconIndex % 16) * 16 + k * 16, (texturefx->iconIndex / 16) * 16 + l * 16, 16, 16, 6408, 5121, imageData);
            }
        }
        if (mipmappedTile)
        {
            // Animated blocks (water, lava, fire, portal) keep their distance
            // levels in step with the frame just written. This runs after the
            // level-0 pass because it reuses imageData.
            for (int k = 0; k < texturefx->tileSize; k++)
            {
                for (int l = 0; l < texturefx->tileSize; l++)
                {
                    uploadTileMipmaps((texturefx->iconIndex % 16) * 16 + k * 16, (texturefx->iconIndex / 16) * 16 + l * 16, tilePixels);
                }
            }
        }
    }
}

void RenderEngine::refreshTextures()
{
    TexturePackBase* texturepackbase = texturePack->selectedTexturePack;

    // The squared glint copy is derived from the texture pack, so drop it and
    // let the next glint draw rebuild it from the new pixels.
    blurredGlintTexture = -1;
    if (squaredGlintTexture >= 0)
    {
        deleteTexture(squaredGlintTexture);
        squaredGlintTexture = -1;
    }
    if (opaqueHotbarTexture >= 0)
    {
        deleteTexture(opaqueHotbarTexture);
        opaqueHotbarTexture = -1;
    }

    std::set<int>& keySet = textureNameToImageMap.getKeySet();
    for (int i : keySet)
    {
        std::shared_ptr<ImageData> bufferedimage = textureNameToImageMap.lookup(i);
        if (bufferedimage != nullptr)
        {
            setupTexture(bufferedimage, i);
        }
    }

    // The urlToImageDataMap download-texture pass is deferred with the rest
    // of the download path (ThreadDownloadImageData is not ported).

    for (const auto& entry : textureMap)
    {
        const std::string& s = entry.first;
        try
        {
            std::shared_ptr<ImageData> bufferedimage1;
            if (s.rfind("##", 0) == 0)
            {
                bufferedimage1 = unwrapImageByColumns(readTextureImage(texturepackbase->getResourceAsStream(s.substr(2))));
            }
            else if (s.rfind("%clamp%", 0) == 0)
            {
                clampTexture = true;
                bufferedimage1 = readTextureImage(texturepackbase->getResourceAsStream(s.substr(7)));
            }
            else if (s.rfind("%blur%", 0) == 0)
            {
                blurTexture = true;
                bufferedimage1 = readTextureImage(texturepackbase->getResourceAsStream(s.substr(6)));
            }
            else if (s.rfind("%blurclamp%", 0) == 0)
            {
                blurTexture = true;
                clampTexture = true;
                bufferedimage1 = readTextureImage(texturepackbase->getResourceAsStream(s.substr(11)));
            }
            else if (s.rfind("%file%", 0) == 0)
            {
                bufferedimage1 = readTextureImage(readFileBytes(s.substr(6)));
            }
            else
            {
                bufferedimage1 = readTextureImage(texturepackbase->getResourceAsStream(s));
            }
            int j = textureMap[s];
            if (bufferedimage1 != nullptr)
            {
                applyTexturePatches(s, bufferedimage1);
                setupTexture(bufferedimage1, j, shouldMipmapTexture(s));
            }
            blurTexture = false;
            clampTexture = false;
        }
        catch (...)
        {
            std::fprintf(stderr, "RenderEngine: failed to refresh texture %s\n", s.c_str());
        }
    }

    for (const auto& entry : textureContentsMap)
    {
        const std::string& s1 = entry.first;
        try
        {
            std::shared_ptr<ImageData> bufferedimage2;
            if (s1.rfind("##", 0) == 0)
            {
                bufferedimage2 = unwrapImageByColumns(readTextureImage(texturepackbase->getResourceAsStream(s1.substr(2))));
            }
            else if (s1.rfind("%clamp%", 0) == 0)
            {
                clampTexture = true;
                bufferedimage2 = readTextureImage(texturepackbase->getResourceAsStream(s1.substr(7)));
            }
            else if (s1.rfind("%blur%", 0) == 0)
            {
                blurTexture = true;
                bufferedimage2 = readTextureImage(texturepackbase->getResourceAsStream(s1.substr(6)));
            }
            else
            {
                bufferedimage2 = readTextureImage(texturepackbase->getResourceAsStream(s1));
            }
            if (bufferedimage2 != nullptr)
            {
                applyTexturePatches(s1, bufferedimage2);
                getImageContents(bufferedimage2, textureContentsMap[s1]);
            }
            blurTexture = false;
            clampTexture = false;
        }
        catch (...)
        {
            std::fprintf(stderr, "RenderEngine: failed to refresh texture contents %s\n", s1.c_str());
        }
    }

    blurredGlintTexture = getTexture("%blur%/misc/glint.png");
    if (!RevisionEngine::platform::glbGetCapabilities().blendSrcColor)
    {
        getSquaredGlintTexture();
    }
    getOpaqueHotbarTexture();
}

std::shared_ptr<ImageData> RenderEngine::readTextureImage(const std::shared_ptr<std::vector<unsigned char>>& inputstream)
{
    if (inputstream == nullptr)
    {
        return nullptr;
    }
    return ImageData::load(inputstream->data(), inputstream->size());
}

void RenderEngine::applyTexturePatches(const std::string& s, const std::shared_ptr<ImageData>& image) const
{
    if (image == nullptr || image == missingTextureImage)
    {
        return;
    }

    // Beta uses its own pig and cow skins. They live beside the terrain
    // patches so they can be swapped without touching the base texture pack.
    if (options != nullptr)
    {
        const bool betaPipeline = options->renderPipeline == 1;
        const bool betaCowTerrain = betaPipeline || options->terrainStyle == 1;
        std::string path = s;
        while (!path.empty() && (path.front() == '/' || path.front() == '\\'))
        {
            path.erase(path.begin());
        }
        const char* patchFile = nullptr;
        if (betaPipeline && path == "mob/pig.png")
        {
            patchFile = "pig.png";
        }
        else if (betaCowTerrain && path == "mob/cow.png")
        {
            patchFile = "cow.png";
        }
        if (patchFile != nullptr)
        {
            const std::shared_ptr<std::vector<unsigned char>> bytes = TexturePackBase::readResource(std::string("/patches/") + patchFile);
            const std::shared_ptr<ImageData> patch = bytes != nullptr ? ImageData::load(bytes->data(), bytes->size()) : nullptr;
            if (patch != nullptr && patch->width == image->width && patch->height == image->height)
            {
                image->argb = patch->argb;
                return;
            }
            std::fprintf(stderr, "RenderEngine: beta texture patch /patches/%s is missing or has the wrong size\n", patchFile);
        }
    }

    PatchManager::instance().apply(*image, s, options != nullptr ? options->terrainStyle : 0);
}

std::shared_ptr<ImageData> RenderEngine::loadTextureImage(const std::string& s)
{
    std::shared_ptr<ImageData> image;
    if (s.rfind("%file%", 0) == 0)
    {
        image = readTextureImage(readFileBytes(s.substr(6)));
    }
    else
    {
        TexturePackBase* texturepackbase = texturePack->selectedTexturePack;
        image = readTextureImage(texturepackbase->getResourceAsStream(s));
    }
    applyTexturePatches(s, image);
    return image;
}

void RenderEngine::bindTexture(int i)
{
    if (i < 0)
    {
        return;
    }
    if (i != boundTexture)
    {
        glBindTexture(3553, i);
        boundTexture = i;
    }
}

void RenderEngine::resetBoundTexture()
{
    // Java: invalidates the cache after a raw glBindTexture of a texture the
    // engine does not own (lightmap, framebuffers, skins, maps).
    boundTexture = -1;
}

void RenderEngine::setBoundTextureFilter(bool nearest)
{
    // 9728 = GL_NEAREST, 9729 = GL_LINEAR, 10241/10240 = MIN/MAG filter.
    const int filter = nearest ? 9728 : 9729;
    glTexParameteri(3553, 10241, filter);
    glTexParameteri(3553, 10240, filter);
}

int RenderEngine::getSquaredGlintTexture()
{
    if (squaredGlintTexture >= 0)
    {
        return squaredGlintTexture;
    }
    // The glint is requested from inside item rendering. Never recurse into a
    // second build or try to allocate another 256 KB buffer while one is live.
    if (squaredGlintBuilding || texturePack == nullptr || texturePack->selectedTexturePack == nullptr)
    {
        return -1;
    }

    struct BuildGuard
    {
        bool& flag;
        ~BuildGuard() { flag = false; }
    } guard{squaredGlintBuilding};
    squaredGlintBuilding = true;

    try
    {
        // Same pixels and filtering as getTexture("%blur%/misc/glint.png"): the
        // %blur% prefix selects the blurred, clamped, linearly filtered variant.
        std::shared_ptr<ImageData> bufferedimage;
        blurTexture = true;
        clampTexture = true;
        bufferedimage = readTextureImage(texturePack->selectedTexturePack->getResourceAsStream("/misc/glint.png"));
        blurTexture = false;
        clampTexture = false;
        if (bufferedimage == nullptr || bufferedimage->width <= 0 || bufferedimage->height <= 0)
        {
            bufferedimage = missingTextureImage;
        }
        applyTexturePatches("%blur%/misc/glint.png", bufferedimage);

        const int width = bufferedimage->width;
        const int height = bufferedimage->height;
        const std::size_t pixelCount = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
        // imageData is the engine's shared 16 MiB upload buffer. A texture pack
        // with an enormous glint.png must fall back to the normal glint rather
        // than overflow the buffer or freeze the first frame after loading.
        if (pixelCount == 0 || pixelCount > static_cast<std::size_t>(imageData.capacity) / 4)
        {
            return -1;
        }

        singleIntBuffer.clear();
        GLAllocation::generateTextureNames(singleIntBuffer);
        const int texture = singleIntBuffer.get(0);
        bindTexture(texture);
        glTexParameteri(3553, 10241, 9729);
        glTexParameteri(3553, 10240, 9729);
        glTexParameteri(3553, 10242, 33071);
        glTexParameteri(3553, 10243, 33071);

        std::vector<int> pixels(pixelCount);
        bufferedimage->getRGB(pixels.data());
        std::vector<unsigned char> abyte0(pixelCount * 4);
        for (std::size_t i = 0; i < pixelCount; i++)
        {
            const int argb = pixels[i];
            const int a = argb >> 24 & 0xff;
            const int r = argb >> 16 & 0xff;
            const int g = argb >> 8 & 0xff;
            const int b = argb & 0xff;
            abyte0[i * 4 + 0] = static_cast<unsigned char>((r * r) / 255);
            abyte0[i * 4 + 1] = static_cast<unsigned char>((g * g) / 255);
            abyte0[i * 4 + 2] = static_cast<unsigned char>((b * b) / 255);
            abyte0[i * 4 + 3] = static_cast<unsigned char>(a);
        }

        imageData.clear();
        imageData.put(abyte0.data(), abyte0.size());
        imageData.position = 0;
        imageData.limit = abyte0.size();
        RevisionEngine::platform::glTexImage2D(3553, 0, 6408, width, height, 0, 6408, 5121, imageData);
        squaredGlintTexture = texture;
        return texture;
    }
    catch (const std::exception& exception)
    {
        std::fprintf(stderr, "RenderEngine: squared glint texture failed: %s\n", exception.what());
        return -1;
    }
}

int RenderEngine::getOpaqueHotbarTexture()
{
    if (opaqueHotbarTexture >= 0)
    {
        return opaqueHotbarTexture;
    }
    if (texturePack == nullptr || texturePack->selectedTexturePack == nullptr)
    {
        return -1;
    }

    try
    {
        std::shared_ptr<ImageData> image = loadTextureImage("/gui/gui.png");
        if (image == nullptr || image == missingTextureImage || image->width <= 0 || image->height <= 0)
        {
            return -1;
        }

        std::vector<int> pixels(static_cast<std::size_t>(image->width * image->height));
        image->getRGB(pixels.data());
        std::shared_ptr<ImageData> opaque = ImageData::create(image->width, image->height);
        // The hotbar body is baked at 186-255 alpha.
        for (std::size_t i = 0; i < pixels.size(); i++)
        {
            const int argb = pixels[i];
            const int alpha = argb >> 24 & 0xff;
            if (alpha <= 0)
            {
                opaque->argb[i] = 0;
                continue;
            }
            const int raised = std::min(255, alpha * 255 / 186);
            opaque->argb[i] = (raised << 24) | (argb & 0x00ffffff);
        }

        singleIntBuffer.clear();
        GLAllocation::generateTextureNames(singleIntBuffer);
        const int texture = singleIntBuffer.get(0);
        setupTexture(opaque, texture);
        opaqueHotbarTexture = texture;
        return texture;
    }
    catch (const std::exception& exception)
    {
        std::fprintf(stderr, "RenderEngine: opaque hotbar texture failed: %s\n", exception.what());
        return -1;
    }
}

bool RenderEngine::bindEnchantmentGlint(float& red, float& green, float& blue, bool squareTexture)
{
    if (RevisionEngine::platform::glbGetCapabilities().blendSrcColor)
    {
        bindTexture(getBlurredGlintTexture());
        return false;
    }

    if (squareTexture)
    {
        const int squared = getSquaredGlintTexture();
        if (squared >= 0)
        {
            bindTexture(squared);
            red *= red;
            green *= green;
            blue *= blue;
            return true;
        }
    }

    bindTexture(getBlurredGlintTexture());
    red *= red;
    green *= green;
    blue *= blue;
    return true;
}

int RenderEngine::getBlurredGlintTexture()
{
    if (blurredGlintTexture < 0)
    {
        blurredGlintTexture = getTexture("%blur%/misc/glint.png");
    }
    return blurredGlintTexture;
}

} // namespace RevisionEngine
