#pragma once

#include "client/gui/components/GuiSlot.h"
#include <vector>
#include <functional>
#include <string>

namespace RevisionEngine
{

class GuiStats;
class StatCrafting;
class Tessellator;

// Base statistics list that sorts and draws stat rows.
class GuiSlotStats : public GuiSlot
{
public:
    GuiSlotStats(GuiStats* guistats);

    int getSize() override;

    int field_27268_b;
    std::vector<StatCrafting*> field_27273_c;
    std::function<bool(StatCrafting*, StatCrafting*)> field_27272_d;
    int field_27271_e;
    int field_27270_f;
    GuiStats* field_27269_g;

protected:
    void elementClicked(int i, bool flag) override;
    bool isSelected(int i) override;
    void drawBackground() override;
    void drawHeader(int i, int j, Tessellator* tessellator) override;
    void func_27255_a(int i, int j) override;
    StatCrafting* func_27264_b(int i);
    virtual std::string func_27263_a(int i) = 0;
    void func_27265_a(StatCrafting* statcrafting, int i, int j, bool flag);
    void func_27257_b(int i, int j) override;
    void func_27267_a(StatCrafting* statcrafting, int i, int j);
    void func_27266_c(int i);
};

} // namespace RevisionEngine
