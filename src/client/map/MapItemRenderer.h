#pragma once

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class EntityPlayer;
class FontRenderer;
class MapData;
class RenderEngine;
class World;

// Draws held maps and their decorations.
class MapItemRenderer
{
public:
    MapItemRenderer(FontRenderer* fontrenderer, util::GameSettings* gamesettings, RenderEngine* renderengine);

    void renderMap(EntityPlayer* entityplayer, RenderEngine* renderengine, MapData* mapdata, World* world);

private:
    MapItemRenderer(const MapItemRenderer&) = delete;
    MapItemRenderer& operator=(const MapItemRenderer&) = delete;

    int intArray[16384];
    int bufferedImage;
    int ditherTexture;
    util::GameSettings* gameSettings;
    FontRenderer* fontRenderer;
};

} // namespace RevisionEngine

