#include "locale/StatCollector.h"

#include "locale/StringTranslate.h"

namespace RevisionEngine
{

namespace
{

StringTranslate* localizedName()
{
    static StringTranslate* instance = StringTranslate::getInstance();
    return instance;
}

} // namespace

std::string StatCollector::translateToLocal(const std::string& s)
{
    return localizedName()->translateKey(s);
}

std::string StatCollector::translateToLocalFormatted(const std::string& s, const std::vector<std::string>& aobj)
{
    return localizedName()->translateKeyFormat(s, aobj);
}

bool StatCollector::canTranslate(const std::string& s)
{
    return localizedName()->canTranslateKey(s);
}

} // namespace RevisionEngine
