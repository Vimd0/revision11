#pragma once

#include <array>

namespace RevisionEngine
{

class RenderEngine;

class TextureFX
{
public:
    std::array<unsigned char, 1024> imageData;
    int iconIndex;
    bool anaglyphEnabled;
    int textureId;
    int tileSize;
    int tileImage;

    TextureFX(int i);
    virtual ~TextureFX() = default;

    TextureFX(const TextureFX&) = delete;
    TextureFX& operator=(const TextureFX&) = delete;

    virtual void onTick();

    void bindImage(RenderEngine* renderengine);
};

} // namespace RevisionEngine
