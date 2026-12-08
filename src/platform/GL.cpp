#include "platform/GLTypes.h"

#include <GL/glew.h>

#include <cmath>

// Real-build definitions of the GL 1.3 multitexture entry points that
// opengl32.lib does not export; glGenLists/glGenTextures/glDeleteLists/
// glDeleteTextures resolve to opengl32.lib. Requires a current GL context
// after glewInit(). This TU must not include GL.h (GLEW #defines these
// names), hence the #undefs above.

#undef glActiveTexture
#undef glClientActiveTexture
#undef glMultiTexCoord2f
#undef glBlendColor
#undef glGenBuffersARB
#undef glBindBufferARB
#undef glBufferDataARB
#undef glGenQueriesARB
#undef glBeginQueryARB
#undef glEndQueryARB
#undef glGetQueryObjectuARB
#undef glCreateShader
#undef glShaderSource
#undef glCompileShader
#undef glGetShaderiv
#undef glGetShaderInfoLog
#undef glCreateProgram
#undef glAttachShader
#undef glLinkProgram
#undef glGetProgramiv
#undef glGetProgramInfoLog
#undef glUseProgram
#undef glGetUniformLocation
#undef glUniform1f

extern "C" {

void glActiveTexture(GLBuint texture)
{
    __glewActiveTexture(texture);
}

void glClientActiveTexture(GLBuint texture)
{
    __glewClientActiveTexture(texture);
}

void glMultiTexCoord2f(GLBuint target, GLBfloat s, GLBfloat t)
{
    __glewMultiTexCoord2f(target, s, t);
}

void glBlendColor(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha)
{
    __glewBlendColor(red, green, blue, alpha);
}

GLBuint glCreateShader(GLBuint type)
{
    return __glewCreateShader(type);
}

void glShaderSource(GLBuint shader, int count, const char* const* string, const int* length)
{
    __glewShaderSource(shader, count, string, length);
}

void glCompileShader(GLBuint shader)
{
    __glewCompileShader(shader);
}

void glGetShaderiv(GLBuint shader, GLBuint pname, int* params)
{
    __glewGetShaderiv(shader, pname, params);
}

void glGetShaderInfoLog(GLBuint shader, int bufSize, int* length, char* infoLog)
{
    __glewGetShaderInfoLog(shader, bufSize, length, infoLog);
}

GLBuint glCreateProgram()
{
    return __glewCreateProgram();
}

void glAttachShader(GLBuint program, GLBuint shader)
{
    __glewAttachShader(program, shader);
}

void glLinkProgram(GLBuint program)
{
    __glewLinkProgram(program);
}

void glGetProgramiv(GLBuint program, GLBuint pname, int* params)
{
    __glewGetProgramiv(program, pname, params);
}

void glGetProgramInfoLog(GLBuint program, int bufSize, int* length, char* infoLog)
{
    __glewGetProgramInfoLog(program, bufSize, length, infoLog);
}

void glUseProgram(GLBuint program)
{
    __glewUseProgram(program);
}

int glGetUniformLocation(GLBuint program, const char* name)
{
    return __glewGetUniformLocation(program, name);
}

void glUniform1f(int location, GLBfloat value)
{
    __glewUniform1f(location, value);
}

}

namespace RevisionEngine::platform
{

void glVertexPointer(int size, int stride, const GLFloatBuffer& buffer)
{
    ::glVertexPointer(size, GL_FLOAT, stride, buffer.ptr());
}

void glVertexPointer(int size, GLBuint type, int stride, std::int64_t offset)
{
    ::glVertexPointer(size, type, stride, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(offset)));
}

void glColorPointer(int size, bool unsignedByte, int stride, const GLByteBuffer& buffer)
{
    ::glColorPointer(size, unsignedByte ? GL_UNSIGNED_BYTE : GL_BYTE, stride, buffer.ptr());
}

void glColorPointer(int size, GLBuint type, int stride, std::int64_t offset)
{
    ::glColorPointer(size, type, stride, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(offset)));
}

void glTexCoordPointer(int size, int stride, const GLFloatBuffer& buffer)
{
    ::glTexCoordPointer(size, GL_FLOAT, stride, buffer.ptr());
}

void glTexCoordPointer(int size, int stride, const GLShortBuffer& buffer)
{
    ::glTexCoordPointer(size, GL_SHORT, stride, buffer.ptr());
}

void glTexCoordPointer(int size, GLBuint type, int stride, std::int64_t offset)
{
    ::glTexCoordPointer(size, type, stride, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(offset)));
}

void glNormalPointer(int stride, const GLByteBuffer& buffer)
{
    ::glNormalPointer(GL_BYTE, stride, buffer.ptr());
}

void glNormalPointer(GLBuint type, int stride, std::int64_t offset)
{
    ::glNormalPointer(type, stride, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(offset)));
}

void glGenBuffersARB(int count, GLBuint* buffers)
{
    __glewGenBuffersARB(count, buffers);
}

void glBindBufferARB(GLBuint target, GLBuint buffer)
{
    __glewBindBufferARB(target, buffer);
}

void glBufferDataARB(GLBuint target, const GLByteBuffer& buffer, GLBuint usage)
{
    __glewBufferDataARB(target, static_cast<GLsizeiptrARB>(buffer.remaining()), buffer.ptr(), static_cast<GLenum>(usage));
}

void glGenQueriesARB(GLIntBuffer& buffer)
{
    __glewGenQueriesARB(static_cast<GLsizei>(buffer.remaining()), buffer.ptr());
}

void glBeginQueryARB(GLBuint target, GLBuint id)
{
    __glewBeginQueryARB(target, id);
}

void glEndQueryARB(GLBuint target)
{
    __glewEndQueryARB(target);
}

void glGetQueryObjectuARB(GLBuint id, GLBuint pname, GLIntBuffer& buffer)
{
    __glewGetQueryObjectuivARB(id, pname, buffer.ptr());
}

void glDeleteTextures(const GLIntBuffer& buffer)
{
    ::glDeleteTextures(static_cast<int>(buffer.remaining()), buffer.ptr());
}

void glCallLists(const GLIntBuffer& buffer)
{
    ::glCallLists(static_cast<int>(buffer.remaining()), GL_UNSIGNED_INT, buffer.ptr());
}

void glFog(GLBuint pname, const GLFloatBuffer& buffer)
{
    ::glFogfv(pname, buffer.ptr());
}

void glGetFloat(GLBuint pname, GLFloatBuffer& buffer)
{
    ::glGetFloatv(pname, buffer.ptr());
}

void glGetInteger(GLBuint pname, GLIntBuffer& buffer)
{
    ::glGetIntegerv(pname, reinterpret_cast<GLint*>(buffer.ptr()));
}

void glLight(GLBuint light, GLBuint pname, const GLFloatBuffer& buffer)
{
    ::glLightfv(light, pname, buffer.ptr());
}

void glLightModel(GLBuint pname, const GLFloatBuffer& buffer)
{
    ::glLightModelfv(pname, buffer.ptr());
}

void glTexGen(GLBuint coord, GLBuint pname, const GLFloatBuffer& buffer)
{
    ::glTexGenfv(coord, pname, buffer.ptr());
}

void glTexImage2D(GLBuint target, int level, int internalFormat, int width, int height, int border, GLBuint format, GLBuint type, const GLByteBuffer& buffer)
{
    ::glTexImage2D(target, level, internalFormat, width, height, border, format, type, buffer.ptr());
}

void glTexSubImage2D(GLBuint target, int level, int xOffset, int yOffset, int width, int height, GLBuint format, GLBuint type, const GLByteBuffer& buffer)
{
    ::glTexSubImage2D(target, level, xOffset, yOffset, width, height, format, type, buffer.ptr());
}

namespace
{

// LWJGL Project.__gluMultMatricesf(a, b, r): r = a * b, column-major.
void gluMultMatricesf(const float* a, const float* b, float* r)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            r[i * 4 + j] = b[i * 4 + 0] * a[0 * 4 + j] + b[i * 4 + 1] * a[1 * 4 + j] + b[i * 4 + 2] * a[2 * 4 + j] + b[i * 4 + 3] * a[3 * 4 + j];
        }
    }
}

// LWJGL Project.__gluMultMatrixVecf(m, in, out): out = m * in, column-major.
void gluMultMatrixVecf(const float* m, const float* in, float* out)
{
    for (int i = 0; i < 4; i++)
    {
        out[i] = in[0] * m[0 * 4 + i] + in[1] * m[1 * 4 + i] + in[2] * m[2 * 4 + i] + in[3] * m[3 * 4 + i];
    }
}

// LWJGL Project.__gluInvertMatrixf(src, inverse): Gauss-Jordan inversion.
bool gluInvertMatrixf(const float* src, float* inverse)
{
    float temp[16];
    for (int i = 0; i < 16; i++)
    {
        temp[i] = src[i];
    }
    for (int i = 0; i < 16; i++)
    {
        inverse[i] = 0.0f;
    }
    for (int i = 0; i < 4; i++)
    {
        inverse[i * 4 + i] = 1.0f;
    }

    for (int i = 0; i < 4; i++)
    {
        int swap = i;
        for (int j = i + 1; j < 4; j++)
        {
            if (std::abs(temp[j * 4 + i]) > std::abs(temp[i * 4 + i]))
            {
                swap = j;
            }
        }

        if (swap != i)
        {
            for (int k = 0; k < 4; k++)
            {
                float t = temp[i * 4 + k];
                temp[i * 4 + k] = temp[swap * 4 + k];
                temp[swap * 4 + k] = t;

                t = inverse[i * 4 + k];
                inverse[i * 4 + k] = inverse[swap * 4 + k];
                inverse[swap * 4 + k] = t;
            }
        }

        if (temp[i * 4 + i] == 0.0f)
        {
            return false;
        }

        const float t = temp[i * 4 + i];
        for (int k = 0; k < 4; k++)
        {
            temp[i * 4 + k] /= t;
            inverse[i * 4 + k] /= t;
        }

        for (int j = 0; j < 4; j++)
        {
            if (j != i)
            {
                const float t2 = temp[j * 4 + i];
                for (int k = 0; k < 4; k++)
                {
                    temp[j * 4 + k] -= temp[i * 4 + k] * t2;
                    inverse[j * 4 + k] -= inverse[i * 4 + k] * t2;
                }
            }
        }
    }
    return true;
}

} // namespace

bool gluUnProject(GLBfloat winx, GLBfloat winy, GLBfloat winz, const GLFloatBuffer& modelview, const GLFloatBuffer& projection, const GLIntBuffer& viewport, const GLFloatBuffer& objectCoords)
{
    float model[16];
    float proj[16];
    for (int i = 0; i < 16; i++)
    {
        model[i] = modelview.get(modelview.position + static_cast<std::size_t>(i));
        proj[i] = projection.get(projection.position + static_cast<std::size_t>(i));
    }
    int view[4];
    for (int i = 0; i < 4; i++)
    {
        view[i] = static_cast<int>(viewport.get(viewport.position + static_cast<std::size_t>(i)));
    }

    float finalMatrix[16];
    gluMultMatricesf(model, proj, finalMatrix);
    if (!gluInvertMatrixf(finalMatrix, finalMatrix))
    {
        return false;
    }

    float in[4];
    in[0] = winx;
    in[1] = winy;
    in[2] = winz;
    in[3] = 1.0f;

    // Map x and y from window coordinates.
    in[0] = (in[0] - static_cast<GLBfloat>(view[0])) / static_cast<GLBfloat>(view[2]);
    in[1] = (in[1] - static_cast<GLBfloat>(view[1])) / static_cast<GLBfloat>(view[3]);

    // Map to range -1 to 1.
    in[0] = in[0] * 2.0f - 1.0f;
    in[1] = in[1] * 2.0f - 1.0f;
    in[2] = in[2] * 2.0f - 1.0f;

    float out[4];
    gluMultMatrixVecf(finalMatrix, in, out);
    if (out[3] == 0.0f)
    {
        return false;
    }

    const float w = 1.0f / out[3];
    float* dest = reinterpret_cast<float*>(objectCoords.storage->data() + objectCoords.byteBase + objectCoords.position * 4);
    dest[0] = out[0] * w;
    dest[1] = out[1] * w;
    dest[2] = out[2] * w;
    return true;
}

void gluPerspective(GLBfloat fovy, GLBfloat aspect, GLBfloat zNear, GLBfloat zFar)
{
    // LWJGL Project.gluPerspective: builds the canonical GLU perspective
    // matrix and glMultMatrixf's it into the current matrix (column-major).
    const float f = 1.0f / std::tan(fovy * static_cast<GLBfloat>(3.14159265358979323846) / 360.0f);
    const float m[16] = { f / aspect, 0.0f, 0.0f, 0.0f, 0.0f, f, 0.0f, 0.0f, 0.0f, 0.0f, (zFar + zNear) / (zNear - zFar), -1.0f, 0.0f, 0.0f, (2.0f * zFar * zNear) / (zNear - zFar), 0.0f, };
    ::glMultMatrixf(m);
}

} // namespace RevisionEngine::platform

namespace RevisionEngine::platform
{

GLCapabilities glbGetCapabilities()
{
    // Desktop GL 1.2+ accepts SRC_COLOR as a source blend factor; the
    // enchantment glint's document-writer blend relies on it.
    return GLCapabilities{ __GLEW_ARB_multitexture != 0, __GLEW_VERSION_1_3 != 0, __GLEW_ARB_occlusion_query != 0, __GLEW_ARB_vertex_buffer_object != 0, true, };
}

} // namespace RevisionEngine::platform
