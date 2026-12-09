#include "util/json/J_LeafFunctor.h"

#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"

namespace RevisionEngine
{

J_Value J_LeafFunctor::applyTo(const J_Value& obj) const
{
    if (!matchesNode(obj))
    {
        throw J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27322_a(this);
    }
    return typeSafeApplyTo(obj);
}

} // namespace RevisionEngine
