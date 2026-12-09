#include "client/model/ModelBase.h"

#include "client/model/ModelRenderer.h"
#include "util/Random.h"

namespace RevisionEngine
{

ModelBase::ModelBase()
{
    onGround = 0.0f;
    isRiding = false;
    boxList = std::vector<ModelRenderer*>();
    field_40301_k = true;
    modelTextureMap = std::unordered_map<std::string, TextureOffset*>();
    textureWidth = 64;
    textureHeight = 32;
}

void ModelBase::render(Entity* entity, float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)entity;
    (void)f;
    (void)f1;
    (void)f2;
    (void)f3;
    (void)f4;
    (void)f5;
}

void ModelBase::setRotationAngles(float f, float f1, float f2, float f3, float f4, float f5)
{
    (void)f;
    (void)f1;
    (void)f2;
    (void)f3;
    (void)f4;
    (void)f5;
}

void ModelBase::setLivingAnimations(EntityLiving* entityliving, float f, float f1, float f2)
{
    (void)entityliving;
    (void)f;
    (void)f1;
    (void)f2;
}

ModelRenderer* ModelBase::func_35393_a(util::Random& random)
{
    if (boxList.empty())
    {
        return nullptr;
    }
    return boxList[static_cast<std::size_t>(random.nextInt(static_cast<int>(boxList.size())))];
}

void ModelBase::setTextureOffset(const std::string& s, int i, int j)
{
    modelTextureMap[s] = new TextureOffset(i, j);
}

TextureOffset* ModelBase::func_40297_a(const std::string& s)
{
    std::unordered_map<std::string, TextureOffset*>::const_iterator it = modelTextureMap.find(s);
    if (it == modelTextureMap.end())
    {
        return nullptr;
    }
    return it->second;
}

} // namespace RevisionEngine
