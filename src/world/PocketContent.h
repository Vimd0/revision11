#pragma once

#include <string>

namespace RevisionEngine
{

class Block;
class IBlockAccess;
class Item;
class ItemStack;
class World;

namespace PocketContent
{
bool isPocketWorld(const World* world);
bool isPocketBlockAccess(const IBlockAccess* access);
bool isCurrentWorldPocket();

bool isAllowedBlock(const Block* block, int metadata);
bool isAllowedItem(const Item* item, int metadata);
bool isAllowedStack(const ItemStack* stack);
bool isAllowedEntityName(const std::string& name);

int normalizeMetadata(int itemId, int metadata);
} // namespace PocketContent

} // namespace RevisionEngine
