#pragma once

namespace RevisionEngine
{

// Lookup tables for texture side swaps and per-side offsets.
class Facing
{
public:
    inline static int field_31057_a[6] = {1, 0, 3, 2, 5, 4};
    inline static int offsetsXForSide[6] = {0, 0, 0, 0, -1, 1};
    inline static int offsetsYForSide[6] = {-1, 1, 0, 0, 0, 0};
    inline static int offsetsZForSide[6] = {0, 0, -1, 1, 0, 0};

    Facing()
    {
    }
};

} // namespace RevisionEngine
