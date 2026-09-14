#pragma once

#include <string>

namespace RevisionEngine
{

class IStatType
{
public:
    virtual ~IStatType() = default;
    virtual std::string format(int i) = 0;
};

} // namespace RevisionEngine
