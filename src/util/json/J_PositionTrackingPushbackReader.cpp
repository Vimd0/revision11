#include "util/json/J_PositionTrackingPushbackReader.h"

#include <istream>
#include <string>

namespace RevisionEngine
{

J_PositionTrackingPushbackReader::J_PositionTrackingPushbackReader(std::istream& reader)
    : pushbackReader(reader)
    , pushbackBuffer(-1)
    , characterCount(0)
    , lineCount(1)
    , lastCharacterWasCarriageReturn(false)
{
}

void J_PositionTrackingPushbackReader::unread(char c)
{
    characterCount--;
    if (characterCount < 0)
    {
        characterCount = 0;
    }
    pushbackBuffer = static_cast<unsigned char>(c);
}

void J_PositionTrackingPushbackReader::uncount(char[], int length)
{
    characterCount = characterCount - length;
    if (characterCount < 0)
    {
        characterCount = 0;
    }
}

int J_PositionTrackingPushbackReader::read()
{
    int i;
    if (pushbackBuffer != -1)
    {
        i = pushbackBuffer;
        pushbackBuffer = -1;
    }
    else
    {
        int j = pushbackReader.get();
        i = (j == std::istream::traits_type::eof()) ? -1 : j;
    }
    updateCharacterAndLineCounts(i);
    return i;
}

int J_PositionTrackingPushbackReader::read(char ac[], int length)
{
    int i = 0;
    while (i < length)
    {
        if (pushbackBuffer != -1)
        {
            ac[i] = static_cast<char>(pushbackBuffer);
            pushbackBuffer = -1;
        }
        else
        {
            int j = pushbackReader.get();
            if (j == std::istream::traits_type::eof())
            {
                break;
            }
            ac[i] = static_cast<char>(j);
        }
        i++;
    }
    for (int k = 0; k < length; k++)
    {
        updateCharacterAndLineCounts(ac[k]);
    }
    if (i == 0)
    {
        return -1;
    }
    return i;
}

void J_PositionTrackingPushbackReader::updateCharacterAndLineCounts(int i)
{
    if (13 == i)
    {
        characterCount = 0;
        lineCount++;
        lastCharacterWasCarriageReturn = true;
    }
    else
    {
        if (10 == i && !lastCharacterWasCarriageReturn)
        {
            characterCount = 0;
            lineCount++;
        }
        else
        {
            characterCount++;
        }
        lastCharacterWasCarriageReturn = false;
    }
}

int J_PositionTrackingPushbackReader::getColumn() const
{
    return characterCount;
}

int J_PositionTrackingPushbackReader::getRow() const
{
    return lineCount;
}

} // namespace RevisionEngine
