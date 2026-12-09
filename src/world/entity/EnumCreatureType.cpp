#include "world/entity/EnumCreatureType.h"

#include "world/entity/IMob.h"

namespace RevisionEngine
{

namespace
{
const int IMobClassTag = 0;
}

EnumCreatureType* EnumCreatureType::monster = nullptr;
EnumCreatureType* EnumCreatureType::creature = nullptr;
EnumCreatureType* EnumCreatureType::waterCreature = nullptr;

void EnumCreatureType::initializeTypes()
{
    monster = new EnumCreatureType(&IMobClassTag, 70, Material::air, false);
    creature = new EnumCreatureType(nullptr, 15, Material::air, true);
    waterCreature = new EnumCreatureType(nullptr, 5, Material::water, true);
}

const void* EnumCreatureType::getCreatureClass() const
{
    return creatureClass;
}

int EnumCreatureType::getMaxNumberOfCreature() const
{
    return maxNumberOfCreature;
}

Material* EnumCreatureType::getCreatureMaterial() const
{
    return creatureMaterial;
}

bool EnumCreatureType::getPeacefulCreature() const
{
    return isPeacefulCreature;
}

} // namespace RevisionEngine
