#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "client/model/ModelBase.h"
#include "client/model/ModelBox.h"

namespace RevisionEngine
{

// Rotatable part of a model. It holds boxes and child parts and draws them with a cached display list.
class ModelRenderer
{
public:
    float textureWidth;
    float textureHeight;
    float rotationPointX;
    float rotationPointY;
    float rotationPointZ;
    float rotateAngleX;
    float rotateAngleY;
    float rotateAngleZ;
    bool mirror;
    bool showModel;
    bool isHidden;
    bool flipFaceNormalY;
    std::vector<ModelBox*> cubeList;
    std::vector<ModelRenderer*> childModels;
    const std::string boxName;
    float boxMinX = 0.0f;
    float boxMinY = 0.0f;
    float boxMinZ = 0.0f;
    float boxMaxX = 0.0f;
    float boxMaxY = 0.0f;
    float boxMaxZ = 0.0f;

    ModelRenderer(ModelBase* modelbase, const std::string& s);
    ModelRenderer(ModelBase* modelbase);
    ModelRenderer(ModelBase* modelbase, int i, int j);
    ~ModelRenderer();

    static void invalidateDisplayLists();

    void addChild(ModelRenderer* modelrenderer);
    ModelRenderer* setTextureOffset(int i, int j);
    ModelRenderer* addBox(const std::string& s, float f, float f1, float f2, int i, int j, int k);
    ModelRenderer* addBox(float f, float f1, float f2, int i, int j, int k);
    void addBox(float f, float f1, float f2, int i, int j, int k, float f3);
    void addHumanoidBox(float f, float f1, float f2, int i, int j, int k, float f3);
    void setRotationPoint(float f, float f1, float f2);
    void render(float f);
    void drawBoxes(float f);
    void renderWithRotation(float f);
    void postRender(float f);
    ModelRenderer* setTextureSize(int i, int j);

    // Harness accessors for Java's private fields.
    int getTextureOffsetX() const
    {
        return textureOffsetX;
    }

    int getTextureOffsetY() const
    {
        return textureOffsetY;
    }

    bool getCompiled() const
    {
        return compiled;
    }

    int getDisplayList() const
    {
        return displayList;
    }

    ModelBase* getBaseModel() const
    {
        return baseModel;
    }

private:
    void compileDisplayList(float f);

    int textureOffsetX;
    int textureOffsetY;
    bool compiled;
    int displayList;
    ModelBase* baseModel;
};

} // namespace RevisionEngine
