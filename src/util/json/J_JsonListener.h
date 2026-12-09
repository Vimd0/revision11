#pragma once

#include <string>

namespace RevisionEngine
{

// Receives events from the JSON parser.
class J_JsonListener
{
public:
    virtual ~J_JsonListener() = default;

    virtual void startDocument() = 0;
    virtual void endDocument() = 0;
    virtual void startArray() = 0;
    virtual void endArray() = 0;
    virtual void startObject() = 0;
    virtual void endObject() = 0;
    virtual void startField(const std::string& s) = 0;
    virtual void endField() = 0;
    virtual void stringValue(const std::string& s) = 0;
    virtual void numberValue(const std::string& s) = 0;
    virtual void trueValue() = 0;
    virtual void falseValue() = 0;
    virtual void nullValue() = 0;
};

} // namespace RevisionEngine
