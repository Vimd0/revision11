#include "client/particle/EffectRenderer.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFluid.h"
#include "world/entity/Entity.h"
#include "client/particle/EntityDiggingFX.h"
#include "client/particle/EntityFX.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "client/renderer/culling/ActiveRenderInfo.h"
#include "client/renderer/RenderHelper.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include "platform/GL.h"

#include <string>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EffectRenderer::EffectRenderer(World* world, RenderEngine* renderengine)
{
    rand = new RevisionEngine::util::Random();
    if (world != nullptr)
    {
        worldObj = world;
    }
    else
    {
        worldObj = nullptr;
    }
    renderer = renderengine;
    for (int i = 0; i < 4; i++)
    {
        fxLayers[i] = std::vector<EntityFX*>();
    }
}

EffectRenderer::~EffectRenderer()
{
    for (int i = 0; i < 4; i++)
    {
        for (EntityFX* fx : fxLayers[i])
        {
            delete fx;
        }
        fxLayers[i].clear();
    }
    delete rand;
}

void EffectRenderer::addEffect(EntityFX* entityfx)
{
    int i = entityfx->getFXLayer();
    if (static_cast<int>(fxLayers[static_cast<std::size_t>(i)].size()) >= 4000)
    {
        delete fxLayers[static_cast<std::size_t>(i)].front();
        fxLayers[static_cast<std::size_t>(i)].erase(fxLayers[static_cast<std::size_t>(i)].begin());
    }
    fxLayers[static_cast<std::size_t>(i)].push_back(entityfx);
}

void EffectRenderer::updateEffects()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < static_cast<int>(fxLayers[static_cast<std::size_t>(i)].size()); j++)
        {
            EntityFX* entityfx = fxLayers[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
            entityfx->onUpdate();
            if (entityfx->isDead)
            {
                delete entityfx;
                fxLayers[static_cast<std::size_t>(i)].erase(fxLayers[static_cast<std::size_t>(i)].begin() + j);
                j--;
            }
        }
    }
}

void EffectRenderer::renderParticles(Entity* entity, float f)
{
    float f1 = ActiveRenderInfo::rotationX;
    float f2 = ActiveRenderInfo::rotationZ;
    float f3 = ActiveRenderInfo::rotationYZ;
    float f4 = ActiveRenderInfo::rotationXY;
    float f5 = ActiveRenderInfo::rotationXZ;
    EntityFX::interpPosX = entity->lastTickPosX + (entity->posX - entity->lastTickPosX) * static_cast<double>(f);
    EntityFX::interpPosY = entity->lastTickPosY + (entity->posY - entity->lastTickPosY) * static_cast<double>(f);
    EntityFX::interpPosZ = entity->lastTickPosZ + (entity->posZ - entity->lastTickPosZ) * static_cast<double>(f);
    for (int i = 0; i < 3; i++)
    {
        if (fxLayers[static_cast<std::size_t>(i)].empty())
        {
            continue;
        }
        int j = 0;
        if (i == 0)
        {
            j = renderer->getTexture("/particles.png");
        }
        if (i == 1)
        {
            j = renderer->getTexture("/terrain.png");
        }
        if (i == 2)
        {
            j = renderer->getTexture("/gui/items.png");
        }
        renderer->bindTexture(j);
        Tessellator* tessellator = &Tessellator::instance;
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        tessellator->startDrawingQuads();
        for (int k = 0; k < static_cast<int>(fxLayers[static_cast<std::size_t>(i)].size()); k++)
        {
            EntityFX* entityfx = fxLayers[static_cast<std::size_t>(i)][static_cast<std::size_t>(k)];
            tessellator->setBrightness(entityfx->getEntityBrightnessForRender(f));
            entityfx->renderParticle(tessellator, f, f1, f5, f2, f3, f4);
        }
        tessellator->draw();
    }
}

void EffectRenderer::func_1187_b(Entity* entity, float f)
{
    EntityFX::interpPosX = entity->lastTickPosX + (entity->posX - entity->lastTickPosX) * static_cast<double>(f);
    EntityFX::interpPosY = entity->lastTickPosY + (entity->posY - entity->lastTickPosY) * static_cast<double>(f);
    EntityFX::interpPosZ = entity->lastTickPosZ + (entity->posZ - entity->lastTickPosZ) * static_cast<double>(f);
    float f1 = MathHelper::cos((entity->rotationYaw * 3.141593f) / 180.0f);
    float f2 = MathHelper::sin((entity->rotationYaw * 3.141593f) / 180.0f);
    float f3 = -f2 * MathHelper::sin((entity->rotationPitch * 3.141593f) / 180.0f);
    float f4 = f1 * MathHelper::sin((entity->rotationPitch * 3.141593f) / 180.0f);
    float f5 = MathHelper::cos((entity->rotationPitch * 3.141593f) / 180.0f);
    int byte0 = 3;
    if (fxLayers[static_cast<std::size_t>(byte0)].empty())
    {
        return;
    }
    Tessellator* tessellator = &Tessellator::instance;
    for (int i = 0; i < static_cast<int>(fxLayers[static_cast<std::size_t>(byte0)].size()); i++)
    {
        EntityFX* entityfx = fxLayers[static_cast<std::size_t>(byte0)][static_cast<std::size_t>(i)];
        tessellator->setBrightness(entityfx->getEntityBrightnessForRender(f));
        entityfx->renderParticle(tessellator, f, f1, f5, f2, f3, f4);
    }
}

void EffectRenderer::clearEffects(World* world)
{
    worldObj = world;
    for (int i = 0; i < 4; i++)
    {
        for (EntityFX* fx : fxLayers[i])
        {
            delete fx;
        }
        fxLayers[static_cast<std::size_t>(i)].clear();
    }
}

void EffectRenderer::addBlockDestroyEffects(int i, int j, int k, int l, int i1)
{
    if (l == 0)
    {
        return;
    }
    Block* block = Block::blocksList[static_cast<std::size_t>(l)];
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket splits the block into a 3x3x3 grid and
        // skips the bottom layer, producing 18 particles instead of
        // Java's 64. Its terrain particles sample the north face.
        const int subdivisions = 3;
        for (int k1 = 0; k1 < subdivisions; k1++)
        {
            for (int l1 = 1; l1 < subdivisions; l1++)
            {
                for (int i2 = 0; i2 < subdivisions; i2++)
                {
                    double d = static_cast<double>(i) + (static_cast<double>(k1) + 0.5) / static_cast<double>(subdivisions);
                    double d1 = static_cast<double>(j) + (static_cast<double>(l1) + 0.5) / static_cast<double>(subdivisions);
                    double d2 = static_cast<double>(k) + (static_cast<double>(i2) + 0.5) / static_cast<double>(subdivisions);
                    EntityDiggingFX* entitydiggingfx = new EntityDiggingFX(worldObj, d, d1, d2, 2.0 * (d - static_cast<double>(i) - 0.5), 2.0 * (d1 - static_cast<double>(j) - 0.5), 2.0 * (d2 - static_cast<double>(k) - 0.5), block, 0, i1);
                    entitydiggingfx->setParticleTextureIndex(block->getBlockTextureFromSideAndMetadata(2, i1));
                    addEffect(static_cast<EntityFX*>(entitydiggingfx->func_4041_a(i, j, k)));
                }
            }
        }
        return;
    }
    int j1 = 4;
    for (int k1 = 0; k1 < j1; k1++)
    {
        for (int l1 = 0; l1 < j1; l1++)
        {
            for (int i2 = 0; i2 < j1; i2++)
            {
                double d = static_cast<double>(i) + (static_cast<double>(k1) + 0.5) / static_cast<double>(j1);
                double d1 = static_cast<double>(j) + (static_cast<double>(l1) + 0.5) / static_cast<double>(j1);
                double d2 = static_cast<double>(k) + (static_cast<double>(i2) + 0.5) / static_cast<double>(j1);
                int j2 = rand->nextInt(6);
                addEffect(static_cast<EntityFX*>((new EntityDiggingFX(worldObj, d, d1, d2, d - static_cast<double>(i) - 0.5, d1 - static_cast<double>(j) - 0.5, d2 - static_cast<double>(k) - 0.5, block, j2, i1))->func_4041_a(i, j, k)));
            }
        }
    }
}

void EffectRenderer::addBlockHitEffects(int i, int j, int k, int l)
{
    int i1 = worldObj->getBlockId(i, j, k);
    if (i1 == 0)
    {
        return;
    }
    Block* block = Block::blocksList[static_cast<std::size_t>(i1)];
    float f = 0.1f;
    double d = static_cast<double>(i) + rand->nextDouble() * (block->maxX - block->minX - static_cast<double>(f * 2.0f)) + static_cast<double>(f) + block->minX;
    double d1 = static_cast<double>(j) + rand->nextDouble() * (block->maxY - block->minY - static_cast<double>(f * 2.0f)) + static_cast<double>(f) + block->minY;
    double d2 = static_cast<double>(k) + rand->nextDouble() * (block->maxZ - block->minZ - static_cast<double>(f * 2.0f)) + static_cast<double>(f) + block->minZ;
    if (l == 0)
    {
        d1 = (static_cast<double>(j) + block->minY) - static_cast<double>(f);
    }
    if (l == 1)
    {
        d1 = static_cast<double>(j) + block->maxY + static_cast<double>(f);
    }
    if (l == 2)
    {
        d2 = (static_cast<double>(k) + block->minZ) - static_cast<double>(f);
    }
    if (l == 3)
    {
        d2 = static_cast<double>(k) + block->maxZ + static_cast<double>(f);
    }
    if (l == 4)
    {
        d = (static_cast<double>(i) + block->minX) - static_cast<double>(f);
    }
    if (l == 5)
    {
        d = static_cast<double>(i) + block->maxX + static_cast<double>(f);
    }
    addEffect(static_cast<EntityFX*>((new EntityDiggingFX(worldObj, d, d1, d2, 0.0, 0.0, 0.0, block, l, worldObj->getBlockMetadata(i, j, k)))->func_4041_a(i, j, k)->multiplyVelocity(0.2f)->func_405_d(0.6f)));
}

std::string EffectRenderer::getStatistics()
{
    return std::to_string(fxLayers[0].size() + fxLayers[1].size() + fxLayers[2].size());
}

} // namespace RevisionEngine
