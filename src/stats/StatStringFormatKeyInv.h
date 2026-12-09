#pragma once

#include <string>
#include "stats/IStatStringFormat.h"

namespace RevisionEngine::client
{
    class Minecraft;
}

namespace RevisionEngine
{

// Formats statistics that show an item or block name.
class StatStringFormatKeyInv : public IStatStringFormat
{
public:
    explicit StatStringFormatKeyInv(client::Minecraft* minecraft);

    std::string formatString(const std::string& s) override;

private:
    client::Minecraft* mc;
};

} // namespace RevisionEngine
