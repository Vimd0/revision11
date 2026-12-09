#include "util/json/J_JsonNodeBuilders.h"

#include "util/json/J_JsonArrayNodeBuilder.h"
#include "util/json/J_JsonFalseNodeBuilder.h"
#include "util/json/J_JsonNullNodeBuilder.h"
#include "util/json/J_JsonNumberNodeBuilder.h"
#include "util/json/J_JsonObjectNodeBuilder.h"
#include "util/json/J_JsonStringNodeBuilder.h"
#include "util/json/J_JsonTrueNodeBuilder.h"

namespace RevisionEngine
{

J_JsonNodeBuilder* J_JsonNodeBuilders::func_27248_a()
{
    return new J_JsonNullNodeBuilder();
}

J_JsonNodeBuilder* J_JsonNodeBuilders::func_27251_b()
{
    return new J_JsonTrueNodeBuilder();
}

J_JsonNodeBuilder* J_JsonNodeBuilders::func_27252_c()
{
    return new J_JsonFalseNodeBuilder();
}

J_JsonNodeBuilder* J_JsonNodeBuilders::func_27250_a(const std::string& s)
{
    return new J_JsonNumberNodeBuilder(s);
}

J_JsonStringNodeBuilder* J_JsonNodeBuilders::func_27254_b(const std::string& s)
{
    return new J_JsonStringNodeBuilder(s);
}

J_JsonObjectNodeBuilder* J_JsonNodeBuilders::anObjectBuilder()
{
    return new J_JsonObjectNodeBuilder();
}

J_JsonArrayNodeBuilder* J_JsonNodeBuilders::anArrayBuilder()
{
    return new J_JsonArrayNodeBuilder();
}

} // namespace RevisionEngine
