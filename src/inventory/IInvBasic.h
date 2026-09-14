#pragma once

namespace RevisionEngine
{

class InventoryBasic;

class IInvBasic
{
public:
    virtual ~IInvBasic() = default;
    virtual void func_20134_a(InventoryBasic* inventorybasic) = 0;
};

} // namespace RevisionEngine
