#pragma once

namespace RevisionEngine
{

// Block pattern for the nether reactor spire.
class NetherReactorPattern
{
public:
    NetherReactorPattern();

    int getBlockId(int level, int x, int z) const;

private:
    int pattern[3][3][3];
};

} // namespace RevisionEngine
