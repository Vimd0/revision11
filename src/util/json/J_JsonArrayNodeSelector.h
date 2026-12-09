#pragma once

#include "util/json/J_LeafFunctor.h"

namespace RevisionEngine
{

// Selects one element of a JSON array.
class J_JsonArrayNodeSelector : public J_LeafFunctor
{
public:
    bool matchesNode(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

protected:
    J_Value typeSafeApplyTo(const J_Value& obj) const override;
};

} // namespace RevisionEngine
