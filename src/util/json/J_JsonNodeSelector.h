#pragma once

#include "util/json/J_Functor.h"

#include <string>

namespace RevisionEngine
{

class J_ChainedFunctor;

// Base class for selectors that navigate a JSON tree.
class J_JsonNodeSelector
{
public:
    explicit J_JsonNodeSelector(J_Functor* j_functor);

    bool matches(const J_Value& obj) const;
    J_Value getValue(const J_Value& obj) const;
    J_JsonNodeSelector* with(J_JsonNodeSelector* j_jsonnodeselector);
    std::string shortForm() const;
    std::string toString() const;

    J_Functor* valueGetter;

private:
    J_JsonNodeSelector(const J_JsonNodeSelector&) = delete;
    J_JsonNodeSelector& operator=(const J_JsonNodeSelector&) = delete;
};

} // namespace RevisionEngine
