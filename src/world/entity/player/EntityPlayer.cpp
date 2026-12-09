#include "world/entity/player/EntityPlayer.h"
#include "client/Minecraft.h"
#include "locale/StatCollector.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"

#include "world/entity/CombatTracker.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockBed.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/inventory/Container.h"
#include "world/inventory/ContainerPlayer.h"
#include "world/inventory/ContainerWorkbench.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/monster/EntityCreeper.h"
#include "world/entity/monster/EntityGhast.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/item/EntityMinecart.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/animal/EntityPig.h"
#include "world/entity/EntityMob.h"
#include "world/entity/animal/EntityWolf.h"
#include "world/entity/EnumStatus.h"
#include "world/entity/player/FoodStats.h"
#include "world/level/IChunkProvider.h"
#include "world/inventory/IInventory.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "stats/StatBase.h"
#include "stats/StatList.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <string>
#include <vector>

namespace RevisionEngine
{

EntityPlayer::EntityPlayer(World* world) : EntityLiving(world)
{
    entityInit();
    inventory = new InventoryPlayer(this);
    foodStats = new FoodStats();
    flyToggleTimer = 0;
    flySprintTicks = 0;
    unusedByte = 0;
    score = 0;
    isSwinging = false;
    swingProgressInt = 0;
    xpCooldown = 0;
    timeUntilPortal = 20;
    inPortal = false;
    capabilities = new PlayerCapabilities();
    speedOnGround = 0.1f;
    speedInAir = 0.02f;
    inventorySlots = new ContainerPlayer(inventory, !worldObj->multiplayerWorld);
    craftingInventory = inventorySlots;
    fishEntity = nullptr;
    yOffset = 1.62f;
    ChunkCoordinates chunkcoordinates = world->getSpawnPoint();
    setLocationAndAngles(static_cast<double>(chunkcoordinates.posX) + 0.5, chunkcoordinates.posY + 1, static_cast<double>(chunkcoordinates.posZ) + 0.5, 0.0f, 0.0f);
    entityType = "humanoid";
    field_9353_B = 180.0f;
    fireResistance = 20;
    texture = "/mob/char.png";
    applySkin();
    setEntityHealth(getMaxHealth());
    sleepTimer = 0;
    bedChunkCoordinates = nullptr;
    field_22063_x = 0.0f;
    field_22062_y = 0.0f;
    field_22061_z = 0.0f;
    playerSpawnCoordinate = nullptr;
    hasDeathPoint = false;
    deathPointX = 0;
    deathPointY = 0;
    deathPointZ = 0;
    deathPointDimension = 0;
    deathPointTime = 0;
    lastFootprintDistance = -1;
    footprintOnRight = true;
    startMinecartRidingCoordinate = nullptr;
    timeInPortal = 0.0f;
    prevTimeInPortal = 0.0f;
    playerLevel = 0;
    totalXP = 0;
    currentXP = 0.0f;
    itemInUse = nullptr;
    itemInUseCount = 0;
    field_20066_r = 0.0;
    field_20065_s = 0.0;
    field_20064_t = 0.0;
    field_20063_u = 0.0;
    field_20062_v = 0.0;
    field_20061_w = 0.0;
    username = "";
    playerCloakUrl = "";
}

void EntityPlayer::applySkin()
{
    static const char* const skins[8] = {"/mob/char.png", "/mob/char1.png", "/mob/char2.png", "/mob/char3.png", "/mob/char4.png", "/mob/char5.png", "/mob/char6.png", "/mob/char7.png"};

    int selected = skinSelection;
    if (selected < 0 && client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr)
    {
        selected = client::Minecraft::theMinecraft->gameSettings->playerSkin;
    }
    if (selected < 0)
    {
        selected = 1;
    }

    if (selected == 9 && skinSelection < 0 && client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr)
    {
        // Player-uploaded skin (%file% path).
        const std::string custom = client::Minecraft::theMinecraft->gameSettings->getSkinTexturePath();
        if (!custom.empty())
        {
            skinId = 9;
            texture = custom;
            return;
        }
        selected = 1;
    }

    if (selected >= 1 && selected <= 8)
    {
        skinId = selected;
    }
    else
    {
        const int slot = playerNumber < 0 ? 0 : playerNumber;
        skinId = (slot % 8) + 1;
    }
    texture = skins[skinId - 1];
}

void EntityPlayer::setPlayerNumber(int number)
{
    playerNumber = number < 0 ? 0 : number;
}

int EntityPlayer::getPlayerNumber() const
{
    return playerNumber;
}

void EntityPlayer::setSkinSelection(int selection)
{
    skinSelection = selection >= 0 && selection <= 9 ? selection : -1;
}

void EntityPlayer::setNetworkSkin(int skin)
{
    static const char* const skins[8] = {"/mob/char.png", "/mob/char1.png", "/mob/char2.png", "/mob/char3.png", "/mob/char4.png", "/mob/char5.png", "/mob/char6.png", "/mob/char7.png"};
    skinSelection = -1;
    skinId = skin >= 1 && skin <= 8 ? skin : 1;
    texture = skins[skinId - 1];
}

int EntityPlayer::getSkinId() const
{
    return skinId;
}

int EntityPlayer::getMaxHealth()
{
    return 20;
}

void EntityPlayer::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
    dataWatcher->addObject(17, static_cast<std::int8_t>(0));
}

ItemStack* EntityPlayer::getItemInUse()
{
    return itemInUse;
}

int EntityPlayer::func_35205_Y()
{
    return itemInUseCount;
}

bool EntityPlayer::isUsingItem()
{
    return itemInUse != nullptr;
}

int EntityPlayer::getItemInUseDuration()
{
    if (isUsingItem())
    {
        return itemInUse->getMaxItemUseDuration() - itemInUseCount;
    }
    else
    {
        return 0;
    }
}

void EntityPlayer::stopUsingItem()
{
    if (itemInUse != nullptr)
    {
        itemInUse->onPlayerStoppedUsing(worldObj, this, itemInUseCount);
    }
    clearItemInUse();
}

void EntityPlayer::clearItemInUse()
{
    itemInUse = nullptr;
    itemInUseCount = 0;
    if (!worldObj->multiplayerWorld)
    {
        setEating(false);
    }
}

bool EntityPlayer::isBlocking()
{
    return isUsingItem() && Item::itemsList[static_cast<std::size_t>(itemInUse->itemID)]->getItemUseAction(itemInUse) == EnumAction::block;
}

void EntityPlayer::onUpdate()
{
    if (itemInUse != nullptr)
    {
        ItemStack* itemstack = inventory->getCurrentItem();
        if (itemstack != itemInUse)
        {
            clearItemInUse();
        }
        else
        {
            if (itemInUseCount <= 25 && itemInUseCount % 4 == 0)
            {
                func_35201_a(itemstack, 5);
            }
            if (--itemInUseCount == 0 && !worldObj->multiplayerWorld)
            {
                func_35208_ae();
            }
        }
    }
    if (xpCooldown > 0)
    {
        xpCooldown--;
    }
    if (isPlayerSleeping())
    {
        sleepTimer++;
        if (sleepTimer > 100)
        {
            sleepTimer = 100;
        }
        if (!worldObj->multiplayerWorld)
        {
            if (!isInBed())
            {
                wakeUpPlayer(true, true, false);
            }
            else if (worldObj->isDaytime())
            {
                wakeUpPlayer(false, true, true);
            }
        }
    }
    else if (sleepTimer > 0)
    {
        sleepTimer++;
        if (sleepTimer >= 110)
        {
            sleepTimer = 0;
        }
    }
    EntityLiving::onUpdate();
    spawnSprintFootprints();
    if (!worldObj->multiplayerWorld && craftingInventory != nullptr && !craftingInventory->canInteractWith(this))
    {
        closeScreen();
        craftingInventory = inventorySlots;
    }
    if (capabilities->isFlying)
    {
        // Java keeps an (empty) obfuscated loop here.
        for (int i = 0; i < 8; i++)
        {
        }
    }
    if (isBurning() && capabilities->disableDamage)
    {
        extinguish();
    }
    field_20066_r = field_20063_u;
    field_20065_s = field_20062_v;
    field_20064_t = field_20061_w;
    double d = posX - field_20063_u;
    double d1 = posY - field_20062_v;
    double d2 = posZ - field_20061_w;
    double d3 = 10.0;
    if (d > d3)
    {
        field_20066_r = field_20063_u = posX;
    }
    if (d2 > d3)
    {
        field_20064_t = field_20061_w = posZ;
    }
    if (d1 > d3)
    {
        field_20065_s = field_20062_v = posY;
    }
    if (d < -d3)
    {
        field_20066_r = field_20063_u = posX;
    }
    if (d2 < -d3)
    {
        field_20064_t = field_20061_w = posZ;
    }
    if (d1 < -d3)
    {
        field_20065_s = field_20062_v = posY;
    }
    field_20063_u += d * 0.25;
    field_20061_w += d2 * 0.25;
    field_20062_v += d1 * 0.25;
    addStat(StatList::minutesPlayedStat, 1);
    if (ridingEntity == nullptr)
    {
        startMinecartRidingCoordinate = nullptr;
    }
    if (!worldObj->multiplayerWorld)
    {
        foodStats->onUpdate(this);
    }
}

void EntityPlayer::spawnSprintFootprints()
{
    client::Minecraft* minecraft = client::Minecraft::theMinecraft;
    if (minecraft == nullptr || minecraft->gameSettings == nullptr || !minecraft->gameSettings->showFootprint)
    {
        return;
    }
    if (worldObj == nullptr || worldObj->multiplayerWorld || !isSprinting() || !onGround)
    {
        return;
    }
    const int stepIndex = static_cast<int>(distanceWalkedModified);
    if (stepIndex == lastFootprintDistance)
    {
        return;
    }
    lastFootprintDistance = stepIndex;

    const int i = RevisionEngine::util::MathHelper::floor_double(posX);
    const int j = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY + 0.05);
    const int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->getBlockId(i, j, k) != Block::snow->blockID)
    {
        return;
    }

    footprintOnRight = !footprintOnRight;
    const float yawRadians = rotationYaw * 0.017453292f;
    const double side = (footprintOnRight ? 1.0 : -1.0) * 0.14;
    const double offsetX = -static_cast<double>(RevisionEngine::util::MathHelper::cos(yawRadians)) * side;
    const double offsetZ = -static_cast<double>(RevisionEngine::util::MathHelper::sin(yawRadians)) * side;
    const double footX = posX + offsetX;
    const double footZ = posZ + offsetZ;
    if (worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(footX), j, RevisionEngine::util::MathHelper::floor_double(footZ)) != Block::snow->blockID)
    {
        return;
    }
    worldObj->spawnFootprint(footX, static_cast<double>(j) + 0.15, footZ, rotationYaw, 0.5f);
}

void EntityPlayer::func_35201_a(ItemStack* itemstack, int i)
{
    if (itemstack->getItemUseAction() == EnumAction::drink)
    {
        worldObj->playSoundAtEntity(this, "random.drink", 0.5f, worldObj->rand->nextFloat() * 0.1f + 0.9f);
    }
    if (itemstack->getItemUseAction() == EnumAction::eat)
    {
        for (int j = 0; j < i; j++)
        {
            RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector((static_cast<double>(rand->nextFloat()) - 0.5) * 0.10000000000000001, rand->nextDouble() * 0.10000000000000001 + 0.10000000000000001, 0.0);
            vec3d->rotateAroundX((-rotationPitch * 3.141593f) / 180.0f);
            vec3d->rotateAroundY((-rotationYaw * 3.141593f) / 180.0f);
            RevisionEngine::util::Vec3D* vec3d1 = RevisionEngine::util::Vec3D::createVector((static_cast<double>(rand->nextFloat()) - 0.5) * 0.29999999999999999, static_cast<double>(-rand->nextFloat()) * 0.59999999999999998 - 0.29999999999999999, 0.59999999999999998);
            vec3d1->rotateAroundX((-rotationPitch * 3.141593f) / 180.0f);
            vec3d1->rotateAroundY((-rotationYaw * 3.141593f) / 180.0f);
            vec3d1 = vec3d1->addVector(posX, posY + static_cast<double>(getEyeHeight()), posZ);
            worldObj->spawnParticle("iconcrack_" + std::to_string(itemstack->getItem()->shiftedIndex), vec3d1->xCoord, vec3d1->yCoord, vec3d1->zCoord, vec3d->xCoord, vec3d->yCoord + 0.050000000000000003, vec3d->zCoord);
        }
        worldObj->playSoundAtEntity(this, "random.eat", 0.5f + 0.5f * static_cast<float>(rand->nextInt(2)), (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
    }
}

void EntityPlayer::func_35208_ae()
{
    if (itemInUse != nullptr)
    {
        func_35201_a(itemInUse, 16);
        int i = itemInUse->stackSize;
        ItemStack* itemstack = itemInUse->onFoodEaten(worldObj, this);
        if (itemstack != itemInUse || itemstack != nullptr && itemstack->stackSize != i)
        {
            inventory->mainInventory[inventory->currentItem] = itemstack;
            if (itemstack->stackSize == 0)
            {
                inventory->mainInventory[inventory->currentItem] = nullptr;
            }
        }
        clearItemInUse();
    }
}

void EntityPlayer::handleHealthUpdate(std::int8_t byte0)
{
    if (byte0 == 9)
    {
        func_35208_ae();
    }
    else
    {
        EntityLiving::handleHealthUpdate(byte0);
    }
}

bool EntityPlayer::isMovementBlocked()
{
    return getEntityHealth() <= 0 || isPlayerSleeping();
}

void EntityPlayer::closeScreen()
{
    craftingInventory = inventorySlots;
}

void EntityPlayer::updateCloak()
{
    /*playerCloakUrl = "http://s3.amazonaws.com/MinecraftCloaks/" + username + ".png";
    cloakUrl = playerCloakUrl;*/
}

void EntityPlayer::updateRidden()
{
    double d = posX;
    double d1 = posY;
    double d2 = posZ;
    EntityLiving::updateRidden();
    prevCameraYaw = cameraYaw;
    cameraYaw = 0.0f;
    addMountedMovementStat(posX - d, posY - d1, posZ - d2);
}

void EntityPlayer::preparePlayerToSpawn()
{
    yOffset = 1.62f;
    setSize(0.6f, 1.8f);
    Entity::preparePlayerToSpawn();
    setEntityHealth(getMaxHealth());
    deathTime = 0;
}

int EntityPlayer::func_35202_aE()
{
    // Beta 1.7.3 and Pocket advances the swing for eight ticks.
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        return 8;
    }
    if (isPotionActive(Potion::digSpeed))
    {
        return 6 - (1 + getActivePotionEffect(Potion::digSpeed)->getAmplifier()) * 1;
    }
    if (isPotionActive(Potion::digSlowdown))
    {
        return 6 + (1 + getActivePotionEffect(Potion::digSlowdown)->getAmplifier()) * 2;
    }
    else
    {
        return 6;
    }
}

void EntityPlayer::updateEntityActionState()
{
    int i = func_35202_aE();
    if (isSwinging)
    {
        swingProgressInt++;
        if (swingProgressInt >= i)
        {
            swingProgressInt = 0;
            isSwinging = false;
        }
    }
    else
    {
        swingProgressInt = 0;
    }
    swingProgress = static_cast<float>(swingProgressInt) / static_cast<float>(i);
}

void EntityPlayer::onLivingUpdate()
{
    if (flyToggleTimer > 0)
    {
        flyToggleTimer--;
    }
    if (worldObj->difficultySetting == 0 && getEntityHealth() < getMaxHealth() && (ticksExisted % 20) * 12 == 0)
    {
        heal(1);
    }
    inventory->decrementAnimations();
    prevCameraYaw = cameraYaw;
    EntityLiving::onLivingUpdate();
    landMovementFactor = speedOnGround;
    jumpMovementFactor = speedInAir;
    if (isSprinting())
    {
        landMovementFactor += static_cast<float>(static_cast<double>(speedOnGround) * 0.29999999999999999);
        jumpMovementFactor += static_cast<float>(static_cast<double>(speedInAir) * 0.29999999999999999);
    }
    float f = RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
    float f1 = static_cast<float>(std::atan(-motionY * 0.20000000298023224)) * 15.0f;
    if (f > 0.1f)
    {
        f = 0.1f;
    }
    if (!onGround || getEntityHealth() <= 0)
    {
        f = 0.0f;
    }
    if (onGround || getEntityHealth() <= 0)
    {
        f1 = 0.0f;
    }
    cameraYaw += (f - cameraYaw) * 0.4f;
    cameraPitch += (f1 - cameraPitch) * 0.8f;
    if (getEntityHealth() > 0)
    {
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->expand(1.0, 0.0, 1.0));
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            Entity* entity = list[i];
            if (!entity->isDead)
            {
                collideWithPlayer(entity);
            }
        }
    }
}

void EntityPlayer::collideWithPlayer(Entity* entity)
{
    entity->onCollideWithPlayer(this);
}

int EntityPlayer::getScore()
{
    return score;
}

void EntityPlayer::onDeath(DamageSource* damagesource)
{
    if (worldObj != nullptr)
    {
        hasDeathPoint = true;
        deathPointX = RevisionEngine::util::MathHelper::floor_double(posX);
        deathPointY = RevisionEngine::util::MathHelper::floor_double(posY);
        deathPointZ = RevisionEngine::util::MathHelper::floor_double(posZ);
        deathPointDimension = dimension;
        deathPointTime = worldObj->getWorldTime();
    }
    // Java 1.5.2 EntityPlayerMP.onDeath: broadcast the combat-tracker death
    // message before anything else.
    if (!worldObj->multiplayerWorld && combatTracker != nullptr)
    {
        client::Minecraft::theMinecraft->broadcastChatMessage(combatTracker->getDeathMessage());
    }
    EntityLiving::onDeath(damagesource);
    setSize(0.2f, 0.2f);
    setPosition(posX, posY, posZ);
    motionY = 0.10000000149011612;
    if (username == "Notch")
    {
        dropPlayerItemWithRandomChoice(new ItemStack(Item::appleRed, 1), true);
    }
    if (worldObj == nullptr || worldObj->getWorldInfo() == nullptr || !worldObj->getWorldInfo()->getGameRules()->getGameRuleBooleanValue("keepInventory"))
    {
        inventory->dropAllItems();
    }
    if (damagesource != nullptr)
    {
        motionX = -RevisionEngine::util::MathHelper::cos(((attackedAtYaw + rotationYaw) * 3.141593f) / 180.0f) * 0.1f;
        motionZ = -RevisionEngine::util::MathHelper::sin(((attackedAtYaw + rotationYaw) * 3.141593f) / 180.0f) * 0.1f;
    }
    else
    {
        motionX = 0.0;
        motionZ = 0.0;
    }
    yOffset = 0.1f;
    addStat(StatList::deathsStat, 1);
}

void EntityPlayer::addToPlayerScore(Entity* entity, int i)
{
    score += i;
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        addStat(StatList::playerKillsStat, 1);
    }
    else
    {
        addStat(StatList::mobKillsStat, 1);
    }
}

int EntityPlayer::decreaseAirSupply(int i)
{
    int j = EnchantmentHelper::getRespiration(inventory);
    if (j > 0 && rand->nextInt(j + 1) > 0)
    {
        return i;
    }
    else
    {
        return EntityLiving::decreaseAirSupply(i);
    }
}

float EntityPlayer::getCurrentPlayerStrVsBlock(Block* block)
{
    float f = inventory->getStrVsBlock(block);
    float f1 = f;
    int i = EnchantmentHelper::getEfficiencyModifier(inventory);
    if (i > 0 && inventory->canHarvestBlock(block))
    {
        f1 += i * i + 1;
    }
    if (isPotionActive(Potion::digSpeed))
    {
        f1 *= 1.0f + static_cast<float>(getActivePotionEffect(Potion::digSpeed)->getAmplifier() + 1) * 0.2f;
    }
    if (isPotionActive(Potion::digSlowdown))
    {
        f1 *= 1.0f - static_cast<float>(getActivePotionEffect(Potion::digSlowdown)->getAmplifier() + 1) * 0.2f;
    }
    if (isInsideOfMaterial(Material::water) && !EnchantmentHelper::getAquaAffinityModifier(inventory))
    {
        f1 /= 5.0f;
    }
    if (!onGround)
    {
        f1 /= 5.0f;
    }
    return f1;
}

bool EntityPlayer::canHarvestBlock(Block* block)
{
    return inventory->canHarvestBlock(block);
}

void EntityPlayer::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::readEntityFromNBT(nbttagcompound);
    nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Inventory");
    inventory->readFromNBT(nbttaglist);
    dimension = nbttagcompound->getInteger("Dimension");
    sleeping = nbttagcompound->getBoolean("Sleeping");
    sleepTimer = nbttagcompound->getShort("SleepTimer");
    currentXP = nbttagcompound->getFloat("XpP");
    playerLevel = nbttagcompound->getInteger("XpLevel");
    totalXP = nbttagcompound->getInteger("XpTotal");
    if (sleeping)
    {
        bedChunkCoordinates = new ChunkCoordinates(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ));
        wakeUpPlayer(true, true, false);
    }
    if (nbttagcompound->hasKey("SpawnX") && nbttagcompound->hasKey("SpawnY") && nbttagcompound->hasKey("SpawnZ"))
    {
        playerSpawnCoordinate = new ChunkCoordinates(nbttagcompound->getInteger("SpawnX"), nbttagcompound->getInteger("SpawnY"), nbttagcompound->getInteger("SpawnZ"));
    }
    foodStats->readStatsFromNBT(nbttagcompound);
    capabilities->readCapabilitiesFromNBT(nbttagcompound);
}

void EntityPlayer::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setTag("Inventory", inventory->writeToNBT(new nbt::NBTTagList()));
    nbttagcompound->setInteger("Dimension", dimension);
    nbttagcompound->setBoolean("Sleeping", sleeping);
    nbttagcompound->setShort("SleepTimer", static_cast<std::int16_t>(sleepTimer));
    nbttagcompound->setFloat("XpP", currentXP);
    nbttagcompound->setInteger("XpLevel", playerLevel);
    nbttagcompound->setInteger("XpTotal", totalXP);
    if (playerSpawnCoordinate != nullptr)
    {
        nbttagcompound->setInteger("SpawnX", playerSpawnCoordinate->posX);
        nbttagcompound->setInteger("SpawnY", playerSpawnCoordinate->posY);
        nbttagcompound->setInteger("SpawnZ", playerSpawnCoordinate->posZ);
    }
    foodStats->writeStatsToNBT(nbttagcompound);
    capabilities->writeCapabilitiesToNBT(nbttagcompound);
}

void EntityPlayer::displayGUIChest(IInventory* iinventory)
{
    (void)iinventory;
}

void EntityPlayer::displayGUIEnchantment(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
}

void EntityPlayer::displayGUIFurnace(IInventory* iinventory)
{
    (void)iinventory;
}

void EntityPlayer::displayStonecutterGUI(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
}

void EntityPlayer::displayGUIDispenser(IInventory* iinventory)
{
    (void)iinventory;
}

void EntityPlayer::displayGUIEditSign(TileEntitySign* tileentitysign)
{
    (void)tileentitysign;
}

void EntityPlayer::displayGUIBrewingStand(IInventory* iinventory)
{
    (void)iinventory;
}

void EntityPlayer::displayWorkbenchGUI(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
}

void EntityPlayer::onItemPickup(Entity* entity, int i)
{
    (void)entity;
    (void)i;
}

void EntityPlayer::dropCurrentItem()
{
    dropPlayerItemWithRandomChoice(inventory->decrStackSize(inventory->currentItem, 1), false);
}

void EntityPlayer::dropPlayerItem(ItemStack* itemstack)
{
    dropPlayerItemWithRandomChoice(itemstack, false);
}

void EntityPlayer::dropPlayerItemWithRandomChoice(ItemStack* itemstack, bool flag)
{
    if (itemstack == nullptr)
    {
        return;
    }
    EntityItem* entityitem = new EntityItem(worldObj, posX, (posY - 0.30000001192092896) + getEyeHeight(), posZ, itemstack);
    entityitem->delayBeforeCanPickup = 40;
    if (capabilities->disableDamage)
    {
        entityitem->setAgeToCreativeDespawnTime();
    }
    float f = 0.1f;
    (void)f;
    if (flag)
    {
        float f2 = rand->nextFloat() * 0.5f;
        float f4 = rand->nextFloat() * 3.141593f * 2.0f;
        entityitem->motionX = -RevisionEngine::util::MathHelper::sin(f4) * f2;
        entityitem->motionZ = RevisionEngine::util::MathHelper::cos(f4) * f2;
        entityitem->motionY = 0.20000000298023224;
    }
    else
    {
        float f1 = 0.3f;
        entityitem->motionX = -RevisionEngine::util::MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f1;
        entityitem->motionZ = RevisionEngine::util::MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f1;
        entityitem->motionY = -RevisionEngine::util::MathHelper::sin((rotationPitch / 180.0f) * 3.141593f) * f1 + 0.1f;
        f1 = 0.02f;
        float f3 = rand->nextFloat() * 3.141593f * 2.0f;
        f1 *= rand->nextFloat();
        entityitem->motionX += cos(f3) * static_cast<double>(f1);
        entityitem->motionY += (rand->nextFloat() - rand->nextFloat()) * 0.1f;
        entityitem->motionZ += sin(f3) * static_cast<double>(f1);
    }
    joinEntityItemWithWorld(entityitem);
    addStat(StatList::dropStat, 1);
}

void EntityPlayer::joinEntityItemWithWorld(EntityItem* entityitem)
{
    worldObj->spawnEntityInWorld(entityitem);
}

float EntityPlayer::getEyeHeight()
{
    return 0.12f;
}

void EntityPlayer::resetHeight()
{
    yOffset = 1.62f;
}

bool EntityPlayer::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (capabilities->disableDamage && !damagesource->canHarmInCreative())
    {
        return false;
    }
    entityAge = 0;
    if (getEntityHealth() <= 0)
    {
        return false;
    }
    if (isPlayerSleeping() && !worldObj->multiplayerWorld)
    {
        wakeUpPlayer(true, true, false);
    }
    Entity* entity = damagesource->getEntity();
    if (dynamic_cast<EntityMob*>(entity) != nullptr || dynamic_cast<EntityArrow*>(entity) != nullptr)
    {
        if (worldObj->difficultySetting == 0)
        {
            i = 0;
        }
        if (worldObj->difficultySetting == 1)
        {
            i = i / 2 + 1;
        }
        if (worldObj->difficultySetting == 3)
        {
            i = (i * 3) / 2;
        }
    }
    if (i == 0)
    {
        return false;
    }
    Entity* entity1 = damagesource->getSourceOfDamage();
    if (entity1 != nullptr)
    {
        EntityArrow* entityarrow = dynamic_cast<EntityArrow*>(entity1);
        if (entityarrow != nullptr)
        {
            EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entityarrow->getShootingEntity());
            if (entityliving != nullptr)
            {
                alertWolves(entityliving, false);
            }
        }
        else if (dynamic_cast<EntityLiving*>(entity) != nullptr)
        {
            alertWolves(static_cast<EntityLiving*>(entity), false);
        }
    }
    addStat(StatList::damageTakenStat, i);
    return EntityLiving::attackEntityFrom(damagesource, i);
}

void EntityPlayer::alertWolves(EntityLiving* entityliving, bool flag)
{
    if (dynamic_cast<EntityCreeper*>(entityliving) != nullptr || dynamic_cast<EntityGhast*>(entityliving) != nullptr)
    {
        return;
    }
    EntityWolf* entitywolf = dynamic_cast<EntityWolf*>(entityliving);
    if (entitywolf != nullptr && entitywolf->isTamed() && entitywolf->getOwnerName().compare(username) == 0)
    {
        return;
    }
    if (dynamic_cast<EntityPlayer*>(entityliving) != nullptr && !isPVPEnabled())
    {
        return;
    }
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(posX, posY, posZ, posX + 1.0, posY + 1.0, posZ + 1.0)->expand(16.0, 4.0, 16.0);
    std::vector<Entity*>& list = worldObj->loadedEntityList;
    for (std::size_t l = 0; l < list.size(); l++)
    {
        Entity* entity1 = list[l];
        EntityWolf* entitywolf1 = dynamic_cast<EntityWolf*>(entity1);
        if (entitywolf1 == nullptr)
        {
            continue;
        }
        if (!entitywolf1->boundingBox->intersectsWith(*axisalignedbb))
        {
            continue;
        }
        if (entitywolf1->isTamed() && entitywolf1->getEntityToAttack() == nullptr &&
            entitywolf1->getOwnerName().compare(username) == 0 && (!flag || !entitywolf1->isSitting()))
        {
            entitywolf1->setIsSitting(false);
            entitywolf1->setEntityToAttack(entityliving);
        }
    }
}

int EntityPlayer::applyPotionDamageCalculations(DamageSource* damagesource, int i)
{
    int j = EntityLiving::applyPotionDamageCalculations(damagesource, i);
    if (j <= 0)
    {
        return 0;
    }
    int k = EnchantmentHelper::getEnchantmentModifierDamage(inventory, damagesource);
    if (k > 20)
    {
        k = 20;
    }
    if (k > 0 && k <= 20)
    {
        int l = 25 - k;
        int i1 = j * l + carryoverDamage;
        j = i1 / 25;
        carryoverDamage = i1 % 25;
    }
    return j;
}

bool EntityPlayer::isPVPEnabled()
{
    return false;
}

void EntityPlayer::func_40125_g(int i)
{
    inventory->damageArmor(i);
}

int EntityPlayer::getTotalArmorValue()
{
    return inventory->getTotalArmorValue();
}

void EntityPlayer::damageEntity(DamageSource* damagesource, int i)
{
    if (!damagesource->isUnblockable() && isBlocking())
    {
        i = 1 + (i >> 1);
    }
    i = applyArmorCalculations(damagesource, i);
    i = applyPotionDamageCalculations(damagesource, i);
    addExhaustion(damagesource->getHungerDamage());
    int j = health;
    health -= i;
    // Java 1.5.2: every applied hit is recorded in the combat tracker.
    combatTracker->recordDamage(damagesource, j, i);
}

void EntityPlayer::useCurrentItemOnEntity(Entity* entity)
{
    if (entity->interact(this))
    {
        return;
    }
    ItemStack* itemstack = getCurrentEquippedItem();
    if (itemstack != nullptr && dynamic_cast<EntityLiving*>(entity) != nullptr)
    {
        const int countBefore = itemstack->stackSize;
        itemstack->useItemOnEntity(static_cast<EntityLiving*>(entity));
        if (capabilities != nullptr && capabilities->depleteBuckets)
        {
            itemstack->stackSize = countBefore;
        }
        if (itemstack->stackSize <= 0)
        {
            itemstack->onItemDestroyedByUse(this);
            destroyCurrentEquippedItem();
        }
    }
}

ItemStack* EntityPlayer::getCurrentEquippedItem()
{
    return inventory->getCurrentItem();
}

void EntityPlayer::destroyCurrentEquippedItem()
{
    inventory->setInventorySlotContents(inventory->currentItem, nullptr);
}

double EntityPlayer::getYOffset()
{
    return static_cast<double>(yOffset - 0.5f);
}

void EntityPlayer::swingItem()
{
    if (!isSwinging || swingProgressInt >= func_35202_aE() / 2 || swingProgressInt < 0)
    {
        swingProgressInt = -1;
        isSwinging = true;
    }
}

void EntityPlayer::attackTargetEntityWithCurrentItem(Entity* entity)
{
    // Java 1.5.2 EntityPlayer.java:1133 wraps this body in
    // if (entity.canAttackWithItem()) { if (!entity.func_85031_j(this)) { ... } }.
    // func_85031_j lets hanging entities (item frames) destroy themselves here,
    // so the tool is not charged and no hit particles are spawned.
    if (!entity->canAttackWithItem() || entity->func_85031_j(this))
    {
        return;
    }
    int i = inventory->getDamageVsEntity(entity);
    if (isPotionActive(Potion::damageBoost))
    {
        i += 3 << getActivePotionEffect(Potion::damageBoost)->getAmplifier();
    }
    if (isPotionActive(Potion::weakness))
    {
        i -= 2 << getActivePotionEffect(Potion::weakness)->getAmplifier();
    }
    int j = 0;
    int k = 0;
    EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
    if (entityliving != nullptr)
    {
        k = EnchantmentHelper::getEnchantmentModifierLiving(inventory, entityliving);
        j += EnchantmentHelper::getKnockbackModifier(inventory, entityliving);
    }
    if (isSprinting())
    {
        j++;
    }
    if (i > 0 || k > 0)
    {
        bool flag = !BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj) && fallDistance > 0.0f && !onGround && !isOnLadder() && !isInWater() && !isPotionActive(Potion::blindness) && ridingEntity == nullptr && entityliving != nullptr;
        if (flag)
        {
            i += rand->nextInt(i / 2 + 2);
        }
        i += k;
        bool flag1 = entity->attackEntityFrom(DamageSource::causePlayerDamage(this), i);
        if (flag1)
        {
            if (j > 0)
            {
                entity->addVelocity(-RevisionEngine::util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f) * static_cast<float>(j) * 0.5f, 0.10000000000000001, RevisionEngine::util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f) * static_cast<float>(j) * 0.5f);
                motionX *= 0.59999999999999998;
                motionZ *= 0.59999999999999998;
                setSprinting(false);
            }
            if (flag)
            {
                onCriticalHit(entity);
            }
            if (k > 0)
            {
                func_40183_c(entity);
            }
            if (i >= 18)
            {
                triggerAchievement(AchievementList::overkill);
            }
        }
        ItemStack* itemstack = getCurrentEquippedItem();
        if ((flag1 || worldObj->multiplayerWorld) && itemstack != nullptr && entityliving != nullptr)
        {
            itemstack->hitEntity(entityliving, this);
            if (itemstack->stackSize <= 0)
            {
                itemstack->onItemDestroyedByUse(this);
                destroyCurrentEquippedItem();
            }
        }
        if (entityliving != nullptr)
        {
            if (entity->isEntityAlive())
            {
                alertWolves(entityliving, true);
            }
            addStat(StatList::damageDealtStat, i);
            int l = EnchantmentHelper::getFireAspectModifier(inventory, entityliving);
            if (l > 0 && (!usesConsoleInteractions() || flag1))
            {
                entity->setFire(l * 4);
            }
        }
        addExhaustion(0.3f);
    }
}

void EntityPlayer::onCriticalHit(Entity* entity)
{
    (void)entity;
}

void EntityPlayer::func_40183_c(Entity* entity)
{
    (void)entity;
}

void EntityPlayer::respawnPlayer()
{
}

void EntityPlayer::onItemStackChanged(ItemStack* itemstack)
{
    (void)itemstack;
}

bool EntityPlayer::isEntityInsideOpaqueBlock()
{
    return !sleeping && Entity::isEntityInsideOpaqueBlock();
}

EnumStatus EntityPlayer::sleepInBedAt(int i, int j, int k)
{
    if (!worldObj->multiplayerWorld)
    {
        if (isPlayerSleeping() || !isEntityAlive())
        {
            return EnumStatus::OTHER_PROBLEM;
        }
        if (worldObj->worldProvider->isAlternateDimension)
        {
            return EnumStatus::NOT_POSSIBLE_HERE;
        }
        if (worldObj->isDaytime())
        {
            return EnumStatus::NOT_POSSIBLE_NOW;
        }
        if (std::abs(posX - static_cast<double>(i)) > 3.0 || std::abs(posY - static_cast<double>(j)) > 2.0 || std::abs(posZ - static_cast<double>(k)) > 3.0)
        {
            return EnumStatus::TOO_FAR_AWAY;
        }
        // Beta 1.7.3 has no nearby-monster safety check.
        if (!BetaContent::isBetaWorld(worldObj))
        {
            double d = 8.0;
            double d1 = 5.0;
            std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityMob>(RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(i) - d, static_cast<double>(j) - d1, static_cast<double>(k) - d, static_cast<double>(i) + d, static_cast<double>(j) + d1, static_cast<double>(k) + d));
            if (!list.empty())
            {
                return EnumStatus::NOT_SAFE;
            }
        }
    }
    setSize(0.2f, 0.2f);
    yOffset = 0.2f;
    if (worldObj->blockExists(i, j, k))
    {
        int l = worldObj->getBlockMetadata(i, j, k);
        int i1 = BlockBed::getDirectionFromMetadata(l);
        float f = 0.5f;
        float f1 = 0.5f;
        switch (i1)
        {
            case 0:
                f1 = 0.9f;
                break;
            case 2:
                f1 = 0.1f;
                break;
            case 1:
                f = 0.1f;
                break;
            case 3:
                f = 0.9f;
                break;
        }
        func_22052_e(i1);
        setPosition(static_cast<float>(i) + f, static_cast<float>(j) + 0.9375f, static_cast<float>(k) + f1);
    }
    else
    {
        setPosition(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.9375f, static_cast<float>(k) + 0.5f);
    }
    sleeping = true;
    sleepTimer = 0;
    bedChunkCoordinates = new ChunkCoordinates(i, j, k);
    motionX = motionZ = motionY = 0.0;
    if (!worldObj->multiplayerWorld)
    {
        worldObj->updateAllPlayersSleepingFlag();
    }
    return EnumStatus::OK;
}

void EntityPlayer::func_22052_e(int i)
{
    field_22063_x = 0.0f;
    field_22061_z = 0.0f;
    switch (i)
    {
        case 0:
            field_22061_z = -1.8f;
            break;
        case 2:
            field_22061_z = 1.8f;
            break;
        case 1:
            field_22063_x = 1.8f;
            break;
        case 3:
            field_22063_x = -1.8f;
            break;
    }
}

void EntityPlayer::wakeUpPlayer(bool flag, bool flag1, bool flag2)
{
    setSize(0.6f, 1.8f);
    resetHeight();
    ChunkCoordinates* chunkcoordinates = bedChunkCoordinates;
    ChunkCoordinates* chunkcoordinates1 = bedChunkCoordinates;
    (void)chunkcoordinates1;
    if (chunkcoordinates != nullptr && worldObj->getBlockId(chunkcoordinates->posX, chunkcoordinates->posY, chunkcoordinates->posZ) == Block::bed->blockID)
    {
        BlockBed::setBedOccupied(worldObj, chunkcoordinates->posX, chunkcoordinates->posY, chunkcoordinates->posZ, false);
        ChunkCoordinates* chunkcoordinates2 = BlockBed::getNearestEmptyChunkCoordinates(worldObj, chunkcoordinates->posX, chunkcoordinates->posY, chunkcoordinates->posZ, 0);
        if (chunkcoordinates2 == nullptr)
        {
            chunkcoordinates2 = new ChunkCoordinates(chunkcoordinates->posX, chunkcoordinates->posY + 1, chunkcoordinates->posZ);
        }
        setPosition(static_cast<float>(chunkcoordinates2->posX) + 0.5f, static_cast<float>(chunkcoordinates2->posY) + yOffset + 0.1f, static_cast<float>(chunkcoordinates2->posZ) + 0.5f);
    }
    sleeping = false;
    if (!worldObj->multiplayerWorld && flag1)
    {
        worldObj->updateAllPlayersSleepingFlag();
    }
    if (flag)
    {
        sleepTimer = 0;
    }
    else
    {
        sleepTimer = 100;
    }
    if (flag2)
    {
        setPlayerSpawnCoordinate(bedChunkCoordinates);
    }
}

bool EntityPlayer::isInBed()
{
    return worldObj->getBlockId(bedChunkCoordinates->posX, bedChunkCoordinates->posY, bedChunkCoordinates->posZ) == Block::bed->blockID;
}

ChunkCoordinates* EntityPlayer::verifyRespawnCoordinates(World* world, ChunkCoordinates* chunkcoordinates)
{
    IChunkProvider* ichunkprovider = world->getIChunkProvider();
    ichunkprovider->loadChunk((chunkcoordinates->posX - 3) >> 4, (chunkcoordinates->posZ - 3) >> 4);
    ichunkprovider->loadChunk((chunkcoordinates->posX + 3) >> 4, (chunkcoordinates->posZ - 3) >> 4);
    ichunkprovider->loadChunk((chunkcoordinates->posX - 3) >> 4, (chunkcoordinates->posZ + 3) >> 4);
    ichunkprovider->loadChunk((chunkcoordinates->posX + 3) >> 4, (chunkcoordinates->posZ + 3) >> 4);
    if (world->getBlockId(chunkcoordinates->posX, chunkcoordinates->posY, chunkcoordinates->posZ) != Block::bed->blockID)
    {
        return nullptr;
    }
    else
    {
        return BlockBed::getNearestEmptyChunkCoordinates(world, chunkcoordinates->posX, chunkcoordinates->posY, chunkcoordinates->posZ, 0);
    }
}

float EntityPlayer::getBedOrientationInDegrees()
{
    if (bedChunkCoordinates != nullptr)
    {
        int i = worldObj->getBlockMetadata(bedChunkCoordinates->posX, bedChunkCoordinates->posY, bedChunkCoordinates->posZ);
        int j = BlockBed::getDirectionFromMetadata(i);
        switch (j)
        {
            case 0:
                return 90.0f;
            case 1:
                return 0.0f;
            case 2:
                return 270.0f;
            case 3:
                return 180.0f;
        }
    }
    return 0.0f;
}

bool EntityPlayer::isPlayerSleeping()
{
    return sleeping;
}

bool EntityPlayer::isPlayerFullyAsleep()
{
    return sleeping && sleepTimer >= 100;
}

int EntityPlayer::getSleepTimer()
{
    return sleepTimer;
}

void EntityPlayer::addChatMessage(const std::string& s)
{
    (void)s;
}

void EntityPlayer::sendPlayerAbilities()
{
    // Base player has no network handler; the SP subclass pushes capabilities
    // into the local player, and a future MP subclass would packet them out
    // (EntityPlayerMP.sendPlayerAbilities → Packet202PlayerAbilities).
}

void EntityPlayer::setHealth(int i)
{
    setEntityHealth(i);
}

void EntityPlayer::setXPStats(float, int, int)
{
}

ChunkCoordinates* EntityPlayer::getPlayerSpawnCoordinate()
{
    return playerSpawnCoordinate;
}

void EntityPlayer::setPlayerSpawnCoordinate(ChunkCoordinates* chunkcoordinates)
{
    if (chunkcoordinates != nullptr)
    {
        playerSpawnCoordinate = new ChunkCoordinates(*chunkcoordinates);
    }
    else
    {
        playerSpawnCoordinate = nullptr;
    }
}

void EntityPlayer::triggerAchievement(StatBase* statbase)
{
    addStat(statbase, 1);
}

void EntityPlayer::addStat(StatBase* statbase, int i)
{
    (void)statbase;
    (void)i;
}

void EntityPlayer::jump()
{
    // A jump input can still be held on the tick that enables flight.
    if (capabilities != nullptr && capabilities->isFlying)
    {
        return;
    }
    EntityLiving::jump();
    addStat(StatList::jumpStat, 1);
    if (isSprinting())
    {
        addExhaustion(0.8f);
    }
    else
    {
        addExhaustion(0.2f);
    }
}

void EntityPlayer::moveEntityWithHeading(float f, float f1)
{
    double d = posX;
    double d1 = posY;
    double d2 = posZ;
    if (capabilities->isFlying)
    {
        if (usesConsoleFlight())
        {
            // Console drives the sprint view-flight from the raw forward stick (input->ya),
            // not the 45-degree snapped travel input (xxa/yya).
            float fwd = rawMoveForward;
            float f9 = RevisionEngine::util::MathHelper::sqrt_float(f * f + f1 * f1);
            if (f9 > 1.0f)
            {
                f /= f9;
                f1 /= f9;
                f9 = 1.0f;
            }
            double d3 = motionY;
            motionY = 0.0;
            float f10 = 0.0f;
            if (isSprinting())
            {
                // Console squares the sprint ramp before clamping.
                float scale = static_cast<float>(flySprintTicks) / 10.0f;
                scale *= scale;
                if (scale > 1.0f) scale = 1.0f;
                f10 = scale;
            }
            // Holding jump boosts the flight speed by 30%
            const float speedBoost = isJumping ? 1.3f : 1.0f;
            if (isSprinting() && f9 > 0.01f)
            {
                float f14 = (rotationYaw * 3.141593f) / 180.0f;
                float f15 = (rotationPitch * 3.141593f) / 180.0f;
                float f16 = RevisionEngine::util::MathHelper::cos(f15);
                // Keep a horizontal component so a near-vertical view can never produce pure vertical flight.
                // Floor it at the speed the player would have sprinting on the ground.
                float groundSprintSpeed = (speedOnGround * 1.3f) / (1.0f - 0.5460001f);
                if (f16 < groundSprintSpeed)
                {
                    f16 = groundSprintSpeed;
                }
                f16 *= speedBoost;
                float target = (fwd > 1.0f ? 1.0f : (fwd < -1.0f ? -1.0f : fwd));
                float curSpeed = RevisionEngine::util::MathHelper::sqrt_float(static_cast<float>(motionX * motionX + motionZ * motionZ));
                float hSpeed = curSpeed + (target - curSpeed) * f10;
                if (isInWater() || handleLavaMovement())
                {
                    const float baseSpeed = f9 * 0.22f * speedBoost;
                    if (hSpeed < baseSpeed)
                    {
                        hSpeed = baseSpeed;
                    }
                }
                motionX = hSpeed * -RevisionEngine::util::MathHelper::sin(f14) * f16;
                motionZ = hSpeed * RevisionEngine::util::MathHelper::cos(f14) * f16;
                motionY = target * f10 * -RevisionEngine::util::MathHelper::sin(f15) * speedBoost;
                moveEntity(motionX, motionY + d3, motionZ);
                motionX *= 0.91;
                motionZ *= 0.91;
                motionY = 0.0;
            }
            else
            {
                if (f9 > 0.01f)
                {
                    float f14 = (rotationYaw * 3.141593f) / 180.0f;
                    motionX = (f * RevisionEngine::util::MathHelper::cos(f14) - f1 * RevisionEngine::util::MathHelper::sin(f14)) * 0.22f * speedBoost;
                    motionZ = (f1 * RevisionEngine::util::MathHelper::cos(f14) + f * RevisionEngine::util::MathHelper::sin(f14)) * 0.22f * speedBoost;
                    motionY = d3;
                }
                else
                {
                    motionX *= 0.8;
                    motionZ *= 0.8;
                    motionY = d3;
                }
                moveEntity(motionX, motionY, motionZ);
                motionX *= 0.91;
                motionZ *= 0.91;
                // Console clears yd after the flight move, so vertical velocity is constant.
                motionY = 0.0;
            }
            field_705_Q = field_704_R;
            double d4 = posX - prevPosX;
            double d5 = posZ - prevPosZ;
            float f18 = RevisionEngine::util::MathHelper::sqrt_double(d4 * d4 + d5 * d5) * 4.0f;
            if (f18 > 1.0f)
            {
                f18 = 1.0f;
            }
            field_704_R += (f18 - field_704_R) * 0.4f;
            field_703_S += field_704_R;
            fallDistance = 0.0f;
        }
        else
        {
            double d3 = motionY;
            float f2 = jumpMovementFactor;
            jumpMovementFactor = isSprinting() ? 0.05f * 1.3f : 0.05f;
            EntityLiving::moveEntityWithHeading(f, f1);
            motionY = d3 * 0.59999999999999998;
            jumpMovementFactor = f2;
        }
    }
    else
    {
        EntityLiving::moveEntityWithHeading(f, f1);
    }
    addMovementStat(posX - d, posY - d1, posZ - d2);
}

bool EntityPlayer::usesConsoleInteractions() const
{
    return client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && client::Minecraft::theMinecraft->gameSettings->interactionStyle == 1;
}

bool EntityPlayer::usesConsoleFlight() const
{
    return client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && client::Minecraft::theMinecraft->gameSettings->flightStyle == 1;
}

void EntityPlayer::addMovementStat(double d, double d1, double d2)
{
    if (ridingEntity != nullptr)
    {
        return;
    }
    if (isInsideOfMaterial(Material::water))
    {
        int i = static_cast<int>(std::round(RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2) * 100.0f));
        if (i > 0)
        {
            addStat(StatList::distanceDoveStat, i);
            addExhaustion(0.015f * static_cast<float>(i) * 0.01f);
        }
    }
    else if (isInWater())
    {
        int j = static_cast<int>(std::round(RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2) * 100.0f));
        if (j > 0)
        {
            addStat(StatList::distanceSwumStat, j);
            addExhaustion(0.015f * static_cast<float>(j) * 0.01f);
        }
    }
    else if (isOnLadder())
    {
        if (d1 > 0.0)
        {
            addStat(StatList::distanceClimbedStat, static_cast<int>(std::round(d1 * 100.0)));
        }
    }
    else if (onGround)
    {
        int k = static_cast<int>(std::round(RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2) * 100.0f));
        if (k > 0)
        {
            addStat(StatList::distanceWalkedStat, k);
            if (isSprinting())
            {
                addExhaustion(0.09999999f * static_cast<float>(k) * 0.01f);
            }
            else
            {
                addExhaustion(0.01f * static_cast<float>(k) * 0.01f);
            }
        }
    }
    else
    {
        int l = static_cast<int>(std::round(RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2) * 100.0f));
        if (l > 25)
        {
            addStat(StatList::distanceFlownStat, l);
        }
    }
}

void EntityPlayer::addMountedMovementStat(double d, double d1, double d2)
{
    if (ridingEntity != nullptr)
    {
        int i = static_cast<int>(std::round(RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2) * 100.0f));
        if (i > 0)
        {
            if (dynamic_cast<EntityMinecart*>(ridingEntity) != nullptr)
            {
                addStat(StatList::distanceByMinecartStat, i);
                if (startMinecartRidingCoordinate == nullptr)
                {
                    startMinecartRidingCoordinate = new ChunkCoordinates(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ));
                }
                else if (startMinecartRidingCoordinate->getSqDistanceTo(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ)) >= 1000.0)
                {
                    addStat(AchievementList::onARail, 1);
                }
            }
            else if (dynamic_cast<EntityBoat*>(ridingEntity) != nullptr)
            {
                addStat(StatList::distanceByBoatStat, i);
            }
            else if (dynamic_cast<EntityPig*>(ridingEntity) != nullptr)
            {
                addStat(StatList::distanceByPigStat, i);
            }
        }
    }
}

void EntityPlayer::fall(float f)
{
    if (capabilities->allowFlying)
    {
        return;
    }
    if (f >= 2.0f)
    {
        addStat(StatList::distanceFallenStat, static_cast<int>(std::round(static_cast<double>(f) * 100.0)));
    }
    EntityLiving::fall(f);
}

void EntityPlayer::onKillEntity(EntityLiving* entityliving)
{
    if (dynamic_cast<EntityMob*>(entityliving) != nullptr)
    {
        triggerAchievement(AchievementList::killEnemy);
    }
}

int EntityPlayer::getItemIcon(ItemStack* itemstack, int i)
{
    int j = EntityLiving::getItemIcon(itemstack, i);
    if (itemstack->itemID == Item::fishingRod->shiftedIndex && fishEntity != nullptr)
    {
        j = itemstack->getIconIndex() + 16;
    }
    else
    {
        if (itemstack->getItem()->func_46058_c())
        {
            return itemstack->getItem()->func_46057_a(itemstack->getItemDamage(), i);
        }
        if (itemInUse != nullptr && itemstack->itemID == Item::bow->shiftedIndex)
        {
            int k = itemstack->getMaxItemUseDuration() - itemInUseCount;
            if (k >= 18)
            {
                return 133;
            }
            if (k > 13)
            {
                return 117;
            }
            if (k > 0)
            {
                return 101;
            }
        }
    }
    return j;
}

void EntityPlayer::setInPortal()
{
    if (timeUntilPortal > 0)
    {
        timeUntilPortal = 10;
        return;
    }
    else
    {
        inPortal = true;
        return;
    }
}

void EntityPlayer::increaseXP(int i)
{
    if (BetaContent::isBetaWorld(worldObj) || PocketContent::isPocketWorld(worldObj))
    {
        return;
    }
    score += i;
    int j = 0x7fffffff - totalXP;
    if (i > j)
    {
        i = j;
    }
    currentXP += static_cast<float>(i) / static_cast<float>(xpBarCap());
    totalXP += i;
    for (; currentXP >= 1.0f; currentXP = currentXP / static_cast<float>(xpBarCap()))
    {
        currentXP = (currentXP - 1.0f) * static_cast<float>(xpBarCap());
        increaseLevel();
    }
}

void EntityPlayer::decreaseLevel(int i)
{
    playerLevel -= i;
    if (playerLevel < 0)
    {
        playerLevel = 0;
    }
}

int EntityPlayer::xpBarCap()
{
    return 7 + ((playerLevel * 7) >> 1);
}

void EntityPlayer::increaseLevel()
{
    playerLevel++;
}

void EntityPlayer::addExhaustion(float f)
{
    if (capabilities->disableDamage)
    {
        return;
    }
    if (!worldObj->multiplayerWorld)
    {
        foodStats->addExhaustion(f);
    }
}

FoodStats* EntityPlayer::getFoodStats()
{
    return foodStats;
}

bool EntityPlayer::canEat(bool flag)
{
    // Beta/Pocket food is health restoration, not hunger management.
    // It can only be used when the player is actually missing health.
    if (worldObj != nullptr && worldObj->usesLegacyFeatureRules())
    {
        return getEntityHealth() > 0 && getEntityHealth() < getMaxHealth() && !capabilities->disableDamage;
    }
    return (flag || foodStats->needFood()) && !capabilities->disableDamage;
}

bool EntityPlayer::shouldHeal()
{
    return getEntityHealth() > 0 && getEntityHealth() < getMaxHealth();
}

void EntityPlayer::setItemInUse(ItemStack* itemstack, int i)
{
    if (itemstack == itemInUse)
    {
        return;
    }
    itemInUse = itemstack;
    itemInUseCount = i;
    if (!worldObj->multiplayerWorld)
    {
        setEating(true);
    }
}

bool EntityPlayer::canPlayerEdit(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    // Java 1.5.2 EntityPlayer.java:1990 returns capabilities.allowEdit.
    return capabilities != nullptr && capabilities->allowEdit;
}

int EntityPlayer::getExperiencePoints(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    int i = playerLevel * 7;
    if (i > 100)
    {
        return 100;
    }
    else
    {
        return i;
    }
}

bool EntityPlayer::isPlayer()
{
    return true;
}

void EntityPlayer::func_40182_b(int i)
{
    (void)i;
}

void EntityPlayer::copyPlayer(EntityPlayer* entityplayer, bool keepEverything)
{
    playerNumber = entityplayer->playerNumber;
    skinSelection = entityplayer->skinSelection;
    skinId = entityplayer->skinId;
    texture = entityplayer->texture;
    setPlayerSpawnCoordinate(entityplayer->playerSpawnCoordinate);
    hasDeathPoint = entityplayer->hasDeathPoint;
    deathPointX = entityplayer->deathPointX;
    deathPointY = entityplayer->deathPointY;
    deathPointZ = entityplayer->deathPointZ;
    deathPointDimension = entityplayer->deathPointDimension;
    deathPointTime = entityplayer->deathPointTime;
    if (keepEverything)
    {
        inventory->copyInventory(entityplayer->inventory);
        health = entityplayer->health;
        foodStats = entityplayer->foodStats;
        playerLevel = entityplayer->playerLevel;
        totalXP = entityplayer->totalXP;
        currentXP = entityplayer->currentXP;
        score = entityplayer->score;
    }
    else if (worldObj != nullptr && worldObj->getWorldInfo() != nullptr && worldObj->getWorldInfo()->getGameRules()->getGameRuleBooleanValue("keepInventory"))
    {
        inventory->copyInventory(entityplayer->inventory);
        playerLevel = entityplayer->playerLevel;
        totalXP = entityplayer->totalXP;
        currentXP = entityplayer->currentXP;
        score = entityplayer->score;
    }
}

std::string EntityPlayer::getCommandSenderName() const
{
    return username;
}

std::string EntityPlayer::getTranslatedEntityName()
{
    return username.empty() ? "generic" : username;
}

void EntityPlayer::sendChatToPlayer(const std::string& s)
{
    // EntityPlayerMP.addChatMessage (1.5.2) translates the key before sending.
    addChatMessage(StatCollector::translateToLocal(s));
}

bool EntityPlayer::canCommandSenderUseCommand(int, const std::string&)
{
    // Host cheats are gated by the per-world "Allow Commands" flag.
    return worldObj != nullptr && worldObj->getWorldInfo() != nullptr && worldObj->getWorldInfo()->areCommandsAllowed();
}

ChunkCoordinates EntityPlayer::getPlayerCoordinates() const
{
    return ChunkCoordinates(static_cast<int>(posX), static_cast<int>(posY), static_cast<int>(posZ));
}

World* EntityPlayer::getEntityWorld() const
{
    return worldObj;
}

} // namespace RevisionEngine

