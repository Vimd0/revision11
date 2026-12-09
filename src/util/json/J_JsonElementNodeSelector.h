#pragma once

#include "util/json/J_LeafFunctor.h"

#include <string>

namespace RevisionEngine
{

// Selects an element by index from a JSON array.
class J_JsonElementNodeSelector : public J_LeafFunctor
{
public:
    explicit J_JsonElementNodeSelector(int i);

    bool matchesNode(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

protected:
    J_Value typeSafeApplyTo(const J_Value& obj) const override;

private:
    const int index;
};

} // namespace RevisionEngine
