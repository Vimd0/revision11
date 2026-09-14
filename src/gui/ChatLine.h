#pragma once

#include <string>

namespace RevisionEngine
{

class ChatLine
{
public:
    std::string message;
    int updateCounter;

    explicit ChatLine(const std::string& s) : message(s), updateCounter(0)
    {
    }
};

} // namespace RevisionEngine
