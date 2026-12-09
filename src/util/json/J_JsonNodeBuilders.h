#pragma once

#include "util/json/J_JsonNodeBuilder.h"

#include <string>

namespace RevisionEngine
{

class J_JsonArrayNodeBuilder;
class J_JsonObjectNodeBuilder;
class J_JsonStringNodeBuilder;

// Factory for the standard JSON node builders.
class J_JsonNodeBuilders
{
public:
    static J_JsonNodeBuilder* func_27248_a();
    static J_JsonNodeBuilder* func_27251_b();
    static J_JsonNodeBuilder* func_27252_c();
    static J_JsonNodeBuilder* func_27250_a(const std::string& s);
    static J_JsonStringNodeBuilder* func_27254_b(const std::string& s);
    static J_JsonObjectNodeBuilder* anObjectBuilder();
    static J_JsonArrayNodeBuilder* anArrayBuilder();

private:
    J_JsonNodeBuilders() = delete;
};

} // namespace RevisionEngine
