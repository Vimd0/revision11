#pragma once

#include "world/level/material/Material.h"
#include "world/level/material/MapColor.h"

namespace RevisionEngine
{

// Material for logic blocks such as redstone components.
class MaterialLogic : public Material
{
public:
    explicit MaterialLogic(const MapColor& mapColor);

    bool isSolid() const override;
    bool getCanBlockGrass() const override;
    bool getIsSolid() const override;
};

} // namespace RevisionEngine
