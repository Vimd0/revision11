#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class Block;

class Session
{
public:
    static std::vector<Block*> registeredBlocksList;
    std::string username;
    std::string sessionId;
    std::string mpPassParameter;

    Session(std::string s, std::string s1);

    // Mirrors the Java static initializer body. Runs once, triggered by the
    // ctor (accessing any Session field/ctor triggers Java class init).
    static void initializeStatics();
};

} // namespace RevisionEngine
