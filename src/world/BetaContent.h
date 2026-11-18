#pragma once

#include <string>

namespace RevisionEngine
{

class Block;
class IBlockAccess;
class Item;
class ItemStack;
class World;

// The single source of truth for content that existed in Minecraft Beta 1.7.3.
// Default worlds never consult these lists.
namespace BetaContent
{
bool isBetaWorld(const World* world);
bool isBetaBlockAccess(const IBlockAccess* access);
bool isCurrentWorldBeta();

bool isAllowedBlock(const Block* block, int metadata);
bool isAllowedItem(const Item* item, int metadata);
bool isAllowedStack(const ItemStack* stack);
bool isAllowedEntityName(const std::string& name);

// Beta blocks without auxiliary types must use their primary metadata.
int normalizeMetadata(int itemId, int metadata);
} // namespace BetaContent

} // namespace RevisionEngine