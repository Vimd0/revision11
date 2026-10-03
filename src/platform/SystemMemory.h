#pragma once

#include <cstdint>

namespace RevisionEngine::platform
{

void getProcessMemory(std::uint64_t& maxMemory, std::uint64_t& totalMemory, std::uint64_t& freeMemory);

} // namespace RevisionEngine::platform