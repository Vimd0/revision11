#pragma once

#include "world/entity/EntityEggInfo.h"

#include <map>
#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Entity;
class World;

class EntityList
{
public:
    typedef Entity* (*EntityFactory)(World* world);

    static std::map<std::string, EntityFactory> stringToClassMapping;
    static std::map<int, EntityFactory> IDtoClassMapping;
    static std::map<EntityFactory, std::string> classToStringMapping;
    static std::map<EntityFactory, int> classToIDMapping;
    static std::map<int, EntityEggInfo*> field_44041_a;

    static void addMapping(const std::string& s, int i, EntityFactory factory);
    static void addAlias(const std::string& alias, const std::string& canonical);
    static void func_46152_a(const std::string& s, int i, int j, int k, EntityFactory factory);
    static Entity* createEntityInWorld(const std::string& s, World* world);
    static Entity* createEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound, World* world);
    static Entity* createEntity(int i, World* world);
    static std::string func_44040_a(int i);
    static int getEntityID(Entity* entity);
};

} // namespace RevisionEngine
