#pragma once

#include "world/level/material/Material.h"
#include "world/level/material/MapColor.h"

namespace RevisionEngine
{

// Material for liquids such as water and lava.
class MaterialLiquid : public Material
{
public:
    explicit MaterialLiquid(const MapColor& mapColor);

    bool getIsLiquid() const override;
    bool getIsSolid() const override;
    bool isSolid() const override;
};

} // namespace RevisionEngine
