#include "util/json/J_CompactJsonFormatter.h"

#include "util/json/EnumJsonNodeType.h"
#include "util/json/EnumJsonNodeTypeMappingHelper.h"
#include "util/json/J_JsonEscapedString.h"
#include "util/json/J_JsonNode.h"
#include "util/json/J_JsonRootNode.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

std::string J_CompactJsonFormatter::format(J_JsonRootNode* j_jsonrootnode)
{
    std::string stringwriter;
    formatJsonNode(j_jsonrootnode, stringwriter);
    return stringwriter;
}

void J_CompactJsonFormatter::formatJsonNode(J_JsonNode* j_jsonnode, std::string& writer)
{
    bool flag = true;
    switch (EnumJsonNodeTypeMappingHelper::enumJsonNodeTypeMappingArray(j_jsonnode->getType()))
    {
        case 1:
        {
            J_JsonNodeList elements = j_jsonnode->getElements();
            writer.append(1, '[');
            for (J_JsonNode* j_jsonnode1 : elements)
            {
                if (!flag)
                {
                    writer.append(1, ',');
                }
                flag = false;
                formatJsonNode(j_jsonnode1, writer);
            }
            writer.append(1, ']');
            break;
        }

        case 2:
        {
            J_JsonObjectNodeList fields = j_jsonnode->getFields();
            writer.append(1, '{');
            for (const auto& j_jsonstringnode : fields)
            {
                if (!flag)
                {
                    writer.append(1, ',');
                }
                flag = false;
                writer.append(1, '"');
                writer.append(J_JsonEscapedString(j_jsonstringnode.first).toString());
                writer.append(1, '"');
                writer.append(1, ':');
                formatJsonNode(j_jsonstringnode.second, writer);
            }
            writer.append(1, '}');
            break;
        }

        case 3:
            writer.append(1, '"');
            writer.append(J_JsonEscapedString(j_jsonnode->getText()).toString());
            writer.append(1, '"');
            break;

        case 4:
            writer.append(j_jsonnode->getText());
            break;

        case 5:
            writer.append("false");
            break;

        case 6:
            writer.append("true");
            break;

        case 7:
            writer.append("null");
            break;

        default:
            throw std::runtime_error("Coding failure in Argo:  Attempt to format a JsonNode of unknown type [" + std::string(enumJsonNodeTypeName(j_jsonnode->getType())) + "];");
    }
}

} // namespace RevisionEngine
