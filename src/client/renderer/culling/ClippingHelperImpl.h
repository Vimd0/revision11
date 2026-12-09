#pragma once

#include "platform/GLTypes.h"
#include "client/renderer/culling/ClippingHelper.h"

namespace RevisionEngine
{

// Reads the current OpenGL matrices into the frustum planes.
class ClippingHelperImpl : public ClippingHelper
{
public:
    static ClippingHelper* getInstance();

private:
    ClippingHelperImpl();

    static ClippingHelperImpl* instance;
    RevisionEngine::platform::GLFloatBuffer projectionMatrixBuffer;
    RevisionEngine::platform::GLFloatBuffer modelviewMatrixBuffer;
    RevisionEngine::platform::GLFloatBuffer field_1691_h;

    void normalize(float af[][16], int i);
    void init();
};

} // namespace RevisionEngine
