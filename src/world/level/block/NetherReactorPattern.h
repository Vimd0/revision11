#pragma once

namespace RevisionEngine
{

class NetherReactorPattern
{
public:
    NetherReactorPattern();

    int getBlockId(int level, int x, int z) const;

private:
    int pattern[3][3][3];
};

} // namespace RevisionEngine
