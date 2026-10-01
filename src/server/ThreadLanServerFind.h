#pragma once

namespace RevisionEngine
{

class ThreadLanServerFind
{
public:
    static void start();
    static void stop();
    static bool isRunning();
};

} // namespace RevisionEngine