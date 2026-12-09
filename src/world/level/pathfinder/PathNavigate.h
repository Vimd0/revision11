#pragma once

#include "world/level/pathfinder/INavigate.h"

namespace RevisionEngine
{

class EntityLiving;
class PathEntity;
class World;

// Moves a living entity along a path and stops at the goal.
class PathNavigate : public INavigate
{
public:
    PathNavigate(EntityLiving* entityliving, World* world);

    void func_46071_a(double d, double d1, double d2, float f) override;
    void func_46070_a(EntityLiving* entityliving, float f) override;
    void func_46069_a() override;
    bool func_46072_b() override;

private:
    EntityLiving* field_46076_a;
    World* field_46074_b;
    PathEntity* field_46075_c;
    float field_46073_d;
};

} // namespace RevisionEngine

