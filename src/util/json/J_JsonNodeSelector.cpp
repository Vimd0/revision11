#include "util/json/J_JsonNodeSelector.h"

#include "util/json/J_ChainedFunctor.h"

namespace RevisionEngine
{

J_JsonNodeSelector::J_JsonNodeSelector(J_Functor* j_functor) : valueGetter(j_functor)
{
}

bool J_JsonNodeSelector::matches(const J_Value& obj) const
{
    return valueGetter->matchesNode(obj);
}

J_Value J_JsonNodeSelector::getValue(const J_Value& obj) const
{
    return valueGetter->applyTo(obj);
}

J_JsonNodeSelector* J_JsonNodeSelector::with(J_JsonNodeSelector* j_jsonnodeselector)
{
    return new J_JsonNodeSelector(new J_ChainedFunctor(this, j_jsonnodeselector));
}

std::string J_JsonNodeSelector::shortForm() const
{
    return valueGetter->shortForm();
}

std::string J_JsonNodeSelector::toString() const
{
    return valueGetter->toString();
}

} // namespace RevisionEngine
