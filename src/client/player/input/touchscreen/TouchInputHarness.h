#pragma once

namespace RevisionEngine::client
{

// Scripted harness that replays touch input for tests.
class TouchInputHarness
{
public:
    // Headless, re-runnable integration check for the production pointer pipeline.
    static int run();
};

} // namespace RevisionEngine::client
