#pragma once

#include <string>

namespace RevisionEngine
{

class IStatStringFormat
{
public:
    virtual ~IStatStringFormat() = default;
    virtual std::string formatString(const std::string& s) = 0;
};

} // namespace RevisionEngine
