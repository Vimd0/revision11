#include "world/entity/EntityList.h"

#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/monster/EntityBlaze.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/item/EntityCamera.h"
#include "world/entity/monster/EntityCaveSpider.h"
#include "world/entity/animal/EntityChicken.h"
#include "world/entity/animal/EntityCow.h"
#include "world/entity/monster/EntityCreeper.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/entity/projectile/EntityDragonFireball.h"
#include "world/entity/projectile/EntityEgg.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/entity/projectile/EntityEnderEye.h"
#include "world/entity/projectile/EntityEnderPearl.h"
#include "world/entity/projectile/EntityExpBottle.h"
#include "world/entity/monster/EntityEnderman.h"
#include "world/entity/item/EntityFallingSand.h"
#include "world/entity/projectile/EntityFireball.h"
#include "world/entity/projectile/EntityFishHook.h"
#include "world/entity/monster/EntityGhast.h"
#include "world/entity/monster/EntityGiantZombie.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntityMagmaCube.h"
#include "world/entity/item/EntityMinecart.h"
#include "world/entity/animal/EntityMooshroom.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/EntityPainting.h"
#include "world/entity/animal/EntityPig.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/entity/animal/EntitySheep.h"
#include "world/entity/monster/EntitySilverfish.h"
#include "world/entity/monster/EntitySkeleton.h"
#include "world/entity/monster/EntitySlime.h"
#include "world/entity/projectile/EntitySmallFireball.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/entity/monster/EntitySnowman.h"
#include "world/entity/monster/EntitySpider.h"
#include "world/entity/animal/EntitySquid.h"
#include "world/entity/item/EntityTNTPrimed.h"
#include "world/entity/EntityVillager.h"
#include "world/entity/animal/EntityWolf.h"
#include "world/entity/EntityXPOrb.h"
#include "world/entity/monster/EntityZombie.h"
#include "nbt/NBTTagCompound.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

std::map<std::string, EntityList::EntityFactory> EntityList::stringToClassMapping;
std::map<int, EntityList::EntityFactory> EntityList::IDtoClassMapping;
std::map<EntityList::EntityFactory, std::string> EntityList::classToStringMapping;
std::map<EntityList::EntityFactory, int> EntityList::classToIDMapping;
std::map<int, EntityEggInfo*> EntityList::field_44041_a;

static struct EntityListRegistrar
{
    EntityListRegistrar()
    {
        // Object
        EntityList::addMapping("Item", 1, [](World* w) -> Entity* {return new EntityItem(w);});
        EntityList::addMapping("XPOrb", 2, [](World* w) -> Entity* {return new EntityXPOrb(w, 0, 0, 0, 0);});
        EntityList::addMapping("LightningBolt", 3, [](World* w) -> Entity* {return new EntityLightningBolt(w, 0, 0, 0);});
        EntityList::addMapping("EnderPearl", 7, [](World* w) -> Entity* {return new EntityEnderPearl(w);});
        EntityList::addMapping("EyeOfEnderSignal", 8, [](World* w) -> Entity* {return new EntityEnderEye(w);});
        EntityList::addMapping("ThrownEgg", 9, [](World* w) -> Entity* { return new EntityEgg(w);});
        EntityList::addMapping("Snowball", 10, [](World* w) -> Entity* {return new EntitySnowball(w);});
        EntityList::addMapping("Potion", 11, [](World* w) -> Entity* {return new EntityPotion(w);});
        EntityList::addMapping("Arrow", 12, [](World* w) -> Entity* {return new EntityArrow(w);});
        EntityList::addMapping("Fireball", 13, [](World* w) -> Entity* {return new EntityFireball(w);});
        EntityList::addMapping("SmallFireball", 14, [](World* w) -> Entity* {return new EntitySmallFireball(w);});
        EntityList::addMapping("ThrownEnderpearl", 15, [](World* w) -> Entity* {return new EntityEnderPearl(w);});
        EntityList::addMapping("DragonFireball", 16, [](World* w) -> Entity* {return new EntityDragonFireball(w);}); // Not in Java 1.1
        EntityList::addMapping("ThrownExpBottle", 17, [](World* w) -> Entity* {return new EntityExpBottle(w);}); // Not in Java 1.1
        EntityList::addMapping("ItemFrame", 18, [](World* w) -> Entity* {return new EntityItemFrame(w);}); // Not in Java 1.1
        EntityList::addMapping("FallingSand", 20, [](World* w) -> Entity* {return new EntityFallingSand(w, 0, 0, 0, 0);});
        EntityList::addMapping("PrimedTnt", 21, [](World* w) -> Entity* {return new EntityTNTPrimed(w, 0, 0, 0);});
        EntityList::addMapping("Minecart", 22, [](World* w) -> Entity* {return new EntityMinecart(w);});
        EntityList::addMapping("Boat", 23, [](World* w) -> Entity* {return new EntityBoat(w);});
        EntityList::addMapping("Painting", 24, [](World* w) -> Entity* {return new EntityPainting(w);});
        EntityList::addMapping("Camera", 199, [](World* w) -> Entity* {return new EntityCamera(w);}); // Not in Java 1.1
        EntityList::addMapping("EnderCrystal", 200, [](World* w) -> Entity* {return new EntityEnderCrystal(w);});
        // Monster
        EntityList::func_46152_a("Creeper", 50, 894731, 0, [](World* w) -> Entity* {return new EntityCreeper(w);});
        EntityList::func_46152_a("Skeleton", 51, 12698049, 4802889, [](World* w) -> Entity* {return new EntitySkeleton(w);});
        EntityList::func_46152_a("Spider", 52, 3419431, 11013646, [](World* w) -> Entity* {return new EntitySpider(w);});
        EntityList::addMapping("Giant", 53, [](World* w) -> Entity* {return new EntityGiantZombie(w);});
        EntityList::func_46152_a("Zombie", 54, 44975, 7969893, [](World* w) -> Entity* {return new EntityZombie(w);});
        EntityList::func_46152_a("Slime", 55, 5349438, 8306542, [](World* w) -> Entity* {return new EntitySlime(w);});
        EntityList::func_46152_a("Ghast", 56, 16382457, 12369084, [](World* w) -> Entity* {return new EntityGhast(w);});
        EntityList::func_46152_a("PigZombie", 57, 15373203, 5009705, [](World* w) -> Entity* {return new EntityPigZombie(w);});
        EntityList::func_46152_a("Enderman", 58, 1447446, 0, [](World* w) -> Entity* {return new EntityEnderman(w);});
        EntityList::func_46152_a("CaveSpider", 59, 803406, 11013646, [](World* w) -> Entity* {return new EntityCaveSpider(w);});
        EntityList::func_46152_a("Silverfish", 60, 7237230, 3158064, [](World* w) -> Entity* {return new EntitySilverfish(w);});
        EntityList::func_46152_a("Blaze", 61, 16167425, 16775294, [](World* w) -> Entity* {return new EntityBlaze(w);});
        EntityList::func_46152_a("LavaSlime", 62, 3407872, 16579584, [](World* w) -> Entity* {return new EntityMagmaCube(w);});
        EntityList::func_46152_a("EnderDragon", 63, 1842204, 14711290, [](World* w) -> Entity* {return new EntityDragon(w);});  // Spawn egg colors from Java 22w44a
        // Friendlies
        EntityList::func_46152_a("Pig", 90, 15771042, 14377823, [](World* w) -> Entity* {return new EntityPig(w);});
        EntityList::func_46152_a("Sheep", 91, 15198183, 16758197, [](World* w) -> Entity* {return new EntitySheep(w);});
        EntityList::func_46152_a("Cow", 92, 4470310, 10592673, [](World* w) -> Entity* {return new EntityCow(w);});
        EntityList::func_46152_a("Chicken", 93, 10592673, 16711680, [](World* w) -> Entity* {return new EntityChicken(w);});
        EntityList::func_46152_a("Squid", 94, 2243405, 7375001, [](World* w) -> Entity* {return new EntitySquid(w);});
        EntityList::func_46152_a("Wolf", 95, 14144467, 13545366, [](World* w) -> Entity* {return new EntityWolf(w);});
        EntityList::func_46152_a("MushroomCow", 96, 10489616, 12040119, [](World* w) -> Entity* {return new EntityMooshroom(w);});
        EntityList::func_46152_a("SnowMan", 97, 14283506, 8496292, [](World* w) -> Entity* {return new EntitySnowman(w);});  // Spawn egg colors from Java 22w44a
        EntityList::func_46152_a("Villager", 120, 5651507, 12422002, [](World* w) -> Entity* {return new EntityVillager(w);});
    }
}
staticRegistrar;

void EntityList::addMapping(const std::string& s, int i, EntityFactory factory)
{
    stringToClassMapping[s] = factory;
    classToStringMapping[factory] = s;
    IDtoClassMapping[i] = factory;
    classToIDMapping[factory] = i;
}

void EntityList::addAlias(const std::string& alias, const std::string& canonical)
{
    std::map<std::string, EntityFactory>::const_iterator it = stringToClassMapping.find(canonical);
    if (it != stringToClassMapping.end())
    {
        stringToClassMapping[alias] = it->second;
    }
}

void EntityList::func_46152_a(const std::string& s, int i, int j, int k, EntityFactory factory)
{
    addMapping(s, i, factory);
    field_44041_a[i] = new EntityEggInfo(i, j, k);
}

Entity* EntityList::createEntityInWorld(const std::string& s, World* world)
{
    if (BetaContent::isBetaWorld(world) && !BetaContent::isAllowedEntityName(s))
    {
        return nullptr;
    }
    if (PocketContent::isPocketWorld(world) && !PocketContent::isAllowedEntityName(s))
    {
        return nullptr;
    }
    Entity* entity = nullptr;
    std::map<std::string, EntityFactory>::const_iterator it = stringToClassMapping.find(s);
    if (it != stringToClassMapping.end())
    {
        entity = it->second(world);
    }
    return entity;
}

Entity* EntityList::createEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound, World* world)
{
    Entity* entity = createEntityInWorld(nbttagcompound->getString("id"), world);
    if (entity != nullptr)
    {
        entity->readFromNBT(nbttagcompound);
    }
    return entity;
}

Entity* EntityList::createEntity(int i, World* world)
{
    Entity* entity = nullptr;
    std::map<int, EntityFactory>::const_iterator it = IDtoClassMapping.find(i);
    if (it != IDtoClassMapping.end())
    {
        std::map<EntityFactory, std::string>::const_iterator jt = classToStringMapping.find(it->second);
        if (BetaContent::isBetaWorld(world) &&
            (jt == classToStringMapping.end() || !BetaContent::isAllowedEntityName(jt->second)))
        {
            return nullptr;
        }
        if (PocketContent::isPocketWorld(world) &&
            (jt == classToStringMapping.end() || !PocketContent::isAllowedEntityName(jt->second)))
        {
            return nullptr;
        }
        entity = it->second(world);
    }
    return entity;
}

std::string EntityList::func_44040_a(int i)
{
    std::map<int, EntityFactory>::const_iterator it = IDtoClassMapping.find(i);
    if (it != IDtoClassMapping.end())
    {
        std::map<EntityFactory, std::string>::const_iterator jt = classToStringMapping.find(it->second);
        if (jt != classToStringMapping.end())
        {
            return jt->second;
        }
    }
    return "";
}

int EntityList::getEntityID(Entity* entity)
{
    if (entity == nullptr)
    {
        return -1;
    }
    // Resolve via the entity's registered name so runtime-created factories
    // match regardless of how the entity was constructed.
    const std::string entityString = entity->getEntityString();
    if (entityString.empty())
    {
        return -1;
    }
    for (std::map<std::string, EntityFactory>::const_iterator it = stringToClassMapping.begin();
         it != stringToClassMapping.end(); ++it)
    {
        if (it->first == entityString)
        {
            std::map<EntityFactory, int>::const_iterator jt = classToIDMapping.find(it->second);
            if (jt != classToIDMapping.end())
            {
                return jt->second;
            }
        }
    }
    return -1;
}

} // namespace RevisionEngine
