#pragma once

#include "world/level/material/Material.h"
#include "world/level/material/MapColor.h"

namespace RevisionEngine
{

class MaterialWeb final : public Material
{
public:
    explicit MaterialWeb(const MapColor& mapColor);

    bool getIsSolid() const override;
};

} // namespace RevisionEngine
