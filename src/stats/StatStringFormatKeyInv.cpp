#include "stats/StatStringFormatKeyInv.h"
#include "client/Minecraft.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

StatStringFormatKeyInv::StatStringFormatKeyInv(client::Minecraft* minecraft)
    : mc(minecraft)
    {
}

std::string StatStringFormatKeyInv::formatString(const std::string& s)
{
    try
    {
        std::string keyName = util::GameSettings::getKeyDisplayString(mc->gameSettings->keyBindCrafting->keyCode);
        const std::string needle = "%1$s";
        std::string out;
        std::size_t searchFrom = 0;
        std::size_t found;
        while ((found = s.find(needle, searchFrom)) != std::string::npos)
        {
            out += s.substr(searchFrom, found - searchFrom);
            out += keyName;
            searchFrom = found + needle.size();
        }
        out += s.substr(searchFrom);
        return out;
    }
    catch (...)
    {
        return "Error: unknown";
    }
}

} // namespace RevisionEngine
