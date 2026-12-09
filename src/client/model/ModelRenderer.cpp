#include "client/model/ModelRenderer.h"

#include "platform/GL.h"
#include "client/renderer/GLAllocation.h"

#include <algorithm>
#include "client/renderer/RenderHelper.h"
#include "client/renderer/Tessellator.h"
#include "client/renderer/ptexture/TextureOffset.h"

namespace RevisionEngine
{

namespace
{
std::vector<ModelRenderer*>& liveModelRenderers()
{
    static std::vector<ModelRenderer*> renderers;
    return renderers;
}
} // namespace

ModelRenderer::ModelRenderer(ModelBase* modelbase, const std::string& s) : boxName(s.empty() ? std::string("null") : s)
{
    textureWidth = 64.0f;
    textureHeight = 32.0f;
    textureOffsetX = 0;
    textureOffsetY = 0;
    rotationPointX = 0.0f;
    rotationPointY = 0.0f;
    rotationPointZ = 0.0f;
    rotateAngleX = 0.0f;
    rotateAngleY = 0.0f;
    rotateAngleZ = 0.0f;
    compiled = false;
    displayList = 0;
    mirror = false;
    showModel = true;
    isHidden = false;
    flipFaceNormalY = false;
    cubeList = std::vector<ModelBox*>();
    baseModel = modelbase;
    modelbase->boxList.push_back(this);
    liveModelRenderers().push_back(this);
    setTextureSize(modelbase->textureWidth, modelbase->textureHeight);
}

ModelRenderer::~ModelRenderer()
{
    std::vector<ModelRenderer*>& renderers = liveModelRenderers();
    renderers.erase(std::remove(renderers.begin(), renderers.end(), this), renderers.end());
}

void ModelRenderer::invalidateDisplayLists()
{
    for (ModelRenderer* renderer : liveModelRenderers())
    {
        if (renderer == nullptr)
        {
            continue;
        }
        if (renderer->displayList != 0)
        {
            glDeleteLists(static_cast<GLBuint>(renderer->displayList), 1);
            renderer->displayList = 0;
        }
        renderer->compiled = false;
    }
}

ModelRenderer::ModelRenderer(ModelBase* modelbase) : ModelRenderer(modelbase, std::string())
{
}

ModelRenderer::ModelRenderer(ModelBase* modelbase, int i, int j) : ModelRenderer(modelbase)
{
    setTextureOffset(i, j);
}

void ModelRenderer::addChild(ModelRenderer* modelrenderer)
{
    if (childModels.empty())
    {
        childModels = std::vector<ModelRenderer*>();
    }
    childModels.push_back(modelrenderer);
}

ModelRenderer* ModelRenderer::setTextureOffset(int i, int j)
{
    textureOffsetX = i;
    textureOffsetY = j;
    return this;
}

ModelRenderer* ModelRenderer::addBox(const std::string& s, float f, float f1, float f2, int i, int j, int k)
{
    std::string s2 = boxName + "." + s;
    TextureOffset* textureoffset = baseModel->func_40297_a(s2);
    setTextureOffset(textureoffset->field_40734_a, textureoffset->field_40733_b);
    boxMinX = f;
    boxMinY = f1;
    boxMinZ = f2;
    boxMaxX = f + static_cast<float>(i);
    boxMaxY = f1 + static_cast<float>(j);
    boxMaxZ = f2 + static_cast<float>(k);
    cubeList.push_back((new ModelBox(this, textureOffsetX, textureOffsetY, f, f1, f2, i, j, k, 0.0f))->func_40671_a(s2));
    return this;
}

ModelRenderer* ModelRenderer::addBox(float f, float f1, float f2, int i, int j, int k)
{
    boxMinX = f;
    boxMinY = f1;
    boxMinZ = f2;
    boxMaxX = f + static_cast<float>(i);
    boxMaxY = f1 + static_cast<float>(j);
    boxMaxZ = f2 + static_cast<float>(k);
    cubeList.push_back(new ModelBox(this, textureOffsetX, textureOffsetY, f, f1, f2, i, j, k, 0.0f));
    return this;
}

void ModelRenderer::addBox(float f, float f1, float f2, int i, int j, int k, float f3)
{
    boxMinX = f;
    boxMinY = f1;
    boxMinZ = f2;
    boxMaxX = f + static_cast<float>(i);
    boxMaxY = f1 + static_cast<float>(j);
    boxMaxZ = f2 + static_cast<float>(k);
    cubeList.push_back(new ModelBox(this, textureOffsetX, textureOffsetY, f, f1, f2, i, j, k, f3));
}

void ModelRenderer::setRotationPoint(float f, float f1, float f2)
{
    rotationPointX = f;
    rotationPointY = f1;
    rotationPointZ = f2;
}

void ModelRenderer::drawBoxes(float f)
{
    // Console hotbar items shade each face through the Tessellator, which a
    // display list would bake at compile time - and the chest model is also
    // compiled for world rendering, where lighting does the shading. Draw the
    // boxes directly for that one path instead of reusing the cached list.
    if (RenderHelper::guiItemShading)
    {
        Tessellator& tessellator = Tessellator::instance;
        for (std::size_t i = 0; i < cubeList.size(); i++)
        {
            cubeList[i]->func_40670_a(tessellator, f, flipFaceNormalY);
        }
        return;
    }
    if (!compiled)
    {
        compileDisplayList(f);
    }
    glCallList(static_cast<GLBuint>(displayList));
}

void ModelRenderer::addHumanoidBox(float f, float f1, float f2, int i, int j, int k, float f3)
{
    addBox(f, f1, f2, i, j, k, f3);
    if (!cubeList.empty())
    {
        cubeList.back()->flipFaceVertically(3);
    }
}

void ModelRenderer::render(float f)
{
    if (isHidden)
    {
        return;
    }
    if (!showModel)
    {
        return;
    }
    if (!compiled)
    {
        compileDisplayList(f);
    }
    if (rotateAngleX != 0.0f || rotateAngleY != 0.0f || rotateAngleZ != 0.0f)
    {
        glPushMatrix();
        glTranslatef(rotationPointX * f, rotationPointY * f, rotationPointZ * f);
        if (rotateAngleZ != 0.0f)
        {
            glRotatef(rotateAngleZ * 57.29578f, 0.0f, 0.0f, 1.0f);
        }
        if (rotateAngleY != 0.0f)
        {
            glRotatef(rotateAngleY * 57.29578f, 0.0f, 1.0f, 0.0f);
        }
        if (rotateAngleX != 0.0f)
        {
            glRotatef(rotateAngleX * 57.29578f, 1.0f, 0.0f, 0.0f);
        }
        drawBoxes(f);
        if (!childModels.empty())
        {
            for (std::size_t i = 0; i < childModels.size(); i++)
            {
                childModels[i]->render(f);
            }
        }
        glPopMatrix();
    }
    else if (rotationPointX != 0.0f || rotationPointY != 0.0f || rotationPointZ != 0.0f)
    {
        glTranslatef(rotationPointX * f, rotationPointY * f, rotationPointZ * f);
        drawBoxes(f);
        if (!childModels.empty())
        {
            for (std::size_t j = 0; j < childModels.size(); j++)
            {
                childModels[j]->render(f);
            }
        }
        glTranslatef(-rotationPointX * f, -rotationPointY * f, -rotationPointZ * f);
    }
    else
    {
        drawBoxes(f);
        if (!childModels.empty())
        {
            for (std::size_t k = 0; k < childModels.size(); k++)
            {
                childModels[k]->render(f);
            }
        }
    }
}

void ModelRenderer::renderWithRotation(float f)
{
    if (isHidden)
    {
        return;
    }
    if (!showModel)
    {
        return;
    }
    if (!compiled)
    {
        compileDisplayList(f);
    }
    glPushMatrix();
    glTranslatef(rotationPointX * f, rotationPointY * f, rotationPointZ * f);
    if (rotateAngleY != 0.0f)
    {
        glRotatef(rotateAngleY * 57.29578f, 0.0f, 1.0f, 0.0f);
    }
    if (rotateAngleX != 0.0f)
    {
        glRotatef(rotateAngleX * 57.29578f, 1.0f, 0.0f, 0.0f);
    }
    if (rotateAngleZ != 0.0f)
    {
        glRotatef(rotateAngleZ * 57.29578f, 0.0f, 0.0f, 1.0f);
    }
    glCallList(static_cast<GLBuint>(displayList));
    glPopMatrix();
}

void ModelRenderer::postRender(float f)
{
    if (isHidden)
    {
        return;
    }
    if (!showModel)
    {
        return;
    }
    if (!compiled)
    {
        compileDisplayList(f);
    }
    if (rotateAngleX != 0.0f || rotateAngleY != 0.0f || rotateAngleZ != 0.0f)
    {
        glTranslatef(rotationPointX * f, rotationPointY * f, rotationPointZ * f);
        if (rotateAngleZ != 0.0f)
        {
            glRotatef(rotateAngleZ * 57.29578f, 0.0f, 0.0f, 1.0f);
        }
        if (rotateAngleY != 0.0f)
        {
            glRotatef(rotateAngleY * 57.29578f, 0.0f, 1.0f, 0.0f);
        }
        if (rotateAngleX != 0.0f)
        {
            glRotatef(rotateAngleX * 57.29578f, 1.0f, 0.0f, 0.0f);
        }
    }
    else if (rotationPointX != 0.0f || rotationPointY != 0.0f || rotationPointZ != 0.0f)
    {
        glTranslatef(rotationPointX * f, rotationPointY * f, rotationPointZ * f);
    }
}

void ModelRenderer::compileDisplayList(float f)
{
    if (RenderHelper::guiItemShading)
    {
        return;
    }
    displayList = GLAllocation::generateDisplayLists(1);
    glNewList(static_cast<GLBuint>(displayList), 4864);
    Tessellator& tessellator = Tessellator::instance;
    for (std::size_t i = 0; i < cubeList.size(); i++)
    {
        cubeList[i]->func_40670_a(tessellator, f);
    }

    glEndList();
    compiled = true;
}

ModelRenderer* ModelRenderer::setTextureSize(int i, int j)
{
    textureWidth = static_cast<float>(i);
    textureHeight = static_cast<float>(j);
    return this;
}

} // namespace RevisionEngine
