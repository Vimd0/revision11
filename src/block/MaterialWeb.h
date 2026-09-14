#pragma once

#include "block/Material.h"
#include "block/MapColor.h"

namespace RevisionEngine
{

class MaterialWeb final : public Material
{
public:
    explicit MaterialWeb(const MapColor& mapColor);

    bool getIsSolid() const override;
};

} // namespace RevisionEngine
