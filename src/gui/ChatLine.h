#pragma once

#include <string>

namespace RevisionEngine
{

class ChatLine
{
public:
    std::string message;
    int updateCounter;
    int chatLineID;

    explicit ChatLine(const std::string& s) : message(s), updateCounter(0), chatLineID(0)
    {
    }

    ChatLine(int updateCounterCreated, const std::string& s, int par3) : message(s), updateCounter(updateCounterCreated), chatLineID(par3)
    {
    }
};

} // namespace RevisionEngine
