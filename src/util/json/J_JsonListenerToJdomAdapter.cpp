#include "util/json/J_JsonListenerToJdomAdapter.h"

#include "util/json/J_ArrayNodeContainer.h"
#include "util/json/J_FieldNodeContainer.h"
#include "util/json/J_JsonArrayNodeBuilder.h"
#include "util/json/J_JsonFieldBuilder.h"
#include "util/json/J_JsonNodeBuilders.h"
#include "util/json/J_JsonNodeBuilder.h"
#include "util/json/J_JsonObjectNodeBuilder.h"
#include "util/json/J_JsonRootNode.h"
#include "util/json/J_JsonStringNodeBuilder.h"
#include "util/json/J_NodeContainer.h"
#include "util/json/J_ObjectNodeContainer.h"

#include <string>

namespace RevisionEngine
{

J_JsonRootNode* J_JsonListenerToJdomAdapter::getDocument()
{
    return static_cast<J_JsonRootNode*>(root->buildNode());
}

void J_JsonListenerToJdomAdapter::startDocument()
{
}

void J_JsonListenerToJdomAdapter::endDocument()
{
}

void J_JsonListenerToJdomAdapter::startArray()
{
    J_JsonArrayNodeBuilder* j_jsonarraynodebuilder = J_JsonNodeBuilders::anArrayBuilder();
    addRootNode(j_jsonarraynodebuilder);
    stack.push_back(new J_ArrayNodeContainer(this, j_jsonarraynodebuilder));
}

void J_JsonListenerToJdomAdapter::endArray()
{
    stack.pop_back();
}

void J_JsonListenerToJdomAdapter::startObject()
{
    J_JsonObjectNodeBuilder* j_jsonobjectnodebuilder = J_JsonNodeBuilders::anObjectBuilder();
    addRootNode(j_jsonobjectnodebuilder);
    stack.push_back(new J_ObjectNodeContainer(this, j_jsonobjectnodebuilder));
}

void J_JsonListenerToJdomAdapter::endObject()
{
    stack.pop_back();
}

void J_JsonListenerToJdomAdapter::startField(const std::string& s)
{
    J_JsonFieldBuilder* j_jsonfieldbuilder = J_JsonFieldBuilder::aJsonFieldBuilder()->withKey(J_JsonNodeBuilders::func_27254_b(s));
    stack.back()->addField(j_jsonfieldbuilder);
    stack.push_back(new J_FieldNodeContainer(this, j_jsonfieldbuilder));
}

void J_JsonListenerToJdomAdapter::endField()
{
    stack.pop_back();
}

void J_JsonListenerToJdomAdapter::numberValue(const std::string& s)
{
    addValue(J_JsonNodeBuilders::func_27250_a(s));
}

void J_JsonListenerToJdomAdapter::trueValue()
{
    addValue(J_JsonNodeBuilders::func_27251_b());
}

void J_JsonListenerToJdomAdapter::stringValue(const std::string& s)
{
    addValue(J_JsonNodeBuilders::func_27254_b(s));
}

void J_JsonListenerToJdomAdapter::falseValue()
{
    addValue(J_JsonNodeBuilders::func_27252_c());
}

void J_JsonListenerToJdomAdapter::nullValue()
{
    addValue(J_JsonNodeBuilders::func_27248_a());
}

void J_JsonListenerToJdomAdapter::addRootNode(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    if (root == nullptr)
    {
        root = j_jsonnodebuilder;
    }
    else
    {
        addValue(j_jsonnodebuilder);
    }
}

void J_JsonListenerToJdomAdapter::addValue(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    stack.back()->addNode(j_jsonnodebuilder);
}

} // namespace RevisionEngine
