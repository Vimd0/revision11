#include "common/J_JdomParser.h"

#include "common/J_JsonListenerToJdomAdapter.h"
#include "common/J_JsonRootNode.h"
#include "common/J_SajParser.h"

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
