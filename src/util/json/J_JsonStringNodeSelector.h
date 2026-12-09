#pragma once

#include "util/json/J_LeafFunctor.h"

namespace RevisionEngine
{

// Selects the text of a JSON string node.
class J_JsonStringNodeSelector : public J_LeafFunctor
{
public:
    bool matchesNode(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

protected:
    J_Value typeSafeApplyTo(const J_Value& obj) const override;
};

} // namespace RevisionEngine
