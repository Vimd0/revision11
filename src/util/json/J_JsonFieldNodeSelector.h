#pragma once

#include "util/json/J_LeafFunctor.h"

#include <string>

namespace RevisionEngine
{

// Selects an object field by name.
class J_JsonFieldNodeSelector : public J_LeafFunctor
{
public:
    explicit J_JsonFieldNodeSelector(const std::string& field);

    bool matchesNode(const J_Value& obj) const override;
    std::string shortForm() const override;
    std::string toString() const override;

protected:
    J_Value typeSafeApplyTo(const J_Value& obj) const override;

private:
    const std::string field_27066_a;
};

} // namespace RevisionEngine
