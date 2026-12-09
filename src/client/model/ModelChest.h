#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

// base boxes, drawn by func_35402_a. The knob copies the lid's hinge angle
// each frame so both stay in sync.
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

