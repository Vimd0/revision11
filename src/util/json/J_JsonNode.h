#pragma once

#include "util/json/EnumJsonNodeType.h"

#include <cstdint>
#include <map>
#include <string>
#include <variant>
#include <vector>

namespace RevisionEngine
{

class J_JsonNode;

typedef std::vector<J_JsonNode*> J_JsonNodeList;
typedef std::map<std::string, J_JsonNode*> J_JsonObjectNodeList;
typedef std::variant<std::nullptr_t, J_JsonNode*, std::string, int, J_JsonNodeList, J_JsonObjectNodeList> J_Value;

class J_JsonNodeSelector;

// Base class for a JSON value.
class J_JsonNode
{
public:
    virtual ~J_JsonNode() = default;

    virtual EnumJsonNodeType getType() const = 0;
    virtual std::string getText() const = 0;
    virtual J_JsonObjectNodeList getFields() const = 0;
    virtual J_JsonNodeList getElements() const = 0;

    std::string getStringValue(const std::vector<J_Value>& aobj);
    J_JsonNodeList getArrayNode(const std::vector<J_Value>& aobj);

    virtual std::string toString() const;

private:
    J_Value wrapExceptionsFor(J_JsonNodeSelector* j_jsonnodeselector, const std::vector<J_Value>& aobj);
};

} // namespace RevisionEngine
