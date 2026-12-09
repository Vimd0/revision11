#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

// Chest model with a lid that follows the open animation and a knob that copies the lid angle.
class ModelChest : public ModelBase
{
public:
    ModelRenderer* chestLid;
    ModelRenderer* chestBelow;
    ModelRenderer* chestKnob;

    ModelChest();

    void func_35402_a();
};

} // namespace RevisionEngine

