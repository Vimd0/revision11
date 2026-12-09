#pragma once

#include "platform/GLTypes.h"
#include "util/ImageData.h"
#include "util/collections/IntHashMap.h"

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

// Loads and binds textures, keeps their contents, and drives the animated texture effects.
class RenderEngine
{
public:
    bool clampTexture;
    bool blurTexture;
    int boundTexture; // Java: tracks the texture currently on unit 0

    RenderEngine(TexturePackList* texturepacklist, util::GameSettings* gamesettings);

    // Cached ARGB contents of a texture, like the int[] Java gives to the
    // colorizers. refreshTextures writes back into the same array.
    const std::vector<int>& getTextureContents(const std::string& s);

    int getTexture(const std::string& s);
    std::shared_ptr<ImageData> loadTextureImage(const std::string& s);
    int allocateAndSetupTexture(const std::shared_ptr<ImageData>& bufferedimage);
    void setupTexture(const std::shared_ptr<ImageData>& bufferedimage, int i, bool mipmap = false);
    void createTextureFromBytes(int ai[], int i, int j, int k);
    void deleteTexture(int i);
    void deleteTexture(const std::string& s);

    void registerTextureFX(TextureFX* texturefx);
    void updateDynamicTextures();
    void refreshTextures();
    void bindTexture(int i);
    void resetBoundTexture();
    void setBoundTextureFilter(bool nearest);

    bool bindEnchantmentGlint(float& red, float& green, float& blue, bool squareTexture = true);

    int getOpaqueHotbarTexture();

private:
    RenderEngine(const RenderEngine&) = delete;
    RenderEngine& operator=(const RenderEngine&) = delete;

    std::vector<int> getImageContentsAndAllocate(const std::shared_ptr<ImageData>& bufferedimage);
    void getImageContents(const std::shared_ptr<ImageData>& bufferedimage, std::vector<int>& ai);
    std::shared_ptr<ImageData> unwrapImageByColumns(const std::shared_ptr<ImageData>& bufferedimage);
    std::shared_ptr<ImageData> readTextureImage(const std::shared_ptr<std::vector<unsigned char>>& inputstream);
    void applyTexturePatches(const std::string& s, const std::shared_ptr<ImageData>& image) const;
    bool shouldMipmapTexture(const std::string& s) const;
    void uploadMipmaps(const std::vector<unsigned char>& base, int width, int height);
    void uploadTileMipmaps(int x, int y, const unsigned char* tile);
    int getSquaredGlintTexture();
    int getBlurredGlintTexture();

    std::map<std::string, int> textureMap;
    std::map<std::string, std::vector<int>> textureContentsMap;
    IntHashMap<std::shared_ptr<ImageData>> textureNameToImageMap;
    RevisionEngine::platform::GLIntBuffer singleIntBuffer;
    RevisionEngine::platform::GLByteBuffer imageData;
    std::vector<TextureFX*> textureList;
    util::GameSettings* options;
    TexturePackList* texturePack;
    std::shared_ptr<ImageData> missingTextureImage;
    int blurredGlintTexture;
    int squaredGlintTexture;
    bool squaredGlintBuilding;
    int opaqueHotbarTexture;
};

} // namespace RevisionEngine

