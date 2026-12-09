#include "util/json/J_SajParser.h"

#include "util/json/J_InvalidSyntaxException.h"
#include "util/json/J_JsonListener.h"
#include "util/json/J_PositionTrackingPushbackReader.h"

#include <cstdlib>
#include <istream>
#include <string>

namespace RevisionEngine
{

void J_SajParser::parse(std::istream& reader, J_JsonListener& j_jsonlistener)
{
    J_PositionTrackingPushbackReader j_positiontrackingpushbackreader(reader);
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    switch (c)
    {
        case 123:
            j_positiontrackingpushbackreader.unread(c);
            j_jsonlistener.startDocument();
            objectString(j_positiontrackingpushbackreader, j_jsonlistener);
            break;

        case 91:
            j_positiontrackingpushbackreader.unread(c);
            j_jsonlistener.startDocument();
            arrayString(j_positiontrackingpushbackreader, j_jsonlistener);
            break;

        default:
            throw J_InvalidSyntaxException("Expected either [ or { but got [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
    int i = readNextNonWhitespaceChar(j_positiontrackingpushbackreader);
    if (i != -1)
    {
        throw J_InvalidSyntaxException("Got unexpected trailing character [" + std::string(1, static_cast<char>(i)) + "].", j_positiontrackingpushbackreader);
    }
    else
    {
        j_jsonlistener.endDocument();
    }
}

void J_SajParser::arrayString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener)
{
    char c = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    if (c != '[')
    {
        throw J_InvalidSyntaxException("Expected object to start with [ but got [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
    j_jsonlistener.startArray();
    char c1 = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    j_positiontrackingpushbackreader.unread(c1);
    if (c1 != ']')
    {
        aJsonValue(j_positiontrackingpushbackreader, j_jsonlistener);
    }
    bool flag = false;
    while (!flag)
    {
        char c2 = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
        switch (c2)
        {
            case 44:
                aJsonValue(j_positiontrackingpushbackreader, j_jsonlistener);
                break;

            case 93:
                flag = true;
                break;

            default:
                throw J_InvalidSyntaxException("Expected either , or ] but got [" + std::string(1, c2) + "].", j_positiontrackingpushbackreader);
        }
    }
    j_jsonlistener.endArray();
}

void J_SajParser::objectString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener)
{
    char c = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    if (c != '{')
    {
        throw J_InvalidSyntaxException("Expected object to start with { but got [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
    j_jsonlistener.startObject();
    char c1 = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    j_positiontrackingpushbackreader.unread(c1);
    if (c1 != '}')
    {
        aFieldToken(j_positiontrackingpushbackreader, j_jsonlistener);
    }
    bool flag = false;
    while (!flag)
    {
        char c2 = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
        switch (c2)
        {
            case 44:
                aFieldToken(j_positiontrackingpushbackreader, j_jsonlistener);
                break;

            case 125:
                flag = true;
                break;

            default:
                throw J_InvalidSyntaxException("Expected either , or } but got [" + std::string(1, c2) + "].", j_positiontrackingpushbackreader);
        }
    }
    j_jsonlistener.endObject();
}

void J_SajParser::aFieldToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener)
{
    char c = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    if ('"' != c)
    {
        throw J_InvalidSyntaxException("Expected object identifier to begin with [\"] but got [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
    j_positiontrackingpushbackreader.unread(c);
    j_jsonlistener.startField(stringToken(j_positiontrackingpushbackreader));
    char c1 = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    if (c1 != ':')
    {
        throw J_InvalidSyntaxException("Expected object identifier to be followed by : but got [" + std::string(1, c1) + "].", j_positiontrackingpushbackreader);
    }
    else
    {
        aJsonValue(j_positiontrackingpushbackreader, j_jsonlistener);
        j_jsonlistener.endField();
    }
}

void J_SajParser::aJsonValue(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener)
{
    char c = static_cast<char>(readNextNonWhitespaceChar(j_positiontrackingpushbackreader));
    switch (c)
    {
        case 34:
            j_positiontrackingpushbackreader.unread(c);
            j_jsonlistener.stringValue(stringToken(j_positiontrackingpushbackreader));
            break;

        case 116:
        {
            char ac[3] = { 0 };
            int i = j_positiontrackingpushbackreader.read(ac, 3);
            if (i != 3 || ac[0] != 'r' || ac[1] != 'u' || ac[2] != 'e')
            {
                j_positiontrackingpushbackreader.uncount(ac, 3);
                throw J_InvalidSyntaxException("Expected 't' to be followed by [[r, u, e]], but got [" + charArrayToString(ac, 3) + "].", j_positiontrackingpushbackreader);
            }
            j_jsonlistener.trueValue();
            break;
        }

        case 102:
        {
            char ac1[4] = { 0 };
            int j = j_positiontrackingpushbackreader.read(ac1, 4);
            if (j != 4 || ac1[0] != 'a' || ac1[1] != 'l' || ac1[2] != 's' || ac1[3] != 'e')
            {
                j_positiontrackingpushbackreader.uncount(ac1, 4);
                throw J_InvalidSyntaxException("Expected 'f' to be followed by [[a, l, s, e]], but got [" + charArrayToString(ac1, 4) + "].", j_positiontrackingpushbackreader);
            }
            j_jsonlistener.falseValue();
            break;
        }

        case 110:
        {
            char ac2[3] = { 0 };
            int k = j_positiontrackingpushbackreader.read(ac2, 3);
            if (k != 3 || ac2[0] != 'u' || ac2[1] != 'l' || ac2[2] != 'l')
            {
                j_positiontrackingpushbackreader.uncount(ac2, 3);
                throw J_InvalidSyntaxException("Expected 'n' to be followed by [[u, l, l]], but got [" + charArrayToString(ac2, 3) + "].", j_positiontrackingpushbackreader);
            }
            j_jsonlistener.nullValue();
            break;
        }

        case 45:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
            j_positiontrackingpushbackreader.unread(c);
            j_jsonlistener.numberValue(numberToken(j_positiontrackingpushbackreader));
            break;

        case 123:
            j_positiontrackingpushbackreader.unread(c);
            objectString(j_positiontrackingpushbackreader, j_jsonlistener);
            break;

        case 91:
            j_positiontrackingpushbackreader.unread(c);
            arrayString(j_positiontrackingpushbackreader, j_jsonlistener);
            break;

        default:
            throw J_InvalidSyntaxException("Invalid character at start of value [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
}

std::string J_SajParser::numberToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if ('-' == c)
    {
        stringbuilder.append(1, '-');
    }
    else
    {
        j_positiontrackingpushbackreader.unread(c);
    }
    stringbuilder.append(nonNegativeNumberToken(j_positiontrackingpushbackreader));
    return stringbuilder;
}

std::string J_SajParser::nonNegativeNumberToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if ('0' == c)
    {
        stringbuilder.append(1, '0');
        stringbuilder.append(possibleFractionalComponent(j_positiontrackingpushbackreader));
        stringbuilder.append(possibleExponent(j_positiontrackingpushbackreader));
    }
    else
    {
        j_positiontrackingpushbackreader.unread(c);
        stringbuilder.append(1, nonZeroDigitToken(j_positiontrackingpushbackreader));
        stringbuilder.append(digitString(j_positiontrackingpushbackreader));
        stringbuilder.append(possibleFractionalComponent(j_positiontrackingpushbackreader));
        stringbuilder.append(possibleExponent(j_positiontrackingpushbackreader));
    }
    return stringbuilder;
}

char J_SajParser::nonZeroDigitToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    char c1 = static_cast<char>(j_positiontrackingpushbackreader.read());
    char c = 0;
    switch (c1)
    {
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
            c = c1;
            break;

        default:
            throw J_InvalidSyntaxException("Expected a digit 1 - 9 but got [" + std::string(1, c1) + "].", j_positiontrackingpushbackreader);
    }
    return c;
}

char J_SajParser::digitToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    char c1 = static_cast<char>(j_positiontrackingpushbackreader.read());
    char c = 0;
    switch (c1)
    {
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
            c = c1;
            break;

        default:
            throw J_InvalidSyntaxException("Expected a digit 1 - 9 but got [" + std::string(1, c1) + "].", j_positiontrackingpushbackreader);
    }
    return c;
}

std::string J_SajParser::digitString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    bool flag = false;
    while (!flag)
    {
        char c = static_cast<char>(j_positiontrackingpushbackreader.read());
        switch (c)
        {
            case 48:
            case 49:
            case 50:
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56:
            case 57:
                stringbuilder.append(1, c);
                break;

            default:
                flag = true;
                j_positiontrackingpushbackreader.unread(c);
                break;
        }
    }
    return stringbuilder;
}

std::string J_SajParser::possibleFractionalComponent(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if (c == '.')
    {
        stringbuilder.append(1, '.');
        stringbuilder.append(1, digitToken(j_positiontrackingpushbackreader));
        stringbuilder.append(digitString(j_positiontrackingpushbackreader));
    }
    else
    {
        j_positiontrackingpushbackreader.unread(c);
    }
    return stringbuilder;
}

std::string J_SajParser::possibleExponent(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if (c == '.' || c == 'E')
    {
        stringbuilder.append(1, 'E');
        stringbuilder.append(possibleSign(j_positiontrackingpushbackreader));
        stringbuilder.append(1, digitToken(j_positiontrackingpushbackreader));
        stringbuilder.append(digitString(j_positiontrackingpushbackreader));
    }
    else
    {
        j_positiontrackingpushbackreader.unread(c);
    }
    return stringbuilder;
}

std::string J_SajParser::possibleSign(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if (c == '+' || c == '-')
    {
        stringbuilder.append(1, c);
    }
    else
    {
        j_positiontrackingpushbackreader.unread(c);
    }
    return stringbuilder;
}

std::string J_SajParser::stringToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    std::string stringbuilder;
    char c = static_cast<char>(j_positiontrackingpushbackreader.read());
    if ('"' != c)
    {
        throw J_InvalidSyntaxException("Expected [\"] but got [" + std::string(1, c) + "].", j_positiontrackingpushbackreader);
    }
    bool flag = false;
    while (!flag)
    {
        char c1 = static_cast<char>(j_positiontrackingpushbackreader.read());
        switch (c1)
        {
            case 34:
                flag = true;
                break;

            case 92:
            {
                const int uc = escapedStringChar(j_positiontrackingpushbackreader);
                if (uc < 0x80)
                {
                    stringbuilder.append(1, static_cast<char>(uc));
                }
                else if (uc < 0x800)
                {
                    stringbuilder.append(1, static_cast<char>(0xC0 | (uc >> 6)));
                    stringbuilder.append(1, static_cast<char>(0x80 | (uc & 0x3F)));
                }
                else if (uc < 0x10000)
                {
                    stringbuilder.append(1, static_cast<char>(0xE0 | (uc >> 12)));
                    stringbuilder.append(1, static_cast<char>(0x80 | ((uc >> 6) & 0x3F)));
                    stringbuilder.append(1, static_cast<char>(0x80 | (uc & 0x3F)));
                }
                else
                {
                    stringbuilder.append(1, static_cast<char>(0xF0 | (uc >> 18)));
                    stringbuilder.append(1, static_cast<char>(0x80 | ((uc >> 12) & 0x3F)));
                    stringbuilder.append(1, static_cast<char>(0x80 | ((uc >> 6) & 0x3F)));
                    stringbuilder.append(1, static_cast<char>(0x80 | (uc & 0x3F)));
                }
                break;
            }

            default:
                stringbuilder.append(1, c1);
                break;
        }
    }
    return stringbuilder;
}

int J_SajParser::escapedStringChar(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    char c1 = static_cast<char>(j_positiontrackingpushbackreader.read());
    int c = 0;
    switch (c1)
    {
        case 34:
            c = '"';
            break;

        case 92:
            c = '\\';
            break;

        case 47:
            c = '/';
            break;

        case 98:
            c = '\b';
            break;

        case 102:
            c = '\f';
            break;

        case 110:
            c = '\n';
            break;

        case 114:
            c = '\r';
            break;

        case 116:
            c = '\t';
            break;

        case 117:
            c = hexadecimalNumber(j_positiontrackingpushbackreader);
            break;

        default:
            throw J_InvalidSyntaxException("Unrecognised escape character [" + std::string(1, c1) + "].", j_positiontrackingpushbackreader);
    }
    return c;
}

int J_SajParser::hexadecimalNumber(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    char ac[5] = { 0 };
    int i = j_positiontrackingpushbackreader.read(ac, 4);
    if (i != 4)
    {
        throw J_InvalidSyntaxException("Expected a 4 digit hexidecimal number but got only [" + std::to_string(i) + "], namely [" + std::string(ac, i) + "].", j_positiontrackingpushbackreader);
    }
    char* end = nullptr;
    long j = std::strtol(ac, &end, 16);
    if (end != ac + 4 || j < 0 || j > 0xFFFF)
    {
        j_positiontrackingpushbackreader.uncount(ac, 4);
        throw J_InvalidSyntaxException("Unable to parse [" + std::string(ac, 4) + "] as a hexidecimal number.", j_positiontrackingpushbackreader);
    }
    return static_cast<int>(j);
}

int J_SajParser::readNextNonWhitespaceChar(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader)
{
    bool flag = false;
    int i;
    do
    {
        i = j_positiontrackingpushbackreader.read();
        switch (i)
        {
            default:
                flag = true;
                break;

            case 9:
            case 10:
            case 13:
            case 32:
                break;
        }
    }
    while (!flag);
    return i;
}

std::string J_SajParser::charArrayToString(const char ac[], int length)
{
    std::string stringbuilder = "[";
    for (int k = 0; k < length; k++)
    {
        if (k != 0)
        {
            stringbuilder.append(", ");
        }
        stringbuilder.append(1, ac[k]);
    }
    stringbuilder.append("]");
    return stringbuilder;
}

} // namespace RevisionEngine
