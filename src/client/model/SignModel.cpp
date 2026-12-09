#include "client/model/SignModel.h"

#include "client/model/ModelRenderer.h"

namespace RevisionEngine
{

SignModel::SignModel()
{
    signBoard = new ModelRenderer(this, 0, 0);
    signBoard->addBox(-12.0f, -14.0f, -1.0f, 24, 12, 2, 0.0f);
    signStick = new ModelRenderer(this, 0, 14);
    signStick->addBox(-1.0f, -2.0f, -1.0f, 2, 14, 2, 0.0f);
}

void SignModel::renderSign()
{
    signBoard->render(0.0625f);
    signStick->render(0.0625f);
}

} // namespace RevisionEngine

