#pragma once

#include "block/Material.h"
#include "block/MapColor.h"

namespace RevisionEngine
{

class MaterialTransparent : public Material
{
public:
    explicit MaterialTransparent(const MapColor& mapColor);

    bool isSolid() const override;
    bool getCanBlockGrass() const override;
    bool getIsSolid() const override;
};

} // namespace RevisionEngine
