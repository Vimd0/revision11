#pragma once

#include <cstddef>
#include <memory>
#include <vector>

namespace RevisionEngine
{

// Replacement for java.awt.image.BufferedImage.TYPE_INT_ARGB in the render
// foundation: a width/height plus a flat array of 0xAARRGGBB pixels
// (native-endian ints, exactly what BufferedImage.getRGB() produces).
// PNG decoding uses stb_image (external/include/stb) instead of
// javax.imageio.ImageIO; Graphics2D drawing (the "missingtex" label and the
// icon-sheet column unwrap) is reduced to raw pixel operations, documented
// where it diverges from the Java source.
class ImageData
{
public:
    int width;
    int height;
    std::vector<int> argb;

    ImageData(int w, int h) : width(w), height(h), argb(static_cast<std::size_t>(w * h), 0)
    {
    }

    // new BufferedImage(width, height, TYPE_INT_ARGB): zero-filled image.
    static std::shared_ptr<ImageData> create(int w, int h)
    {
        return std::make_shared<ImageData>(w, h);
    }

    // ImageIO.read() equivalent: decodes a PNG/JPEG/... from memory into an
    // ARGB image. Returns nullptr when the data cannot be decoded, matching
    // ImageIO returning null / throwing for undecodable input.
    static std::shared_ptr<ImageData> load(const unsigned char* data, std::size_t length);

    // BufferedImage.getRGB(0, 0, w, h, out, 0, w): copies the full pixel
    // array into out (must hold width * height ints).
    void getRGB(int* out) const;

    // BufferedImage.getRGB(x, y, w, h, out, offset, scansize).
    void getRGB(int x, int y, int w, int h, int* out, int offset, int scansize) const;

    // Graphics2D.drawImage(src, dx, dy, null): copies the source image with
    // its top-left corner at (dx, dy), clipping to this image's bounds.
    void drawImage(const ImageData& src, int dx, int dy);

    // Graphics2D.fillRect(x, y, w, h): paints the rectangle solid ARGB color.
    void fillRect(int x, int y, int w, int h, int color);
};

} // namespace RevisionEngine
