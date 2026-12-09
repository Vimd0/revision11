#pragma once

#include "client/model/ModelChest.h"

namespace RevisionEngine
{

// lid/knob/base boxes as ModelChest rebuilt on a 128x64 texture with a
// 30-wide body for the two-block "large chest".
class ModelLargeChest : public ModelChest
{
public:
    ModelLargeChest();
};

} // namespace RevisionEngine

