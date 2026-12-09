#pragma once

#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace RevisionEngine
{

// Thread-safe counters for sent and received packet traffic.
class PacketCount
{
public:
    inline static bool allowCounting = true;
    inline static std::unordered_map<int, std::int64_t> field_40563_b;
    inline static std::unordered_map<int, std::int64_t> field_40564_c;
    inline static std::mutex lock;

    static void countPacket(int i, std::int64_t l)
    {
        if (!allowCounting)
        {
            return;
        }
        std::lock_guard<std::mutex> guard(lock);
        auto it = field_40563_b.find(i);
        if (it != field_40563_b.end())
        {
            field_40563_b[i] = it->second + 1;
            field_40564_c[i] = field_40564_c[i] + l;
        }
        else
        {
            field_40563_b[i] = 1;
            field_40564_c[i] = l;
        }
    }
};

} // namespace RevisionEngine
