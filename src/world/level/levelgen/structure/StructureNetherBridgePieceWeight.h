#pragma once

namespace RevisionEngine
{

// Weighted nether fortress piece with an instance limit.
class StructureNetherBridgePieceWeight
{
public:
    const void* field_40699_a;
    const int field_40697_b;
    int field_40698_c;
    int field_40695_d;
    bool field_40696_e;

    StructureNetherBridgePieceWeight(const void* class1, int i, int j, bool flag) : field_40699_a(class1), field_40697_b(i), field_40698_c(0), field_40695_d(j), field_40696_e(flag)
    {
    }

    StructureNetherBridgePieceWeight(const void* class1, int i, int j) : StructureNetherBridgePieceWeight(class1, i, j, false)
    {
    }

    bool func_40693_a(int) const
    {
        return field_40695_d == 0 || field_40698_c < field_40695_d;
    }

    bool func_40694_a() const
    {
        return field_40695_d == 0 || field_40698_c < field_40695_d;
    }
};

} // namespace RevisionEngine
