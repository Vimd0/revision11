#include "client/renderer/tileentity/TileEntitySignRenderer.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "client/gui/FontRenderer.h"
#include "client/model/ModelRenderer.h"
#include "client/model/SignModel.h"
#include "world/level/block/entity/TileEntitySign.h"

namespace RevisionEngine
{

TileEntitySignRenderer::TileEntitySignRenderer()
{
    signModel = new SignModel();
}

void TileEntitySignRenderer::renderTileEntitySignAt(TileEntitySign* tileentitysign, double d, double d1, double d2, float f)
{
    (void)f;
    Block* block = tileentitysign->getBlockType();
    glPushMatrix();
    float f1 = 0.6666667f;
    if (block == Block::signPost)
    {
        glTranslatef(static_cast<float>(d) + 0.5f, static_cast<float>(d1) + 0.75f * f1, static_cast<float>(d2) + 0.5f);
        float f2 = static_cast<float>(tileentitysign->getBlockMetadata() * 360) / 16.0f;
        glRotatef(-f2, 0.0f, 1.0f, 0.0f);
        signModel->signStick->showModel = true;
    }
    else
    {
        int i = tileentitysign->getBlockMetadata();
        float f3 = 0.0f;
        if (i == 2)
        {
            f3 = 180.0f;
        }
        if (i == 4)
        {
            f3 = 90.0f;
        }
        if (i == 5)
        {
            f3 = -90.0f;
        }
        glTranslatef(static_cast<float>(d) + 0.5f, static_cast<float>(d1) + 0.75f * f1, static_cast<float>(d2) + 0.5f);
        glRotatef(-f3, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, -0.3125f, -0.4375f);
        signModel->signStick->showModel = false;
    }
    bindTextureByName("/item/sign.png");
    glPushMatrix();
    glScalef(f1, -f1, -f1);
    signModel->renderSign();
    glPopMatrix();
    FontRenderer* fontrenderer = getFontRenderer();
    float f4 = 0.01666667f * f1;
    glTranslatef(0.0f, 0.5f * f1, 0.07f * f1);
    glScalef(f4, -f4, f4);
    glNormal3f(0.0f, 0.0f, -1.0f * f4);
    glDepthMask(false);
    int j = 0;
    for (int k = 0; k < 4; k++)
    {
        std::string s = tileentitysign->signText[k];
        if (k == tileentitysign->lineBeingEdited)
        {
            s = "> " + s + " <";
        }
        fontrenderer->drawString(s, -fontrenderer->getStringWidth(s) / 2, k * 10 - 4 * 5, j);
    }
    glDepthMask(true);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void TileEntitySignRenderer::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    renderTileEntitySignAt(static_cast<TileEntitySign*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine

