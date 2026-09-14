#pragma once

#include "block/Material.h"
#include "block/MapColor.h"

namespace RevisionEngine
{

class MaterialLiquid : public Material
{
public:
    explicit MaterialLiquid(const MapColor& mapColor);

    bool getIsLiquid() const override;
    bool getIsSolid() const override;
    bool isSolid() const override;
};

} // namespace RevisionEngine
