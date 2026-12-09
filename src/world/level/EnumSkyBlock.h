#pragma once

namespace RevisionEngine
{

enum class EnumSkyBlock
{
    Sky,
    Block,
    Count
};

inline int enumSkyBlockDefaultLightValue(EnumSkyBlock block)
{
    switch (block)
    {
        case EnumSkyBlock::Sky:
            return 15;
        case EnumSkyBlock::Block:
            return 0;
        case EnumSkyBlock::Count:
            break;
    }
    return 0;
}

} // namespace RevisionEngine
