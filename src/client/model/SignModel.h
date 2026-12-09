#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

class SignModel : public ModelBase
{
public:
    ModelRenderer* signBoard;
    ModelRenderer* signStick;

    SignModel();

    void renderSign();
};

} // namespace RevisionEngine

