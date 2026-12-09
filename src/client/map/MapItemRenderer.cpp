#include "client/map/MapItemRenderer.h"

#include <cmath>
#include <cstdio>

#include "platform/GL.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/gui/FontRenderer.h"
#include "util/ImageData.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockBed.h"
#include "world/level/material/MapColor.h"
#include "world/level/EnumWorldSize.h"
#include "client/map/MapCoord.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "client/map/MapData.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

MapItemRenderer::MapItemRenderer(FontRenderer* fontrenderer, util::GameSettings* gamesettings, RenderEngine* renderengine)
{
    gameSettings = gamesettings;
    fontRenderer = fontrenderer;
    bufferedImage = renderengine->allocateAndSetupTexture(ImageData::create(128, 128));
    ditherTexture = renderengine->allocateAndSetupTexture(ImageData::create(128, 128));
    for (int i = 0; i < 16384; i++)
    {
        intArray[i] = ((((i + i / 128) & 1) * 8 + 16) << 24);
    }
    renderengine->createTextureFromBytes(intArray, 128, 128, ditherTexture);
    for (int i = 0; i < 16384; i++)
    {
        intArray[i] = 0;
    }
}

void MapItemRenderer::renderMap(EntityPlayer* entityplayer, RenderEngine* renderengine, MapData* mapdata, World* world)
{
    for (int i = 0; i < 16384; i++)
    {
        std::int8_t byte0 = mapdata->colors[i];
        if (byte0 / 4 == 0)
        {
            // Air and unexplored/outside-world texels use console faint black dither.
            intArray[i] = ((((i + i / 128) & 1) * 8 + 16) << 24);
            continue;
        }
        int l = MapColor::mapColorArray[byte0 / 4]->colorValue;
        int i1 = byte0 & 3;
        int c = 0xDC;
        if (i1 == 2)
        {
            c = 0xFF;
        }
        if (i1 == 0)
        {
            c = 0xB4;
        }
        int j1 = ((l >> 16 & 0xff) * c) / 255;
        int k1 = ((l >> 8 & 0xff) * c) / 255;
        int l1 = ((l & 0xff) * c) / 255;
        if (gameSettings->anaglyph)
        {
            int i2 = (j1 * 30 + k1 * 59 + l1 * 11) / 100;
            int j2 = (j1 * 30 + k1 * 70) / 100;
            int k2 = (j1 * 30 + l1 * 70) / 100;
            j1 = i2;
            k1 = j2;
            l1 = k2;
        }
        intArray[i] = 0xff000000 | j1 << 16 | k1 << 8 | l1;
    }

    renderengine->createTextureFromBytes(intArray, 128, 128, bufferedImage);
    int j = 0;
    int k = 0;
    Tessellator& tessellator = Tessellator::instance;
    float f = 0.0f;
    // Console draws the parchment map base underneath the map texture.
    renderengine->bindTexture(renderengine->getTexture("/misc/mapbg.png"));
    glNormal3f(0.0f, 0.0f, -1.0f);
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(0.0f - 7.0f, 128.0f + 7.0f, 0.0, 0.0f, 1.0f);
    tessellator.addVertexWithUV(128.0f + 7.0f, 128.0f + 7.0f, 0.0, 1.0f, 1.0f);
    tessellator.addVertexWithUV(128.0f + 7.0f, 0.0f - 7.0f, 0.0, 1.0f, 0.0f);
    tessellator.addVertexWithUV(0.0f - 7.0f, 0.0f - 7.0f, 0.0, 0.0f, 0.0f);
    tessellator.draw();
    // Console maps draw their 864-block world across 108 of the 128 texels
    // (scale 3 = 8 blocks per pixel), leaving a 10 px parchment frame.
    // Pocket never had this, but maps store their smaller world in the whole texture,
    // so those texels are drawn at the console frame size instead of stretching over the entire item.
    // That keeps the same world-to-parchment framing as a console map.
    float mapMin = 0.0f;
    float mapMax = 128.0f;
    float u0 = 0.0f;
    float v0 = 0.0f;
    float u1 = 1.0f;
    float v1 = 1.0f;
    const bool pocket = world != nullptr && world->isFiniteWorld() && world->getWorldInfo() != nullptr && world->getWorldInfo()->getWorldSize() == EnumWorldSize::POCKET;
    if (pocket)
    {
        constexpr float consoleWorldPixels = static_cast<float>(CONSOLE_WORLD_CHUNKS * 16) / 8.0f;
        constexpr float frameMin = (128.0f - consoleWorldPixels) * 0.5f;
        constexpr float frameMax = 128.0f - frameMin;
        mapMin = frameMin;
        mapMax = frameMax;
        const int mapScale = mapdata->scale < 0 ? 0 : (mapdata->scale > 4 ? 4 : mapdata->scale);
        const float worldPixels = static_cast<float>(world->getWorldSizeBlocks()) / static_cast<float>(1 << mapScale);
        if (worldPixels > 0.0f && worldPixels < 128.0f)
        {
            const float inset = (128.0f - worldPixels) * 0.5f;
            u0 = inset / 128.0f;
            v0 = u0;
            u1 = (128.0f - inset) / 128.0f;
            v1 = u1;
        }
    }
    const float mapSpan = mapMax - mapMin;
    const float worldSpan = (u1 - u0) * 128.0f;
    const float mapPixelScale = worldSpan > 0.0f ? mapSpan / worldSpan : 1.0f;
    if (pocket)
    {
        // The drawn world quad leaves a parchment ring around it, while a
        // console map fills that ring with outside-world dither. Draw the same
        // translucent dither around the world area so the framing matches.
        renderengine->bindTexture(ditherTexture);
        glEnable(3042);
        glBlendFunc(1, 771);
        glDisable(3008);
        const float frameMinUv = mapMin / 128.0f;
        const float frameMaxUv = mapMax / 128.0f;
        tessellator.startDrawingQuads();
        // Top and bottom bands span the full item width.
        tessellator.addVertexWithUV(0.0f, mapMin, -0.005f, 0.0f, frameMinUv);
        tessellator.addVertexWithUV(128.0f, mapMin, -0.005f, 1.0f, frameMinUv);
        tessellator.addVertexWithUV(128.0f, 0.0f, -0.005f, 1.0f, 0.0f);
        tessellator.addVertexWithUV(0.0f, 0.0f, -0.005f, 0.0f, 0.0f);
        tessellator.addVertexWithUV(0.0f, 128.0f, -0.005f, 0.0f, 1.0f);
        tessellator.addVertexWithUV(128.0f, 128.0f, -0.005f, 1.0f, 1.0f);
        tessellator.addVertexWithUV(128.0f, mapMax, -0.005f, 1.0f, frameMaxUv);
        tessellator.addVertexWithUV(0.0f, mapMax, -0.005f, 0.0f, frameMaxUv);
        // Left and right bands fill the gap between the two bands.
        tessellator.addVertexWithUV(0.0f, mapMax, -0.005f, 0.0f, frameMaxUv);
        tessellator.addVertexWithUV(mapMin, mapMax, -0.005f, frameMinUv, frameMaxUv);
        tessellator.addVertexWithUV(mapMin, mapMin, -0.005f, frameMinUv, frameMinUv);
        tessellator.addVertexWithUV(0.0f, mapMin, -0.005f, 0.0f, frameMinUv);
        tessellator.addVertexWithUV(mapMax, mapMax, -0.005f, frameMaxUv, frameMaxUv);
        tessellator.addVertexWithUV(128.0f, mapMax, -0.005f, 1.0f, frameMaxUv);
        tessellator.addVertexWithUV(128.0f, mapMin, -0.005f, 1.0f, frameMinUv);
        tessellator.addVertexWithUV(mapMax, mapMin, -0.005f, frameMaxUv, frameMinUv);
        tessellator.draw();
        glEnable(3008);
        glDisable(3042);
        renderengine->resetBoundTexture();
    }
    renderengine->bindTexture(bufferedImage);
    renderengine->resetBoundTexture();
    glEnable(3042);
    glBlendFunc(1, 771);
    glDisable(3008);
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV((float)j + mapMin + f, (float)k + mapMax - f, -0.0099999997764825821, u0, v1);
    tessellator.addVertexWithUV((float)j + mapMax - f, (float)k + mapMax - f, -0.0099999997764825821, u1, v1);
    tessellator.addVertexWithUV((float)j + mapMax - f, (float)k + mapMin + f, -0.0099999997764825821, u1, v0);
    tessellator.addVertexWithUV((float)j + mapMin + f, (float)k + mapMin + f, -0.0099999997764825821, u0, v0);
    tessellator.draw();
    glEnable(3008);
    glDisable(3042);
    renderengine->bindTexture(renderengine->getTexture("/misc/mapicons.png"));
    auto drawMapIcon = [&](int iconIndex, float iconX, float iconY, float rotationDegrees)
    {
        glPushMatrix();
        glTranslatef((float)j + iconX, (float)k + iconY, -0.02f);
        glRotatef(rotationDegrees, 0.0f, 0.0f, 1.0f);
        glScalef(4.0f, 4.0f, 3.0f);
        glTranslatef(-0.125f, 0.125f, 0.0f);
        float f1 = (float)(iconIndex % 4 + 0) / 4.0f;
        float f2 = (float)(iconIndex / 4 + 0) / 4.0f;
        float f3 = (float)(iconIndex % 4 + 1) / 4.0f;
        float f4 = (float)(iconIndex / 4 + 1) / 4.0f;
        tessellator.startDrawingQuads();
        tessellator.addVertexWithUV(-1.0, 1.0, 0.0, f1, f2);
        tessellator.addVertexWithUV(1.0, 1.0, 0.0, f3, f2);
        tessellator.addVertexWithUV(1.0, -1.0, 0.0, f3, f4);
        tessellator.addVertexWithUV(-1.0, -1.0, 0.0, f1, f4);
        tessellator.draw();
        glPopMatrix();
    };
    for (std::size_t idx = 0; idx < mapdata->playersVisibleOnMap.size(); ++idx)
    {
        MapCoord* mapcoord = mapdata->playersVisibleOnMap[idx];
        const float iconX = mapMin + (64.0f + static_cast<float>(mapcoord->field_28216_b) / 2.0f - u0 * 128.0f) * mapPixelScale;
        const float iconY = mapMin + (64.0f + static_cast<float>(mapcoord->field_28220_c) / 2.0f - v0 * 128.0f) * mapPixelScale;
        drawMapIcon(mapcoord->field_28217_a, iconX, iconY, (float)(mapcoord->field_28219_d * 360) / 16.0f);
    }

    if (gameSettings != nullptr && gameSettings->extraMapIcons && entityplayer != nullptr)
    {
        constexpr int MapIconBed = 1 * 4 + 2;
        constexpr int MapIconDeath = 1 * 4 + 0;
        auto drawWorldIcon = [&](int iconIndex, int worldX, int worldZ)
        {
            const float f = (static_cast<float>(worldX) - static_cast<float>(mapdata->xCenter)) / static_cast<float>(1 << mapdata->scale);
            const float f1 = (static_cast<float>(worldZ) - static_cast<float>(mapdata->zCenter)) / static_cast<float>(1 << mapdata->scale);
            if (f < -63.0f || f1 < -63.0f || f > 63.0f || f1 > 63.0f)
            {
                return;
            }
            const float iconX = mapMin + (64.0f + f - u0 * 128.0f) * mapPixelScale;
            const float iconY = mapMin + (64.0f + f1 - v0 * 128.0f) * mapPixelScale;
            drawMapIcon(iconIndex, iconX, iconY, 0.0f);
        };

        auto bedSpawnIsIntact = [&](ChunkCoordinates* spawn)
        {
            if (spawn == nullptr || world == nullptr)
            {
                return false;
            }
            if (world->getBlockId(spawn->posX, spawn->posY, spawn->posZ) != Block::bed->blockID)
            {
                return false;
            }
            const int bedMetadata = world->getBlockMetadata(spawn->posX, spawn->posY, spawn->posZ);
            const int direction = BlockBed::getDirectionFromMetadata(bedMetadata);
            const int offsetX = BlockBed::headBlockToFootBlockMap[direction][0];
            const int offsetZ = BlockBed::headBlockToFootBlockMap[direction][1];
            auto sameFacingBed = [&](int dx, int dz)
            {
                const int x = spawn->posX + dx;
                const int z = spawn->posZ + dz;
                return world->getBlockId(x, spawn->posY, z) == Block::bed->blockID && BlockBed::getDirectionFromMetadata(world->getBlockMetadata(x, spawn->posY, z)) == direction;
            };
            // The spawn coordinate can be either the head or the foot, so look
            // for the partner on both sides along the bed's axis.
            return sameFacingBed(offsetX, offsetZ) || sameFacingBed(-offsetX, -offsetZ);
        };

        ChunkCoordinates* spawn = entityplayer->getPlayerSpawnCoordinate();
        if (spawn != nullptr && mapdata->dimension == 0 && bedSpawnIsIntact(spawn))
        {
            drawWorldIcon(MapIconBed, spawn->posX, spawn->posZ);
        }
        if (entityplayer->hasDeathPoint && mapdata->dimension == entityplayer->deathPointDimension &&
            world != nullptr && world->getWorldTime() - entityplayer->deathPointTime < 6000)
        {
            drawWorldIcon(MapIconDeath, entityplayer->deathPointX, entityplayer->deathPointZ);
        }
    }

    // Top-left label: infinite maps keep the original saved map name,
    // while console and pocket maps show the player's position.
    const bool finite = world != nullptr && world->isFiniteWorld() && world->getWorldInfo() != nullptr;
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.04f);
    glScalef(1.0f, 1.0f, 1.0f);
    if (finite)
    {
        if (entityplayer != nullptr)
        {
            char playerPosText[64];
            std::snprintf(playerPosText, sizeof(playerPosText), "X: %d, Y: %d, Z: %d", static_cast<int>(std::floor(entityplayer->posX)), static_cast<int>(std::floor(entityplayer->posY)), static_cast<int>(std::floor(entityplayer->posZ)));
            fontRenderer->drawString(playerPosText, j, k, 0xff000000);
        }
    }
    else
    {
        fontRenderer->drawString(mapdata->mapName, j, k, 0xff000000);
    }
    glPopMatrix();
}

} // namespace RevisionEngine

