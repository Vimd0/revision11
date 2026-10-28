#include "renderer/MapItemRenderer.h"

#include "platform/GL.h"
#include "entity/EntityPlayer.h"
#include "renderer/FontRenderer.h"
#include "common/ImageData.h"
#include "block/MapColor.h"
#include "world/MapCoord.h"
#include "world/MapData.h"
#include "world/World.h"
#include "renderer/RenderEngine.h"
#include "renderer/Tessellator.h"
#include "util/GameSettings.h"

namespace RevisionEngine
{

MapItemRenderer::MapItemRenderer(FontRenderer* fontrenderer, util::GameSettings* gamesettings, RenderEngine* renderengine)
{
    gameSettings = gamesettings;
    fontRenderer = fontrenderer;
    bufferedImage = renderengine->allocateAndSetupTexture(ImageData::create(128, 128));
    for (int i = 0; i < 16384; i++)
    {
        intArray[i] = 0;
    }
}

void MapItemRenderer::renderMap(EntityPlayer* entityplayer, RenderEngine* renderengine, MapData* mapdata)
{
    for (int i = 0; i < 16384; i++)
    {
        std::int8_t byte0 = mapdata->colors[i];
        if (byte0 / 4 == 0)
        {
            intArray[i] = (((i + i / 128) & 1) * 8 + 16) << 24;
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
    // Finite maps stop at their world boundary: crop the 128x128 texture to
    // the pixels that the world actually covers and stretch that crop over the
    // whole item, instead of showing beyond the border.
    float u0 = 0.0f;
    float v0 = 0.0f;
    float u1 = 1.0f;
    float v1 = 1.0f;
    float iconScale = 1.0f;
    World* world = entityplayer != nullptr ? entityplayer->worldObj : nullptr;
    if (world != nullptr && world->isFiniteWorld())
    {
        const int blocksPerPixel = 1 << mapdata->scale;
        const int worldPixels = world->getWorldSizeBlocks() / blocksPerPixel;
        const int margin = (128 - worldPixels) / 2;
        if (margin > 0 && margin < 64)
        {
            u0 = static_cast<float>(margin) / 128.0f;
            v0 = u0;
            u1 = static_cast<float>(128 - margin) / 128.0f;
            v1 = u1;
            iconScale = 128.0f / static_cast<float>(128 - 2 * margin);
        }
    }
    renderengine->bindTexture(bufferedImage);
    renderengine->resetBoundTexture();
    glEnable(3042);
    glBlendFunc(1, 771);
    glDisable(3008);
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV((float)(j + 0) + f, (float)(k + 128) - f, -0.0099999997764825821, u0, v1);
    tessellator.addVertexWithUV((float)(j + 128) - f, (float)(k + 128) - f, -0.0099999997764825821, u1, v1);
    tessellator.addVertexWithUV((float)(j + 128) - f, (float)(k + 0) + f, -0.0099999997764825821, u1, v0);
    tessellator.addVertexWithUV((float)(j + 0) + f, (float)(k + 0) + f, -0.0099999997764825821, u0, v0);
    tessellator.draw();
    glEnable(3008);
    glDisable(3042);
    renderengine->bindTexture(renderengine->getTexture("/misc/mapicons.png"));
    for (std::size_t idx = 0; idx < mapdata->playersVisibleOnMap.size(); ++idx)
    {
        MapCoord* mapcoord = mapdata->playersVisibleOnMap[idx];
        const float iconX = (64.0f + static_cast<float>(mapcoord->field_28216_b) / 2.0f - u0 * 128.0f) * iconScale;
        const float iconY = (64.0f + static_cast<float>(mapcoord->field_28220_c) / 2.0f - v0 * 128.0f) * iconScale;
        glPushMatrix();
        glTranslatef((float)j + iconX, (float)k + iconY, -0.02f);
        glRotatef((float)(mapcoord->field_28219_d * 360) / 16.0f, 0.0f, 0.0f, 1.0f);
        glScalef(4.0f * iconScale, 4.0f * iconScale, 3.0f);
        glTranslatef(-0.125f, 0.125f, 0.0f);
        float f1 = (float)(mapcoord->field_28217_a % 4 + 0) / 4.0f;
        float f2 = (float)(mapcoord->field_28217_a / 4 + 0) / 4.0f;
        float f3 = (float)(mapcoord->field_28217_a % 4 + 1) / 4.0f;
        float f4 = (float)(mapcoord->field_28217_a / 4 + 1) / 4.0f;
        tessellator.startDrawingQuads();
        tessellator.addVertexWithUV(-1.0, 1.0, 0.0, f1, f2);
        tessellator.addVertexWithUV(1.0, 1.0, 0.0, f3, f2);
        tessellator.addVertexWithUV(1.0, -1.0, 0.0, f3, f4);
        tessellator.addVertexWithUV(-1.0, -1.0, 0.0, f1, f4);
        tessellator.draw();
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.04f);
    glScalef(1.0f, 1.0f, 1.0f);
    fontRenderer->drawString(mapdata->mapName, j, k, 0xff000000);
    glPopMatrix();
}

} // namespace RevisionEngine

