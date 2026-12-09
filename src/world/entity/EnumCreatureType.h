#pragma once

#include "world/level/material/Material.h"

namespace RevisionEngine
{

class EnumCreatureType
{
public:
    static EnumCreatureType* monster;
    static EnumCreatureType* creature;
    static EnumCreatureType* waterCreature;

    static void initializeTypes();

    const void* getCreatureClass() const;
    int getMaxNumberOfCreature() const;
    Material* getCreatureMaterial() const;
    bool getPeacefulCreature() const;

private:
    const void* creatureClass;
    const int maxNumberOfCreature;
    Material* const creatureMaterial;
    const bool isPeacefulCreature;

    EnumCreatureType(const void* class1, int i, Material* material, bool flag)
        : creatureClass(class1), maxNumberOfCreature(i), creatureMaterial(material), isPeacefulCreature(flag)
        {
    }
};

} // namespace RevisionEngine
