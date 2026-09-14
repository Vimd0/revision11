#include "common/ImageData.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

namespace RevisionEngine
{

std::shared_ptr<ImageData> ImageData::load(const unsigned char* data, std::size_t length)
{
    int w = 0;
    int h = 0;
    int comp = 0;
    unsigned char* pixels = stbi_load_from_memory(data, static_cast<int>(length), &w, &h, &comp, 4);
    if (pixels == nullptr)
    {
        return nullptr;
    }
    std::shared_ptr<ImageData> image = ImageData::create(w, h);
    for (int i = 0; i < w * h; i++)
    {
        unsigned char r = pixels[i * 4 + 0];
        unsigned char g = pixels[i * 4 + 1];
        unsigned char b = pixels[i * 4 + 2];
        unsigned char a = pixels[i * 4 + 3];
        image->argb[static_cast<std::size_t>(i)] = (a << 24) | (r << 16) | (g << 8) | b;
    }
    stbi_image_free(pixels);
    return image;
}

void ImageData::getRGB(int* out) const
{
    getRGB(0, 0, width, height, out, 0, width);
}

void ImageData::getRGB(int x, int y, int w, int h, int* out, int offset, int scansize) const
{
    for (int j = 0; j < h; j++)
    {
        for (int i = 0; i < w; i++)
        {
            const int sx = x + i;
            const int sy = y + j;
            out[offset + j * scansize + i] = (sx >= 0 && sx < width && sy >= 0 && sy < height)
                ? argb[static_cast<std::size_t>(sy) * static_cast<std::size_t>(width) + static_cast<std::size_t>(sx)]
                : 0;
        }
    }
}

void ImageData::drawImage(const ImageData& src, int dx, int dy)
{
    for (int j = 0; j < src.height; j++)
    {
        for (int i = 0; i < src.width; i++)
        {
            const int tx = dx + i;
            const int ty = dy + j;
            if (tx < 0 || tx >= width || ty < 0 || ty >= height)
            {
                continue;
            }
            const int srcPixel = src.argb[static_cast<std::size_t>(j) * static_cast<std::size_t>(src.width) + static_cast<std::size_t>(i)];
            const int alpha = (srcPixel >> 24) & 0xff;
            const int dstPixel = argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(width) + static_cast<std::size_t>(tx)];
            const int dstAlpha = (dstPixel >> 24) & 0xff;
            const int outAlpha = alpha + (dstAlpha * (255 - alpha)) / 255;
            if (outAlpha == 0)
            {
                argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(width) + static_cast<std::size_t>(tx)] = 0;
                continue;
            }
            const int outRed = (srcPixel >> 16 & 0xff) * alpha / 255 + (dstPixel >> 16 & 0xff) * dstAlpha * (255 - alpha) / (255 * 255);
            const int outGreen = (srcPixel >> 8 & 0xff) * alpha / 255 + (dstPixel >> 8 & 0xff) * dstAlpha * (255 - alpha) / (255 * 255);
            const int outBlue = (srcPixel & 0xff) * alpha / 255 + (dstPixel & 0xff) * dstAlpha * (255 - alpha) / (255 * 255);
            argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(width) + static_cast<std::size_t>(tx)] = (outAlpha << 24) | (outRed << 16) | (outGreen << 8) | outBlue;
        }
    }
}

void ImageData::fillRect(int x, int y, int w, int h, int color)
{
    for (int j = 0; j < h; j++)
    {
        for (int i = 0; i < w; i++)
        {
            const int tx = x + i;
            const int ty = y + j;
            if (tx < 0 || tx >= width || ty < 0 || ty >= height)
            {
                continue;
            }
            argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(width) + static_cast<std::size_t>(tx)] = color;
        }
    }
}

} // namespace RevisionEngine
