#include "world/level/block/BlockEndPortalFrame.h"

#include "world/entity/EntityLiving.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

BlockEndPortalFrame::BlockEndPortalFrame(int i) : Block(i, 159, Material::glass)
{
}

int BlockEndPortalFrame::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (util::EnvironmentMode::isBetaTerrain())
    {
        // Beta 1.9-pre3 draws the frame itself as tile 158 (the crossed sprite),
        // the eye overlays a full block around it.
        (void)j;
        return blockIndexInTexture;
    }
    (void)j;
    if (i == 1)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 16;
    }
    else
    {
        return blockIndexInTexture;
    }
}

bool BlockEndPortalFrame::isOpaqueCube()
{
    return false;
}

int BlockEndPortalFrame::getRenderType()
{
    return 26;
}

void BlockEndPortalFrame::setBlockBoundsForItemRender()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.8125f, 1.0f);
}

void BlockEndPortalFrame::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.8125f, 1.0f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    int l = world->getBlockMetadata(i, j, k);
    if (isEnderEyeInserted(l))
    {
        setBlockBounds(0.3125f, 0.8125f, 0.3125f, 0.6875f, 1.0f, 0.6875f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    setBlockBoundsForItemRender();
}

bool BlockEndPortalFrame::isEnderEyeInserted(int i)
{
    return (i & 4) != 0;
}

int BlockEndPortalFrame::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

void BlockEndPortalFrame::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = ((RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3) + 2) % 4;
    world->setBlockMetadataWithNotify(i, j, k, l);
}

} // namespace RevisionEngine
