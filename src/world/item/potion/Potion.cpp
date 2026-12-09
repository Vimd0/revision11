#include "world/item/potion/Potion.h"

#include "world/entity/DamageSource.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/potion/PotionEffect.h"
#include "world/item/potion/PotionHealth.h"

#include <sstream>

namespace RevisionEngine
{

std::array<Potion*, 32> Potion::potionTypes{};

Potion* Potion::field_35676_b = nullptr;

Potion* Potion::moveSpeed = (new Potion(1, false, 0x7cafc6))->setPotionName("potion.moveSpeed")->setIconIndex(0, 0);
Potion* Potion::moveSlowdown = (new Potion(2, true, 0x5a6c81))->setPotionName("potion.moveSlowdown")->setIconIndex(1, 0);
Potion* Potion::digSpeed = (new Potion(3, false, 0xd9c043))->setPotionName("potion.digSpeed")->setIconIndex(2, 0)->func_40614_a(1.5);
Potion* Potion::digSlowdown = (new Potion(4, true, 0x4a4217))->setPotionName("potion.digSlowDown")->setIconIndex(3, 0);
Potion* Potion::damageBoost = (new Potion(5, false, 0x932423))->setPotionName("potion.damageBoost")->setIconIndex(4, 0);
Potion* Potion::heal = (new PotionHealth(6, false, 0xf82423))->setPotionName("potion.heal");
Potion* Potion::harm = (new PotionHealth(7, true, 0x430a09))->setPotionName("potion.harm");
Potion* Potion::jump = (new Potion(8, false, 0x786297))->setPotionName("potion.jump")->setIconIndex(2, 1);
Potion* Potion::confusion = (new Potion(9, true, 0x551d4a))->setPotionName("potion.confusion")->setIconIndex(3, 1)->func_40614_a(0.25);
Potion* Potion::regeneration = (new Potion(10, false, 0xcd5cab))->setPotionName("potion.regeneration")->setIconIndex(7, 0)->func_40614_a(0.25);
Potion* Potion::resistance = (new Potion(11, false, 0x99453a))->setPotionName("potion.resistance")->setIconIndex(6, 1);
Potion* Potion::fireResistance = (new Potion(12, false, 0xe49a3a))->setPotionName("potion.fireResistance")->setIconIndex(7, 1);
Potion* Potion::waterBreathing = (new Potion(13, false, 0x2e5299))->setPotionName("potion.waterBreathing")->setIconIndex(0, 2);
Potion* Potion::invisibility = (new Potion(14, false, 0x7f8392))->setPotionName("potion.invisibility")->setIconIndex(0, 1)->func_40616_h();
Potion* Potion::blindness = (new Potion(15, true, 0x1f1f23))->setPotionName("potion.blindness")->setIconIndex(5, 1)->func_40614_a(0.25);
Potion* Potion::nightVision = (new Potion(16, false, 0x1f1fa1))->setPotionName("potion.nightVision")->setIconIndex(4, 1)->func_40616_h();
Potion* Potion::hunger = (new Potion(17, true, 0x587653))->setPotionName("potion.hunger")->setIconIndex(1, 1);
Potion* Potion::weakness = (new Potion(18, true, 0x484d48))->setPotionName("potion.weakness")->setIconIndex(5, 0);
Potion* Potion::poison = (new Potion(19, true, 0x4e9331))->setPotionName("potion.poison")->setIconIndex(6, 0)->func_40614_a(0.25);

Potion* Potion::field_35688_v = nullptr;
Potion* Potion::field_35687_w = nullptr;
Potion* Potion::field_35697_x = nullptr;
Potion* Potion::field_35696_y = nullptr;
Potion* Potion::field_35695_z = nullptr;
Potion* Potion::field_35667_A = nullptr;
Potion* Potion::field_35668_B = nullptr;
Potion* Potion::field_35669_C = nullptr;
Potion* Potion::field_35663_D = nullptr;
Potion* Potion::field_35664_E = nullptr;
Potion* Potion::field_35665_F = nullptr;
Potion* Potion::field_35666_G = nullptr;

Potion::Potion(int id, bool isBadEffect, int liquidColor) : id(id), statusIconIndex(-1), isBadEffect(isBadEffect), field_40624_L(isBadEffect ? 0.5 : 1.0), field_40625_M(false), liquidColor(liquidColor)
{
    potionTypes[static_cast<std::size_t>(id)] = this;
}

int Potion::getId() const
{
    return id;
}

bool Potion::isInstant() const
{
    return false;
}

bool Potion::isReady(int duration, int amplifier) const
{
    if (id == regeneration->id || id == poison->id)
    {
        int k = 25 >> amplifier;
        if (k > 0)
        {
            return duration % k == 0;
        }
        return true;
    }
    return id == hunger->id;
}

void Potion::performEffect(EntityLiving* entityliving, int i)
{
    if (id == regeneration->id)
    {
        if (entityliving->getEntityHealth() < entityliving->getMaxHealth())
        {
            entityliving->heal(1);
        }
    }
    else if (id == poison->id)
    {
        if (entityliving->getEntityHealth() > 1)
        {
            entityliving->attackEntityFrom(DamageSource::magic, 1);
        }
    }
    else if (id == hunger->id && dynamic_cast<EntityPlayer*>(entityliving) != nullptr)
    {
        static_cast<EntityPlayer*>(entityliving)->addExhaustion(0.025f * (float)(i + 1));
    }
    else if (id == heal->id && !entityliving->isEntityUndead() || id == harm->id && entityliving->isEntityUndead())
    {
        entityliving->heal(6 << i);
    }
    else if (id == harm->id && !entityliving->isEntityUndead() || id == heal->id && entityliving->isEntityUndead())
    {
        entityliving->attackEntityFrom(DamageSource::magic, 6 << i);
    }
}

void Potion::affectEntity(EntityLiving* entityliving, EntityLiving* entityliving1, int i, double d)
{
    if (id == heal->id && !entityliving1->isEntityUndead() || id == harm->id && entityliving1->isEntityUndead())
    {
        int j = static_cast<int>(d * static_cast<double>(6 << i) + 0.5);
        entityliving1->heal(j);
    }
    else if (id == harm->id && !entityliving1->isEntityUndead() || id == heal->id && entityliving1->isEntityUndead())
    {
        int k = static_cast<int>(d * static_cast<double>(6 << i) + 0.5);
        if (entityliving == nullptr)
        {
            entityliving1->attackEntityFrom(DamageSource::magic, k);
        }
        else
        {
            entityliving1->attackEntityFrom(DamageSource::causeIndirectMagicDamage(entityliving1, entityliving), k);
        }
    }
}

Potion* Potion::setPotionName(const std::string& s)
{
    name = s;
    return this;
}

Potion* Potion::setIconIndex(int i, int j)
{
    statusIconIndex = i + j * 8;
    return this;
}

Potion* Potion::func_40614_a(double value)
{
    field_40624_L = value;
    return this;
}

Potion* Potion::func_40616_h()
{
    field_40625_M = true;
    return this;
}

const std::string& Potion::getName() const
{
    return name;
}

bool Potion::hasStatusIcon() const
{
    return statusIconIndex >= 0;
}

int Potion::getStatusIconIndex() const
{
    return statusIconIndex;
}

bool Potion::getIsBadEffect() const
{
    return isBadEffect;
}

double Potion::func_40610_g() const
{
    return field_40624_L;
}

bool Potion::func_40612_i() const
{
    return field_40625_M;
}

int Potion::getLiquidColor() const
{
    return liquidColor;
}

std::string Potion::func_40620_a(const PotionEffect& effect)
{
    int i = effect.getDuration();
    int j = i / 20;
    int k = j / 60;
    j %= 60;
    std::ostringstream oss;
    if (j < 10)
    {
        oss << k << ":0" << j;
    }
    else
    {
        oss << k << ":" << j;
    }
    return oss.str();
}

} // namespace RevisionEngine
