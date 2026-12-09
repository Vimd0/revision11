#pragma once

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class Entity;
class PathPoint;

// A finished path: its points, current index and target position.
class PathEntity
{
public:
    const int pathLength;

    explicit PathEntity(PathPoint** apathpoint, int length);
    ~PathEntity();

    void incrementPathIndex();
    bool isFinished() const;
    PathPoint* getFinalPathPoint() const;
    RevisionEngine::util::Vec3D* getPosition(Entity* entity);

private:
    PathPoint** points;
    int pathIndex;
};

} // namespace RevisionEngine

