#pragma once

#include <array>
#include <cstdint>

namespace RevisionEngine
{

// Replaces block IDs that no longer exist with valid ones.
class ChunkBlockMap
{
public:
    static void removeUnknownBlockIDs(std::uint8_t* abyte0, int length);

private:
    static void initializeConvTable();

    static std::array<std::uint8_t, 256> convTable;
    static bool convTableInitialized;
};

} // namespace RevisionEngine
