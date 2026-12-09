#pragma once

#include "world/level/material/MapColor.h"

namespace RevisionEngine
{

// Base material properties: solidity, liquid and flammability.
class Material
{
public:
    explicit Material(const MapColor& mapColor);

    virtual ~Material() = default;

    virtual bool getIsLiquid() const;
    virtual bool isSolid() const;
    virtual bool getCanBlockGrass() const;
    virtual bool getIsSolid() const;

    bool getCanBurn() const;
    bool getIsGroundCover() const;
    bool getIsOpaque() const;
    bool getIsHarvestable() const;
    int getMaterialMobility() const;

    Material* setIsTranslucent();
    Material* setNoHarvest();
    Material* setBurning();
    Material* setIsGroundCover();
    Material* setNoPushMobility();
    Material* setImmovableMobility();

    static Material* air;
    static Material* grass;
    static Material* ground;
    static Material* wood;
    static Material* rock;
    static Material* iron;
    static Material* water;
    static Material* lava;
    static Material* leaves;
    static Material* plants;
    static Material* vine;
    static Material* sponge;
    static Material* cloth;
    static Material* fire;
    static Material* sand;
    static Material* circuits;
    static Material* glass;
    static Material* tnt;
    static Material* unused;
    static Material* ice;
    static Material* snow;
    static Material* craftedSnow;
    static Material* cactus;
    static Material* coral;
    static Material* clay;
    static Material* pumpkin;
    static Material* dragonEgg;
    static Material* portal;
    static Material* cake;
    static Material* web;
    static Material* piston;

    const MapColor& materialMapColor;

private:
    bool canBurn;
    bool groundCover;
    bool isTranslucent;
    bool canHarvest;
    int mobilityFlag;
};

} // namespace RevisionEngine
