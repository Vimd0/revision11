#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Base class for items that hold map data.
class ItemMapBase : public Item
{
protected:
    ItemMapBase(int i);
};

} // namespace RevisionEngine
