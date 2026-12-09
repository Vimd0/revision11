#pragma once

namespace RevisionEngine
{

// Converts between millimetres and pixels for UI scaling.
class PixelCalc
{
public:
    explicit PixelCalc(float pixelsPerMillimeter = 1.0f)
    {
        setPixelsPerMillimeter(pixelsPerMillimeter);
    }

    float millimetersToPixels(float millimeters) const
    {
        return millimeters * pixelsPerMillimeter;
    }

    float pixelsToMillimeters(float pixels) const
    {
        return pixels * millimetersPerPixel;
    }

    void setPixelsPerMillimeter(float value)
    {
        pixelsPerMillimeter = value;
        millimetersPerPixel = 1.0f / value;
    }

private:
    float pixelsPerMillimeter;
    float millimetersPerPixel;
};

} // namespace RevisionEngine
