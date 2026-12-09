#pragma once

#include "util/json/J_Functor.h"

namespace RevisionEngine
{

// Base for selectors that act on one leaf value.
class J_LeafFunctor : public J_Functor
{
public:
    J_Value applyTo(const J_Value& obj) const override;

protected:
    virtual J_Value typeSafeApplyTo(const J_Value& obj) const = 0;
};

} // namespace RevisionEngine
