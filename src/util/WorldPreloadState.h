#pragma once

#include <atomic>

namespace RevisionEngine::util
{
inline std::atomic<bool> worldPreloadActive{false};
}
