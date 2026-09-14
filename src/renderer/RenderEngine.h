#pragma once

#include "platform/GLTypes.h"
#include "common/ImageData.h"
#include "common/IntHashMap.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class TextureFX;
class TexturePackList;

// java RenderEngine: owns the GL texture name cache, the terrain/items
// spritesheet uploads and the dynamic (animated) tile FX list. BufferedImage
// is replaced by ImageData and ImageIO by stb_image.
// Deferred from the Java source (documented, not stubbed): the
// download-texture path (getTextureForDownloadableImage/obtainImageData/
// releaseImageData and urlToImageDataMap) depends on ThreadDownloadImageData
// only for player skins / cape URLs.
class RenderEngine
{
public:
    static bool useMipmaps;

    bool clampTexture;
    bool blurTexture;

    RenderEngine(TexturePackList* texturepacklist, util::GameSettings* gamesettings);

    // getTextureContents(String): the cached ARGB contents (like the int[]
    // the Java version hands to the colorizers). Returns a reference into the
    // cache; refreshTextures writes back into the same array.
    const std::vector<int>& getTextureContents(const std::string& s);

    int getTexture(const std::string& s);
    int allocateAndSetupTexture(const std::shared_ptr<ImageData>& bufferedimage);
    void setupTexture(const std::shared_ptr<ImageData>& bufferedimage, int i);
    void createTextureFromBytes(int ai[], int i, int j, int k);
    void deleteTexture(int i);

    void registerTextureFX(TextureFX* texturefx);
    void updateDynamicTextures();
    void refreshTextures();
    void bindTexture(int i);

private:
    RenderEngine(const RenderEngine&) = delete;
    RenderEngine& operator=(const RenderEngine&) = delete;

    std::vector<int> getImageContentsAndAllocate(const std::shared_ptr<ImageData>& bufferedimage);
    void getImageContents(const std::shared_ptr<ImageData>& bufferedimage, std::vector<int>& ai);
    std::shared_ptr<ImageData> unwrapImageByColumns(const std::shared_ptr<ImageData>& bufferedimage);
    std::shared_ptr<ImageData> readTextureImage(const std::shared_ptr<std::vector<unsigned char>>& inputstream);
    int alphaBlend(int i, int j);

    std::map<std::string, int> textureMap;
    std::map<std::string, std::vector<int>> textureContentsMap;
    IntHashMap<std::shared_ptr<ImageData>> textureNameToImageMap;
    RevisionEngine::platform::GLIntBuffer singleIntBuffer;
    RevisionEngine::platform::GLByteBuffer imageData;
    std::vector<TextureFX*> textureList;
    util::GameSettings* options;
    TexturePackList* texturePack;
    std::shared_ptr<ImageData> missingTextureImage;
};

} // namespace RevisionEngine

