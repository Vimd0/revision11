#pragma once

#include "util/json/J_Functor.h"

namespace RevisionEngine
{

class J_JsonNodeSelector;

// Chains two functors into one selector step.
class J_ChainedFunctor : public J_Functor
{
public:
    J_ChainedFunctor(J_JsonNodeSelector* parentJsonNodeSelector, J_JsonNodeSelector* childJsonNodeSelector);

    bool matchesNode(const J_Value& obj) const override;
    J_Value applyTo(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

private:
    J_JsonNodeSelector* parentJsonNodeSelector;
    J_JsonNodeSelector* childJsonNodeSelector;
};

} // namespace RevisionEngine
