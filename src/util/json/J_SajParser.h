#pragma once

#include "util/json/J_InvalidSyntaxException.h"

#include <istream>
#include <string>

namespace RevisionEngine
{

class J_JsonListener;
class J_PositionTrackingPushbackReader;

// Parses JSON text and sends events to a listener.
class J_SajParser
{
public:
    void parse(std::istream& reader, J_JsonListener& j_jsonlistener);

private:
    void arrayString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener);
    void objectString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener);
    void aFieldToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener);
    void aJsonValue(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader, J_JsonListener& j_jsonlistener);
    std::string numberToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string nonNegativeNumberToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    char nonZeroDigitToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    char digitToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string digitString(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string possibleFractionalComponent(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string possibleExponent(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string possibleSign(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    std::string stringToken(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    int escapedStringChar(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    int hexadecimalNumber(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);
    int readNextNonWhitespaceChar(J_PositionTrackingPushbackReader& j_positiontrackingpushbackreader);

    static std::string charArrayToString(const char ac[], int length);
};

} // namespace RevisionEngine
