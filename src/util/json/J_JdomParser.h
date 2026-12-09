#pragma once

#include "util/json/J_InvalidSyntaxException.h"

#include <istream>
#include <string>

namespace RevisionEngine
{

class J_JsonRootNode;

// Parses JSON text into a DOM of J_JsonNode objects.
class J_JdomParser
{
public:
    J_JsonRootNode* parse(std::istream& reader);
    J_JsonRootNode* parse(const std::string& s);
};

} // namespace RevisionEngine
