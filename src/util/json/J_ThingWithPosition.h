#pragma once

namespace RevisionEngine
{

class J_ThingWithPosition
{
public:
    virtual ~J_ThingWithPosition() = default;
    virtual int getColumn() const = 0;
    virtual int getRow() const = 0;
};

} // namespace RevisionEngine
