#pragma once

#include "client/model/ModelBase.h"

namespace RevisionEngine
{

class ModelRenderer;

// Sign model with the board and the post.
class SignModel : public ModelBase
{
public:
    ModelRenderer* signBoard;
    ModelRenderer* signStick;

    SignModel();

    void renderSign();
};

} // namespace RevisionEngine

