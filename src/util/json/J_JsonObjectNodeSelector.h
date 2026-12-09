#pragma once

#include "util/json/J_LeafFunctor.h"

namespace RevisionEngine
{

// Selects a field from a JSON object.
class J_JsonObjectNodeSelector : public J_LeafFunctor
{
public:
    bool matchesNode(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

protected:
    J_Value typeSafeApplyTo(const J_Value& obj) const override;
};

} // namespace RevisionEngine
