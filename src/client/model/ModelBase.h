#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "client/renderer/ptexture/TextureOffset.h"

namespace RevisionEngine
{

namespace util
{
class Random;
}

class Entity;
class EntityLiving;
class ModelRenderer;

// Base class for entity models. It holds the boxes of the model and the animation hooks.
class ModelBase
{
public:
    float onGround;
    bool isRiding;
    std::vector<ModelRenderer*> boxList;
    bool field_40301_k;
    int textureWidth;
    int textureHeight;

    ModelBase();

    virtual void render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5);
    virtual void setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5);
    virtual void setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2);
    ModelRenderer* func_35393_a(util::Random& random);

    // Harness accessor for Java's private modelTextureMap.
    std::size_t modelTextureMapSize() const
    {
        return modelTextureMap.size();
    }

protected:
    void setTextureOffset(const std::string& s, int i, int j);

public:
    TextureOffset* func_40297_a(const std::string& s);

private:
    std::unordered_map<std::string, TextureOffset*> modelTextureMap;
};

} // namespace RevisionEngine
