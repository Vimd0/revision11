#pragma once

#include "util/json/J_JsonNode.h"

#include <string>

namespace RevisionEngine
{

class J_Functor
{
public:
    virtual ~J_Functor() = default;

    virtual bool matchesNode(const J_Value& obj) const = 0;
    virtual J_Value applyTo(const J_Value& obj) const = 0;
    virtual std::string shortForm() const = 0;
    virtual std::string toString() const = 0;
};

} // namespace RevisionEngine
