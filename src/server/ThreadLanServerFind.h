#pragma once

namespace RevisionEngine
{

// Broadcasts LAN discovery pings and collects replies.
class ThreadLanServerFind
{
public:
    static void start();
    static void stop();
    static bool isRunning();
};

} // namespace RevisionEngine