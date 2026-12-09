#pragma once

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Base class for features that place blocks in a world.
class WorldGenerator
{
public:
    WorldGenerator();
    explicit WorldGenerator(bool flag);
    virtual ~WorldGenerator() = default;

    WorldGenerator(const WorldGenerator&) = delete;
    WorldGenerator& operator=(const WorldGenerator&) = delete;

    virtual bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) = 0;

    virtual void func_517_a(double d, double d1, double d2);

protected:
    void func_41060_a(World* world, int i, int j, int k, int l, int i1);

private:
    bool field_41061_a;
};

} // namespace RevisionEngine
