#include "common/StatCollector.h"

#include "common/StringTranslate.h"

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

} // namespace RevisionEngine
