#include "world/level/chunk/ChunkBlockMap.h"

#include "world/level/block/Block.h"

namespace RevisionEngine
{

std::array<std::uint8_t, 256> ChunkBlockMap::convTable;
bool ChunkBlockMap::convTableInitialized = false;

void ChunkBlockMap::removeUnknownBlockIDs(std::uint8_t* abyte0, int length)
{
    initializeConvTable();
    for (int i = 0; i < length; i++)
    {
        abyte0[i] = convTable[abyte0[i] & 0xff];
    }
}

void ChunkBlockMap::initializeConvTable()
{
    if (convTableInitialized)
    {
        return;
    }
    convTableInitialized = true;
    for (int i = 0; i < 256; i++)
    {
        std::uint8_t byte0 = static_cast<std::uint8_t>(i);
        if (byte0 != 0 && Block::blocksList[byte0 & 0xff] == nullptr)
        {
            Block* replacement = (i & 1) == 0 ? Block::info_updateGame1 : Block::info_updateGame2;
            byte0 = replacement != nullptr ? static_cast<std::uint8_t>(replacement->blockID) : 0;
        }
        convTable[i] = byte0;
    }
}

} // namespace RevisionEngine
