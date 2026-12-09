#pragma once

namespace RevisionEngine
{

class InventoryBasic;

// Listener for inventory content changes.
class IInvBasic
{
public:
    virtual ~IInvBasic() = default;
    virtual void func_20134_a(InventoryBasic* inventorybasic) = 0;
};

} // namespace RevisionEngine
