#pragma once

#include "util/json/J_ThingWithPosition.h"

#include <istream>

namespace RevisionEngine
{

// Pushback reader that tracks line and column for errors.
class J_PositionTrackingPushbackReader : public J_ThingWithPosition
{
public:
    explicit J_PositionTrackingPushbackReader(std::istream& reader);

    void unread(char c);
    void uncount(char ac[], int length);
    int read();
    int read(char ac[], int length);
    int getColumn() const override;
    int getRow() const override;

private:
    void updateCharacterAndLineCounts(int i);

    std::istream& pushbackReader;
    int pushbackBuffer;
    int characterCount;
    int lineCount;
    bool lastCharacterWasCarriageReturn;
};

} // namespace RevisionEngine
