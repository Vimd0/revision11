#include "util/json/J_JdomParser.h"

#include "util/json/J_JsonListenerToJdomAdapter.h"
#include "util/json/J_JsonRootNode.h"
#include "util/json/J_SajParser.h"

#include <istream>
#include <sstream>
#include <string>

namespace RevisionEngine
{

J_JsonRootNode* J_JdomParser::parse(std::istream& reader)
{
    J_JsonListenerToJdomAdapter j_jsonlistenertojdomadapter;
    J_SajParser().parse(reader, j_jsonlistenertojdomadapter);
    return j_jsonlistenertojdomadapter.getDocument();
}

J_JsonRootNode* J_JdomParser::parse(const std::string& s)
{
    std::istringstream stringreader(s);
    return parse(stringreader);
}

} // namespace RevisionEngine
