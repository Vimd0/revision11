#pragma once

namespace RevisionEngine
{

// Lookup tables for head and foot facing and bed direction.
class Direction
{
public:
    inline static int field_35871_a[4] = {0, -1, 0, 1};
    inline static int field_35870_b[4] = {1, 0, -1, 0};
    inline static int headInvisibleFace[4] = {3, 4, 2, 5};
    inline static int field_35869_d[6] = {-1, -1, 2, 0, 1, 3};
    inline static int footInvisibleFaceRemap[4] = {2, 3, 0, 1};
    inline static int field_35867_f[4] = {1, 2, 3, 0};
    inline static int field_35868_g[4] = {3, 0, 1, 2};
    inline static int bedDirection[4][6] = {{1, 0, 3, 2, 5, 4}, {1, 0, 5, 4, 2, 3}, {1, 0, 2, 3, 4, 5}, {1, 0, 4, 5, 3, 2}};

    Direction()
    {
    }
};

} // namespace RevisionEngine
