// OpenGL ES 1.1 backend for the Revision11 Android port.
//
// The engine targets desktop GL 1.x. GLES 1.1 keeps the fixed-function pipeline
// and matrix stack but lacks immediate mode, display lists, texgen and the
// desktop-only entry points, all of which this TU emulates.
//
// Display lists are recorded as a command stream (matrix ops and draw calls,
// replayed by glCallList()); other state changes are not captured, matching how
// the engine builds its lists.
//
// platform/GL.h is deliberately excluded: GLES declares the same C symbols with
// slightly different typedefs.

#include "platform/GLTypes.h"

#include <GLES/gl.h>
#include <GLES/glext.h>

#include <dlfcn.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <vector>

#ifndef GL_QUADS
#define GL_QUADS 0x0007
#endif
#ifndef GL_COMPILE
#define GL_COMPILE 0x1300
#endif
#ifndef GL_COMPILE_AND_EXECUTE
#define GL_COMPILE_AND_EXECUTE 0x1301
#endif
#ifndef GL_TEXTURE_GEN_MODE
#define GL_TEXTURE_GEN_MODE 0x2500
#endif
#ifndef GL_OBJECT_LINEAR
#define GL_OBJECT_LINEAR 0x2401
#endif
#ifndef GL_TEXTURE_GEN_S
#define GL_TEXTURE_GEN_S 0x0C60
#endif
#ifndef GL_TEXTURE_GEN_T
#define GL_TEXTURE_GEN_T 0x0C61
#endif
#ifndef GL_TEXTURE_GEN_R
#define GL_TEXTURE_GEN_R 0x0C62
#endif
#ifndef GL_TEXTURE_GEN_Q
#define GL_TEXTURE_GEN_Q 0x0C63
#endif

namespace
{

// ---------------------------------------------------------------------------
// GLES function table: forwards to the real entry points go through these.
// ---------------------------------------------------------------------------
template <typename T>
T loadGles(const char* name)
{
    static void* handle = nullptr;
    static bool tried = false;
    if (!tried)
    {
        tried = true;
        handle = dlopen("libGLESv1_CM.so", RTLD_NOW | RTLD_LOCAL);
    }
    return reinterpret_cast<T>(handle != nullptr ? dlsym(handle, name) : nullptr);
}

using PFNDrawArrays = void (*)(GLenum, GLint, GLsizei);
using PFNMatrix = void (*)();
using PFNMatrixMode = void (*)(GLenum);
using PFNTranslate = void (*)(GLfloat, GLfloat, GLfloat);
using PFNRotate = void (*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFNScale = void (*)(GLfloat, GLfloat, GLfloat);
using PFNMultMatrix = void (*)(const GLfloat*);
using PFNColor4 = void (*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFNNormal3 = void (*)(GLfloat, GLfloat, GLfloat);
using PFNClientActiveTexture = void (*)(GLenum);
using PFNMultiTexCoord4 = void (*)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat);
using PFNEnable = void (*)(GLenum);
using PFNBlendFunc = void (*)(GLenum, GLenum);
// GL_OES_blend_subtract. Optional: glBlendFunc() falls back when absent.
using PFNBlendEquation = void (*)(GLenum);
using PFNBlendEquationSeparate = void (*)(GLenum, GLenum);

PFNDrawArrays realDrawArrays = loadGles<PFNDrawArrays>("glDrawArrays");
PFNMatrix realPushMatrix = loadGles<PFNMatrix>("glPushMatrix");
PFNMatrix realPopMatrix = loadGles<PFNMatrix>("glPopMatrix");
PFNMatrix realLoadIdentity = loadGles<PFNMatrix>("glLoadIdentity");
PFNMatrixMode realMatrixMode = loadGles<PFNMatrixMode>("glMatrixMode");
PFNTranslate realTranslatef = loadGles<PFNTranslate>("glTranslatef");
PFNRotate realRotatef = loadGles<PFNRotate>("glRotatef");
PFNScale realScalef = loadGles<PFNScale>("glScalef");
PFNMultMatrix realMultMatrixf = loadGles<PFNMultMatrix>("glMultMatrixf");
PFNColor4 realColor4f = loadGles<PFNColor4>("glColor4f");
PFNNormal3 realNormal3f = loadGles<PFNNormal3>("glNormal3f");
PFNClientActiveTexture realClientActiveTexture = loadGles<PFNClientActiveTexture>("glClientActiveTexture");
PFNMultiTexCoord4 realMultiTexCoord4f = loadGles<PFNMultiTexCoord4>("glMultiTexCoord4f");
PFNEnable realEnable = loadGles<PFNEnable>("glEnable");
PFNEnable realDisable = loadGles<PFNEnable>("glDisable");
PFNBlendFunc realBlendFunc = loadGles<PFNBlendFunc>("glBlendFunc");
PFNBlendEquation realBlendEquationOES = loadGles<PFNBlendEquation>("glBlendEquationOES");
PFNBlendEquationSeparate realBlendEquationSeparateOES = loadGles<PFNBlendEquationSeparate>("glBlendEquationSeparateOES");

// True while the inverse-colour pair is emulated with GL_FUNC_SUBTRACT_OES.
bool invertedColourBlend = false;

void setInvertedBlendEquation(bool subtract)
{
    // 0x8006 = GL_FUNC_ADD_OES, 0x800A = GL_FUNC_SUBTRACT_OES. Keep alpha
    // additive so the inverted pass does not corrupt the destination alpha.
    if (realBlendEquationSeparateOES != nullptr)
    {
        realBlendEquationSeparateOES(subtract ? 0x800A : 0x8006, 0x8006);
    }
    else if (realBlendEquationOES != nullptr)
    {
        realBlendEquationOES(subtract ? 0x800A : 0x8006);
    }
}

// GLES1 lacks constant-alpha blend factors, which the GUI needs for the opaque
// HUD hotbar, so track the constant and fold it into the vertex alpha instead.
float blendConstantAlpha = 1.0f;
bool constantAlphaBlend = false;

// Emulated texture-coordinate generation state.
constexpr unsigned TexGenS = 1u << 0;
constexpr unsigned TexGenT = 1u << 1;
constexpr unsigned TexGenR = 1u << 2;
constexpr unsigned TexGenQ = 1u << 3;

unsigned texGenMask = 0;
GLenum texGenMode = GL_OBJECT_LINEAR;
float texGenPlane[4][4] = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};

GLenum clientTexture = GL_TEXTURE0;

// Current immediate-mode attribute values.
float currentColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float currentNormal[3] = { 0.0f, 0.0f, 1.0f };
float currentTexCoord[2] = { 0.0f, 0.0f };

// GLES1 has no colour-material state; emulate it when the engine enables it.
bool colorMaterialEnabled = false;

struct DrawCmd
{
    GLenum mode = GL_TRIANGLES;
    int count = 0;
    std::vector<float> pos;
    std::vector<float> color;
    std::vector<float> normal;
    std::vector<float> tex0;
    std::vector<float> tex1;
    bool hasColor = false;
    bool hasNormal = false;
    bool hasTex0 = false;
    bool hasTex1 = false;
    // GPU copy of the arrays, built once the command joins a display list.
    // Offsets are byte offsets into it; position is first, so it is zero.
    GLuint vbo = 0;
    int colorOffset = 0;
    int normalOffset = 0;
    int tex0Offset = 0;
    int tex1Offset = 0;
};

struct MatrixCmd
{
    enum Op
    {
        Push,
        Pop,
        Mode,
        Identity,
        Translate,
        Rotate,
        Scale,
        Mult
    };

    Op op = Identity;
    float f[16] = {};
    int mode = GL_MODELVIEW;
};

// Tracked modelview matrix.
//
// Texgen is evaluated here, but GL_EYE_LINEAR planes are defined in eye space
// and desktop GL converts them with the modelview current at glTexGen time.
// Every transform goes through applyMatrix(), list replays included, so
// tracking that keeps this matrix in step with the real one.
struct ModelviewTracking
{
    std::vector<std::array<float, 16>> stack;
    GLenum mode = GL_MODELVIEW;

    ModelviewTracking()
    {
        const std::array<float, 16> identity = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f };
        stack.push_back(identity);
    }

    float* current()
    {
        return stack.back().data();
    }
};

ModelviewTracking modelview;

// m = m * n, both column-major like GL.
void multiplyModelview(float* m, const float* n)
{
    float r[16];
    for (int col = 0; col < 4; ++col)
    {
        for (int row = 0; row < 4; ++row)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
            {
                sum += m[k * 4 + row] * n[col * 4 + k];
            }
            r[col * 4 + row] = sum;
        }
    }
    std::memcpy(m, r, sizeof(r));
}

void trackModelview(const MatrixCmd& cmd)
{
    if (cmd.op == MatrixCmd::Mode)
    {
        modelview.mode = static_cast<GLenum>(cmd.mode);
        return;
    }
    if (modelview.mode != GL_MODELVIEW)
    {
        return;
    }

    switch (cmd.op)
    {
        case MatrixCmd::Push:
            modelview.stack.push_back(modelview.stack.back());
            return;
        case MatrixCmd::Pop:
            if (modelview.stack.size() > 1)
            {
                modelview.stack.pop_back();
            }
            return;
        case MatrixCmd::Identity:
        {
            float* m = modelview.current();
            std::memset(m, 0, sizeof(float) * 16);
            m[0] = m[5] = m[10] = m[15] = 1.0f;
            return;
        }
        case MatrixCmd::Translate:
        {
            const float t[16] = {
                1.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                cmd.f[0], cmd.f[1], cmd.f[2], 1.0f };
            multiplyModelview(modelview.current(), t);
            return;
        }
        case MatrixCmd::Scale:
        {
            const float s[16] = {
                cmd.f[0], 0.0f, 0.0f, 0.0f,
                0.0f, cmd.f[1], 0.0f, 0.0f,
                0.0f, 0.0f, cmd.f[2], 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f };
            multiplyModelview(modelview.current(), s);
            return;
        }
        case MatrixCmd::Rotate:
        {
            const float length = std::sqrt(cmd.f[1] * cmd.f[1] + cmd.f[2] * cmd.f[2] + cmd.f[3] * cmd.f[3]);
            if (length < 1.0e-6f)
            {
                return;
            }
            const float x = cmd.f[1] / length;
            const float y = cmd.f[2] / length;
            const float z = cmd.f[3] / length;
            const float angle = cmd.f[0] * 3.14159265358979323846f / 180.0f;
            const float c = std::cos(angle);
            const float sn = std::sin(angle);
            const float t = 1.0f - c;
            const float r[16] = {
                x * x * t + c, y * x * t + z * sn, z * x * t - y * sn, 0.0f,
                x * y * t - z * sn, y * y * t + c, z * y * t + x * sn, 0.0f,
                x * z * t + y * sn, y * z * t - x * sn, z * z * t + c, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f };
            multiplyModelview(modelview.current(), r);
            return;
        }
        case MatrixCmd::Mult:
            multiplyModelview(modelview.current(), cmd.f);
            return;
    }
}

struct ListCmd
{
    bool isDraw = true;
    DrawCmd draw;
    MatrixCmd matrix;
};

struct DisplayList
{
    std::vector<ListCmd> cmds;
};

std::map<GLuint, DisplayList> displayLists;
DisplayList* recordingList = nullptr;
bool recordingExecutes = false;
GLuint nextDisplayList = 1;

void drawCmd(const DrawCmd& cmd);

void applyMatrix(const MatrixCmd& cmd)
{
    switch (cmd.op)
    {
        case MatrixCmd::Push:
            realPushMatrix();
            break;
        case MatrixCmd::Pop:
            realPopMatrix();
            break;
        case MatrixCmd::Mode:
            realMatrixMode(static_cast<GLenum>(cmd.mode));
            break;
        case MatrixCmd::Identity:
            realLoadIdentity();
            break;
        case MatrixCmd::Translate:
            realTranslatef(cmd.f[0], cmd.f[1], cmd.f[2]);
            break;
        case MatrixCmd::Rotate:
            realRotatef(cmd.f[0], cmd.f[1], cmd.f[2], cmd.f[3]);
            break;
        case MatrixCmd::Scale:
            realScalef(cmd.f[0], cmd.f[1], cmd.f[2]);
            break;
        case MatrixCmd::Mult:
            realMultMatrixf(cmd.f);
            break;
    }
    trackModelview(cmd);
}

void submitDraw(const DrawCmd& cmd)
{
    if (recordingList != nullptr)
    {
        ListCmd entry;
        entry.isDraw = true;
        entry.draw = cmd;
        recordingList->cmds.push_back(std::move(entry));
        if (!recordingExecutes)
        {
            return;
        }
    }
    drawCmd(cmd);
}

// ---------------------------------------------------------------------------
// Static display-list geometry: chunk lists replay every frame and the
// transparent pass submits them twice, so upload each list to a VBO once and
// move the vertex copy from replay time to build time.
// ---------------------------------------------------------------------------
bool gpuMeshesEnabled()
{
    static const bool enabled = []
    {
        const GLubyte* version = ::glGetString(GL_VERSION);
        if (version != nullptr && std::strstr(reinterpret_cast<const char*>(version), "OpenGL ES-CM 1.1") != nullptr)
        {
            return true;
        }
        const GLubyte* extensions = ::glGetString(GL_EXTENSIONS);
        return extensions != nullptr && std::strstr(reinterpret_cast<const char*>(extensions), "vertex_buffer_object") != nullptr;
    }();
    return enabled;
}

const void* bufferOffset(int byteOffset)
{
    return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(byteOffset));
}

void uploadDrawToGpu(DrawCmd& cmd)
{
    // Only large chunk lists are worth a VBO. Small coloured lists (the player
    // and item models) stay in client memory: GLES1 folds the constant-alpha
    // HUD fade into their colour array, and mixing a VBO with a client colour
    // pointer is driver-dependent.
    if (!gpuMeshesEnabled() || cmd.count <= 0 || cmd.pos.empty() || cmd.vbo != 0 || (cmd.count <= 4096 && !cmd.color.empty()))
    {
        return;
    }

    std::vector<float> packed;
    packed.reserve(cmd.pos.size() + cmd.color.size() + cmd.normal.size() + cmd.tex0.size() + cmd.tex1.size());
    packed.insert(packed.end(), cmd.pos.begin(), cmd.pos.end());
    const int colorStart = static_cast<int>(packed.size());
    packed.insert(packed.end(), cmd.color.begin(), cmd.color.end());
    const int normalStart = static_cast<int>(packed.size());
    packed.insert(packed.end(), cmd.normal.begin(), cmd.normal.end());
    const int tex0Start = static_cast<int>(packed.size());
    packed.insert(packed.end(), cmd.tex0.begin(), cmd.tex0.end());
    const int tex1Start = static_cast<int>(packed.size());
    packed.insert(packed.end(), cmd.tex1.begin(), cmd.tex1.end());

    GLuint buffer = 0;
    ::glGenBuffers(1, &buffer);
    if (buffer == 0)
    {
        return;
    }
    ::glBindBuffer(GL_ARRAY_BUFFER, buffer);
    ::glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(packed.size() * sizeof(float)), packed.data(), GL_STATIC_DRAW);
    ::glBindBuffer(GL_ARRAY_BUFFER, 0);

    cmd.vbo = buffer;
    cmd.colorOffset = colorStart * static_cast<int>(sizeof(float));
    cmd.normalOffset = normalStart * static_cast<int>(sizeof(float));
    cmd.tex0Offset = tex0Start * static_cast<int>(sizeof(float));
    cmd.tex1Offset = tex1Start * static_cast<int>(sizeof(float));

    // The GPU copy is authoritative now, so drop the CPU build arrays. The
    // coloured lists that reach here are chunk meshes, never drawn under a
    // constant-alpha HUD fade.
    std::vector<float>().swap(cmd.pos);
    std::vector<float>().swap(cmd.color);
    std::vector<float>().swap(cmd.normal);
    std::vector<float>().swap(cmd.tex0);
    std::vector<float>().swap(cmd.tex1);
}

void releaseListGpu(DisplayList& list)
{
    for (ListCmd& entry : list.cmds)
    {
        if (entry.isDraw && entry.draw.vbo != 0)
        {
            ::glDeleteBuffers(1, &entry.draw.vbo);
            entry.draw.vbo = 0;
        }
    }
}

void recordMatrix(const MatrixCmd& cmd)
{
    if (recordingList != nullptr)
    {
        ListCmd entry;
        entry.isDraw = false;
        entry.matrix = cmd;
        recordingList->cmds.push_back(entry);
        if (!recordingExecutes)
        {
            return;
        }
    }
    applyMatrix(cmd);
}

// ---------------------------------------------------------------------------
// Client array capture.
// ---------------------------------------------------------------------------
struct ArrayState
{
    bool enabled = false;
    GLint size = 0;
    GLint type = GL_FLOAT;
    GLint stride = 0;
    const unsigned char* ptr = nullptr;
};

ArrayState queryArray(GLenum cap, GLenum sizeName, GLenum typeName, GLenum strideName, GLenum pointerName)
{
    ArrayState state;
    state.enabled = glIsEnabled(cap) == GL_TRUE;
    if (sizeName != 0)
    {
        glGetIntegerv(sizeName, &state.size);
    }
    else
    {
        state.size = 3; // normals are always three components
    }
    glGetIntegerv(typeName, &state.type);
    glGetIntegerv(strideName, &state.stride);
    void* pointer = nullptr;
    glGetPointerv(pointerName, &pointer);
    state.ptr = static_cast<const unsigned char*>(pointer);
    return state;
}

int typeSize(GLenum type)
{
    switch (type)
    {
        case GL_FLOAT:
            return 4;
        case GL_SHORT:
        case GL_UNSIGNED_SHORT:
            return 2;
        case GL_BYTE:
        case GL_UNSIGNED_BYTE:
            return 1;
        default:
            return 4;
    }
}

float readComponent(const unsigned char* base, int index, GLenum type, bool normalized)
{
    switch (type)
    {
        case GL_FLOAT:
            return reinterpret_cast<const float*>(base)[index];
        case GL_SHORT:
        {
            const float value = static_cast<float>(reinterpret_cast<const GLshort*>(base)[index]);
            return normalized ? value / 32767.0f : value;
        }
        case GL_UNSIGNED_SHORT:
        {
            const float value = static_cast<float>(reinterpret_cast<const GLushort*>(base)[index]);
            return normalized ? value / 65535.0f : value;
        }
        case GL_BYTE:
        {
            const float value = static_cast<float>(reinterpret_cast<const GLbyte*>(base)[index]);
            return normalized ? value / 127.0f : value;
        }
        case GL_UNSIGNED_BYTE:
        {
            const float value = static_cast<float>(reinterpret_cast<const GLubyte*>(base)[index]);
            return normalized ? value / 255.0f : value;
        }
        default:
            return 0.0f;
    }
}

const unsigned char* elementPtr(const ArrayState& state, int vertexIndex)
{
    const int stride = state.stride != 0 ? state.stride : state.size * typeSize(state.type);
    return state.ptr + static_cast<std::size_t>(vertexIndex) * static_cast<std::size_t>(stride);
}

void appendVertex(DrawCmd& out, const DrawCmd& src, int index)
{
    for (int i = 0; i < 3; ++i)
    {
        out.pos.push_back(src.pos[static_cast<std::size_t>(index) * 3 + i]);
    }
    if (src.hasColor)
    {
        for (int i = 0; i < 4; ++i)
        {
            out.color.push_back(src.color[static_cast<std::size_t>(index) * 4 + i]);
        }
    }
    if (src.hasNormal)
    {
        for (int i = 0; i < 3; ++i)
        {
            out.normal.push_back(src.normal[static_cast<std::size_t>(index) * 3 + i]);
        }
    }
    if (src.hasTex0)
    {
        for (int i = 0; i < 2; ++i)
        {
            out.tex0.push_back(src.tex0[static_cast<std::size_t>(index) * 2 + i]);
        }
    }
    if (src.hasTex1)
    {
        for (int i = 0; i < 2; ++i)
        {
            out.tex1.push_back(src.tex1[static_cast<std::size_t>(index) * 2 + i]);
        }
    }
    ++out.count;
}

// GLES has no GL_QUADS; expand each quad into two triangles.
DrawCmd expandQuads(const DrawCmd& in)
{
    if (in.mode != GL_QUADS)
    {
        return in;
    }

    DrawCmd out;
    out.mode = GL_TRIANGLES;
    out.hasColor = in.hasColor;
    out.hasNormal = in.hasNormal;
    out.hasTex0 = in.hasTex0;
    out.hasTex1 = in.hasTex1;

    static const int order[6] = { 0, 1, 2, 0, 2, 3 };
    const int quads = in.count / 4;
    for (int q = 0; q < quads; ++q)
    {
        for (const int index : order)
        {
            appendVertex(out, in, q * 4 + index);
        }
    }
    // Keep a trailing partial quad drawable instead of dropping it.
    for (int i = quads * 4; i + 2 < in.count; i += 3)
    {
        appendVertex(out, in, i);
        appendVertex(out, in, i + 1);
        appendVertex(out, in, i + 2);
    }
    return out;
}

void applyTexGen(DrawCmd& cmd)
{
    // GLES1 has no texgen, so the S/T planes are evaluated here. Q is the
    // projective divisor: the End portal's particle field needs the divide or
    // it maps flat across the face.
    if ((texGenMask & (TexGenS | TexGenT)) == 0 || cmd.count == 0)
    {
        return;
    }

    const bool projective = (texGenMask & TexGenQ) != 0;
    cmd.tex0.assign(static_cast<std::size_t>(cmd.count) * 2, 0.0f);
    for (int i = 0; i < cmd.count; ++i)
    {
        const float x = cmd.pos[static_cast<std::size_t>(i) * 3 + 0];
        const float y = cmd.pos[static_cast<std::size_t>(i) * 3 + 1];
        const float z = cmd.pos[static_cast<std::size_t>(i) * 3 + 2];

        float s = texGenPlane[0][0] * x + texGenPlane[0][1] * y + texGenPlane[0][2] * z + texGenPlane[0][3];
        float t = texGenPlane[1][0] * x + texGenPlane[1][1] * y + texGenPlane[1][2] * z + texGenPlane[1][3];
        if (projective)
        {
            float q = texGenPlane[3][0] * x + texGenPlane[3][1] * y + texGenPlane[3][2] * z + texGenPlane[3][3];
            // q = 0 is the eye plane, where the divide is undefined; clamp
            // instead of emitting inf/NaN.
            if (std::fabs(q) < 1.0e-5f)
            {
                q = q < 0.0f ? -1.0e-5f : 1.0e-5f;
            }
            s /= q;
            t /= q;
        }
        cmd.tex0[static_cast<std::size_t>(i) * 2 + 0] = s;
        cmd.tex0[static_cast<std::size_t>(i) * 2 + 1] = t;
    }
    cmd.hasTex0 = true;
}

DrawCmd captureArrays(GLenum mode, GLint first, GLsizei count)
{
    DrawCmd cmd;
    cmd.mode = mode;
    if (count <= 0)
    {
        return cmd;
    }

    const ArrayState pos = queryArray(GL_VERTEX_ARRAY, GL_VERTEX_ARRAY_SIZE, GL_VERTEX_ARRAY_TYPE, GL_VERTEX_ARRAY_STRIDE, GL_VERTEX_ARRAY_POINTER);
    const ArrayState color = queryArray(GL_COLOR_ARRAY, GL_COLOR_ARRAY_SIZE, GL_COLOR_ARRAY_TYPE, GL_COLOR_ARRAY_STRIDE, GL_COLOR_ARRAY_POINTER);
    // GLES has no GL_NORMAL_ARRAY_SIZE; normals are fixed at three components.
    const ArrayState normal = queryArray(GL_NORMAL_ARRAY, 0, GL_NORMAL_ARRAY_TYPE, GL_NORMAL_ARRAY_STRIDE, GL_NORMAL_ARRAY_POINTER);

    const GLenum previousClientTexture = clientTexture;
    glClientActiveTexture(GL_TEXTURE0);
    const ArrayState tex0 = queryArray(GL_TEXTURE_COORD_ARRAY, GL_TEXTURE_COORD_ARRAY_SIZE, GL_TEXTURE_COORD_ARRAY_TYPE, GL_TEXTURE_COORD_ARRAY_STRIDE, GL_TEXTURE_COORD_ARRAY_POINTER);

    glClientActiveTexture(GL_TEXTURE1);
    const ArrayState tex1 = queryArray(GL_TEXTURE_COORD_ARRAY, GL_TEXTURE_COORD_ARRAY_SIZE, GL_TEXTURE_COORD_ARRAY_TYPE, GL_TEXTURE_COORD_ARRAY_STRIDE, GL_TEXTURE_COORD_ARRAY_POINTER);
    glClientActiveTexture(previousClientTexture);

    if (!pos.enabled || pos.ptr == nullptr)
    {
        return cmd;
    }

    cmd.hasColor = color.enabled && color.ptr != nullptr;
    cmd.hasNormal = normal.enabled && normal.ptr != nullptr;
    cmd.hasTex0 = tex0.enabled && tex0.ptr != nullptr;
    cmd.hasTex1 = tex1.enabled && tex1.ptr != nullptr;

    cmd.count = count;
    cmd.pos.resize(static_cast<std::size_t>(count) * 3);
    if (cmd.hasColor)
    {
        cmd.color.resize(static_cast<std::size_t>(count) * 4);
    }
    if (cmd.hasNormal)
    {
        cmd.normal.resize(static_cast<std::size_t>(count) * 3);
    }
    if (cmd.hasTex0)
    {
        cmd.tex0.resize(static_cast<std::size_t>(count) * 2);
    }
    if (cmd.hasTex1)
    {
        cmd.tex1.resize(static_cast<std::size_t>(count) * 2);
    }

    for (int i = 0; i < count; ++i)
    {
        const int sourceIndex = first + i;
        const unsigned char* p = elementPtr(pos, sourceIndex);
        cmd.pos[static_cast<std::size_t>(i) * 3 + 0] = readComponent(p, 0, pos.type, false);
        cmd.pos[static_cast<std::size_t>(i) * 3 + 1] = readComponent(p, 1, pos.type, false);
        cmd.pos[static_cast<std::size_t>(i) * 3 + 2] = pos.size >= 3 ? readComponent(p, 2, pos.type, false) : 0.0f;

        if (cmd.hasColor)
        {
            const unsigned char* c = elementPtr(color, sourceIndex);
            for (int k = 0; k < 4; ++k)
            {
                cmd.color[static_cast<std::size_t>(i) * 4 + k] = k < color.size ? readComponent(c, k, color.type, true) : 1.0f;
            }
        }
        if (cmd.hasNormal)
        {
            const unsigned char* n = elementPtr(normal, sourceIndex);
            for (int k = 0; k < 3; ++k)
            {
                cmd.normal[static_cast<std::size_t>(i) * 3 + k] = k < normal.size ? readComponent(n, k, normal.type, true) : 0.0f;
            }
        }
        if (cmd.hasTex0)
        {
            const unsigned char* t0 = elementPtr(tex0, sourceIndex);
            for (int k = 0; k < 2; ++k)
            {
                cmd.tex0[static_cast<std::size_t>(i) * 2 + k] = readComponent(t0, k, tex0.type, false);
            }
        }
        if (cmd.hasTex1)
        {
            const unsigned char* t1 = elementPtr(tex1, sourceIndex);
            for (int k = 0; k < 2; ++k)
            {
                cmd.tex1[static_cast<std::size_t>(i) * 2 + k] = readComponent(t1, k, tex1.type, false);
            }
        }
    }

    return cmd;
}

std::vector<float> scaledColorScratch;

void setColorMaterialAlpha(float alpha)
{
    if (!colorMaterialEnabled)
    {
        return;
    }
    const GLfloat material[4] = {currentColor[0], currentColor[1], currentColor[2], alpha};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, material);
}

void drawCmd(const DrawCmd& cmd)
{
    if (cmd.count <= 0 || (cmd.vbo == 0 && cmd.pos.empty()))
    {
        return;
    }

    // Small GPU meshes (the player model) keep CPU colours so the
    // constant-alpha fade can be folded in; chunk meshes never need it.
    const bool onGpu = cmd.vbo != 0;
    const bool foldConstantAlpha = constantAlphaBlend && blendConstantAlpha < 1.0f;
    const bool useClientColor = !onGpu || !cmd.color.empty();
    const float* colorData = cmd.color.data();
    bool colorOverridden = false;
    if (cmd.hasColor && foldConstantAlpha)
    {
        scaledColorScratch.resize(cmd.color.size());
        for (std::size_t i = 0; i + 3 < cmd.color.size(); i += 4)
        {
            scaledColorScratch[i + 0] = cmd.color[i + 0];
            scaledColorScratch[i + 1] = cmd.color[i + 1];
            scaledColorScratch[i + 2] = cmd.color[i + 2];
            scaledColorScratch[i + 3] = cmd.color[i + 3] * blendConstantAlpha;
        }
        colorData = scaledColorScratch.data();
        // The lit pipeline ignores vertex alpha; the material alpha is what
        // fades the previewed player model.
        setColorMaterialAlpha(currentColor[3] * blendConstantAlpha);
        colorOverridden = true;
    }
    else if (!cmd.hasColor && foldConstantAlpha && realColor4f != nullptr)
    {
        const float fadedAlpha = currentColor[3] * blendConstantAlpha;
        realColor4f(currentColor[0], currentColor[1], currentColor[2], fadedAlpha);
        setColorMaterialAlpha(fadedAlpha);
        colorOverridden = true;
    }

    GLint previousClientTexture = GL_TEXTURE0;
    glGetIntegerv(GL_CLIENT_ACTIVE_TEXTURE, &previousClientTexture);

    if (onGpu)
    {
        ::glBindBuffer(GL_ARRAY_BUFFER, cmd.vbo);
    }
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, onGpu ? bufferOffset(0) : cmd.pos.data());
    if (cmd.hasNormal)
    {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, onGpu ? bufferOffset(cmd.normalOffset) : cmd.normal.data());
    }
    else
    {
        glDisableClientState(GL_NORMAL_ARRAY);
    }

    glClientActiveTexture(GL_TEXTURE0);
    if (cmd.hasTex0)
    {
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0, onGpu ? bufferOffset(cmd.tex0Offset) : cmd.tex0.data());
    }
    else
    {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }

    glClientActiveTexture(GL_TEXTURE1);
    if (cmd.hasTex1)
    {
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0, onGpu ? bufferOffset(cmd.tex1Offset) : cmd.tex1.data());
    }
    else
    {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }

    // Set the colour array last: with a VBO bound, unbind it so GLES reads the
    // pointer as client memory. The other arrays already reference the VBO and
    // keep using it for this draw.
    if (cmd.hasColor)
    {
        if (useClientColor)
        {
            if (onGpu)
            {
                ::glBindBuffer(GL_ARRAY_BUFFER, 0);
            }
            glEnableClientState(GL_COLOR_ARRAY);
            glColorPointer(4, GL_FLOAT, 0, colorData);
        }
        else
        {
            glEnableClientState(GL_COLOR_ARRAY);
            glColorPointer(4, GL_FLOAT, 0, bufferOffset(cmd.colorOffset));
        }
    }
    else
    {
        glDisableClientState(GL_COLOR_ARRAY);
    }

    glClientActiveTexture(GL_TEXTURE0);
    if (realDrawArrays != nullptr)
    {
        realDrawArrays(cmd.mode, 0, cmd.count);
    }

    if (onGpu)
    {
        ::glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // The engine re-specifies its arrays before each draw, so leaving them
    // disabled avoids dangling pointers from released batches.
    glDisableClientState(GL_VERTEX_ARRAY);
    if (cmd.hasColor)
    {
        glDisableClientState(GL_COLOR_ARRAY);
    }
    if (cmd.hasNormal)
    {
        glDisableClientState(GL_NORMAL_ARRAY);
    }

    glClientActiveTexture(GL_TEXTURE0);
    if (cmd.hasTex0)
    {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }
    glClientActiveTexture(GL_TEXTURE1);
    if (cmd.hasTex1)
    {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }
    glClientActiveTexture(static_cast<GLenum>(previousClientTexture));
    if (colorOverridden)
    {
        if (realColor4f != nullptr)
        {
            realColor4f(currentColor[0], currentColor[1], currentColor[2], currentColor[3]);
        }
        setColorMaterialAlpha(currentColor[3]);
    }
}

struct ImmediateState
{
    bool active = false;
    GLenum mode = GL_TRIANGLES;
    std::vector<float> pos;
    std::vector<float> color;
    std::vector<float> normal;
    std::vector<float> tex;
    int count = 0;
};

ImmediateState immediate;

void flushImmediate()
{
    if (!immediate.active)
    {
        return;
    }

    DrawCmd cmd;
    cmd.mode = immediate.mode;
    cmd.count = immediate.count;
    cmd.pos = std::move(immediate.pos);
    cmd.color = std::move(immediate.color);
    cmd.normal = std::move(immediate.normal);
    cmd.tex0 = std::move(immediate.tex);
    cmd.hasColor = true;
    cmd.hasNormal = true;
    cmd.hasTex0 = true;

    immediate = ImmediateState();
    applyTexGen(cmd);
    submitDraw(expandQuads(cmd));
}

} // namespace

// ---------------------------------------------------------------------------
// Immediate-mode geometry (absent from GLES).
// ---------------------------------------------------------------------------
extern "C"
{

void glBegin(GLenum mode)
{
    if (immediate.active)
    {
        flushImmediate();
    }
    immediate = ImmediateState();
    immediate.active = true;
    immediate.mode = mode;
}

void glEnd()
{
    flushImmediate();
}

void glVertex2f(GLfloat x, GLfloat y)
{
    if (!immediate.active)
    {
        return;
    }
    immediate.pos.push_back(x);
    immediate.pos.push_back(y);
    immediate.pos.push_back(0.0f);
    immediate.color.insert(immediate.color.end(), currentColor, currentColor + 4);
    immediate.normal.insert(immediate.normal.end(), currentNormal, currentNormal + 3);
    immediate.tex.insert(immediate.tex.end(), currentTexCoord, currentTexCoord + 2);
    ++immediate.count;
}

void glVertex3f(GLfloat x, GLfloat y, GLfloat z)
{
    if (!immediate.active)
    {
        return;
    }
    immediate.pos.push_back(x);
    immediate.pos.push_back(y);
    immediate.pos.push_back(z);
    immediate.color.insert(immediate.color.end(), currentColor, currentColor + 4);
    immediate.normal.insert(immediate.normal.end(), currentNormal, currentNormal + 3);
    immediate.tex.insert(immediate.tex.end(), currentTexCoord, currentTexCoord + 2);
    ++immediate.count;
}

void glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
    currentColor[0] = red;
    currentColor[1] = green;
    currentColor[2] = blue;
    currentColor[3] = alpha;
    if (realColor4f != nullptr)
    {
        realColor4f(red, green, blue, alpha);
    }
    if (colorMaterialEnabled)
    {
        // GLES1 has no glColorMaterial; mirror the colour into the material so
        // entity tinting still works.
        const GLfloat material[4] = {red, green, blue, alpha};
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, material);
    }
}

void glColor3f(GLfloat red, GLfloat green, GLfloat blue)
{
    glColor4f(red, green, blue, 1.0f);
}

void glNormal3f(GLfloat nx, GLfloat ny, GLfloat nz)
{
    currentNormal[0] = nx;
    currentNormal[1] = ny;
    currentNormal[2] = nz;
    if (realNormal3f != nullptr)
    {
        realNormal3f(nx, ny, nz);
    }
}

void glTexCoord2f(GLfloat s, GLfloat t)
{
    currentTexCoord[0] = s;
    currentTexCoord[1] = t;
    if (realMultiTexCoord4f != nullptr)
    {
        realMultiTexCoord4f(GL_TEXTURE0, s, t, 0.0f, 1.0f);
    }
}

void glMultiTexCoord2f(GLenum target, GLfloat s, GLfloat t)
{
    if (target == GL_TEXTURE0)
    {
        currentTexCoord[0] = s;
        currentTexCoord[1] = t;
    }
    if (realMultiTexCoord4f != nullptr)
    {
        realMultiTexCoord4f(target, s, t, 0.0f, 1.0f);
    }
}

void glClientActiveTexture(GLenum texture)
{
    clientTexture = texture;
    if (realClientActiveTexture != nullptr)
    {
        realClientActiveTexture(texture);
    }
}

// The core matrix calls must be observed so display lists can record them.
void glPushMatrix()
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Push;
    recordMatrix(cmd);
}

void glPopMatrix()
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Pop;
    recordMatrix(cmd);
}

void glLoadIdentity()
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Identity;
    recordMatrix(cmd);
}

void glMatrixMode(GLenum mode)
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Mode;
    cmd.mode = mode;
    recordMatrix(cmd);
}

void glTranslatef(GLfloat x, GLfloat y, GLfloat z)
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Translate;
    cmd.f[0] = x;
    cmd.f[1] = y;
    cmd.f[2] = z;
    recordMatrix(cmd);
}

void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Rotate;
    cmd.f[0] = angle;
    cmd.f[1] = x;
    cmd.f[2] = y;
    cmd.f[3] = z;
    recordMatrix(cmd);
}

void glScalef(GLfloat x, GLfloat y, GLfloat z)
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Scale;
    cmd.f[0] = x;
    cmd.f[1] = y;
    cmd.f[2] = z;
    recordMatrix(cmd);
}

void glMultMatrixf(const GLfloat* m)
{
    MatrixCmd cmd;
    cmd.op = MatrixCmd::Mult;
    std::memcpy(cmd.f, m, sizeof(cmd.f));
    recordMatrix(cmd);
}

void glScaled(double x, double y, double z)
{
    glScalef(static_cast<GLfloat>(x), static_cast<GLfloat>(y), static_cast<GLfloat>(z));
}

void glOrtho(double left, double right, double bottom, double top, double zNear, double zFar)
{
    glOrthof(static_cast<GLfloat>(left), static_cast<GLfloat>(right), static_cast<GLfloat>(bottom), static_cast<GLfloat>(top), static_cast<GLfloat>(zNear), static_cast<GLfloat>(zFar));
}

void glFrustum(double left, double right, double bottom, double top, double zNear, double zFar)
{
    glFrustumf(static_cast<GLfloat>(left), static_cast<GLfloat>(right), static_cast<GLfloat>(bottom), static_cast<GLfloat>(top), static_cast<GLfloat>(zNear), static_cast<GLfloat>(zFar));
}

void glClearDepth(double depth)
{
    glClearDepthf(static_cast<GLfloat>(depth));
}

// ---------------------------------------------------------------------------
// Emulated caps and texgen.
// ---------------------------------------------------------------------------
void glEnable(GLenum cap)
{
    if (cap == GL_COLOR_MATERIAL)
    {
        colorMaterialEnabled = true;
        return;
    }
    switch (cap)
    {
        case GL_TEXTURE_GEN_S:
            texGenMask |= TexGenS;
            return;
        case GL_TEXTURE_GEN_T:
            texGenMask |= TexGenT;
            return;
        case GL_TEXTURE_GEN_R:
            texGenMask |= TexGenR;
            return;
        case GL_TEXTURE_GEN_Q:
            texGenMask |= TexGenQ;
            return;
        default:
            break;
    }
    if (realEnable != nullptr)
    {
        realEnable(cap);
    }
}

void glDisable(GLenum cap)
{
    if (cap == GL_COLOR_MATERIAL)
    {
        colorMaterialEnabled = false;
        return;
    }
    switch (cap)
    {
        case GL_TEXTURE_GEN_S:
            texGenMask &= ~TexGenS;
            return;
        case GL_TEXTURE_GEN_T:
            texGenMask &= ~TexGenT;
            return;
        case GL_TEXTURE_GEN_R:
            texGenMask &= ~TexGenR;
            return;
        case GL_TEXTURE_GEN_Q:
            texGenMask &= ~TexGenQ;
            return;
        default:
            break;
    }
    if (realDisable != nullptr)
    {
        realDisable(cap);
    }
}

void glTexGeni(GLenum coord, GLenum pname, GLint param)
{
    if (pname == GL_TEXTURE_GEN_MODE)
    {
        texGenMode = static_cast<GLenum>(param);
    }
    else if (coord >= GL_TEXTURE_GEN_S && coord <= GL_TEXTURE_GEN_Q)
    {
        texGenPlane[coord - GL_TEXTURE_GEN_S][0] = (param & 0x1) ? 1.0f : 0.0f;
    }
}

void glTexGenfv(GLenum coord, GLenum pname, const GLfloat* params)
{
    // GL_OBJECT_PLANE (0x2501) and GL_EYE_PLANE (0x2502) both carry the four
    // coefficients; the mode itself is set by GL_OBJECT_LINEAR/GL_EYE_LINEAR.
    if ((pname != GL_OBJECT_LINEAR && pname != 0x2501 && pname != 0x2502) || params == nullptr || coord < GL_TEXTURE_GEN_S || coord > GL_TEXTURE_GEN_Q)
    {
        return;
    }
    float plane[4] = { params[0], params[1], params[2], params[3] };
    if (pname == 0x2502)
    {
        // eye = M * obj, so the object-space plane is M^T * plane, using the
        // modelview current when the plane was set (camera plus the portal's
        // translate). The raw eye plane stretched the field.
        const float* m = modelview.current();
        for (int col = 0; col < 4; ++col)
        {
            float sum = 0.0f;
            for (int row = 0; row < 4; ++row)
            {
                sum += m[col * 4 + row] * params[row];
            }
            plane[col] = sum;
        }
    }
    std::memcpy(texGenPlane[coord - GL_TEXTURE_GEN_S], plane, sizeof(plane));
}

void glBlendFunc(GLenum source, GLenum destination)
{
    // 0x8003 = GL_CONSTANT_ALPHA, 0x8004 = GL_ONE_MINUS_CONSTANT_ALPHA.
    const bool sourceConstant = source == 0x8003;
    const bool destinationConstant = destination == 0x8004;
    constantAlphaBlend = sourceConstant || destinationConstant;
    if (realBlendFunc == nullptr)
    {
        return;
    }

    // GLES1 accepts colour factors only in the slot where the colour is
    // available: DST_COLOR as source, SRC_COLOR as destination. The
    // inverse-colour pass (crosshair, feedback fan) uses both illegal slots,
    // so it becomes GL_ONE/GL_ONE under GL_FUNC_SUBTRACT, which for its white
    // vertices is the 1 - dst the desktop blend produces.
    if (source == 0x0307 && destination == 0x0301) // GL_ONE_MINUS_DST_COLOR, GL_ONE_MINUS_SRC_COLOR
    {
        if (realBlendEquationOES != nullptr || realBlendEquationSeparateOES != nullptr)
        {
            setInvertedBlendEquation(true);
            invertedColourBlend = true;
            realBlendFunc(GL_ONE, GL_ONE);
            return;
        }
        // No blend subtraction: keep a dark silhouette rather than the flat
        // white quad an additive fallback produced.
        source = GL_ZERO;
        destination = 0x0301; // GL_ONE_MINUS_SRC_COLOR (legal as a destination)
    }
    if (invertedColourBlend)
    {
        setInvertedBlendEquation(false);
        invertedColourBlend = false;
    }

    if (source == 0x0300 || source == 0x0301) // GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR
    {
        // Not a legal source factor; additive avoids the black quad.
        source = GL_ONE;
    }
    if (destination == 0x0306 || destination == 0x0307) // GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR
    {
        // Not a legal destination factor. The glint's (DST_COLOR, DST_COLOR)
        // is a brightening dst*src + dst*dst; GL_ONE keeps that shape.
        destination = GL_ONE;
    }

    if (constantAlphaBlend)
    {
        realBlendFunc(sourceConstant ? GL_SRC_ALPHA : source, destinationConstant ? GL_ONE_MINUS_SRC_ALPHA : destination);
    }
    else
    {
        realBlendFunc(source, destination);
    }
}

void glFogi(GLenum pname, GLint param)
{
    // GLES1 only exposes the float form; fog modes and integers map directly.
    glFogf(pname, static_cast<GLfloat>(param));
}

void glColorMaterial(GLenum, GLenum)
{
    // State is tracked by glEnable/glDisable(GL_COLOR_MATERIAL); the engine
    // only ever asks for ambient+diffuse.
}

void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
    // GLES1 has no constant blend colour; the HUD only uses the alpha term,
    // which drawCmd folds into vertex alpha.
    (void)red;
    (void)green;
    (void)blue;
    blendConstantAlpha = alpha;
}

// ---------------------------------------------------------------------------
// Display lists.
// ---------------------------------------------------------------------------
GLuint glGenLists(GLsizei range)
{
    const GLuint base = nextDisplayList;
    nextDisplayList += static_cast<GLuint>(std::max<GLsizei>(range, 0));
    for (GLsizei i = 0; i < range; ++i)
    {
        displayLists[base + static_cast<GLuint>(i)] = DisplayList();
    }
    return base;
}

void glDeleteLists(GLuint list, GLsizei range)
{
    for (GLsizei i = 0; i < range; ++i)
    {
        const auto it = displayLists.find(list + static_cast<GLuint>(i));
        if (it != displayLists.end())
        {
            releaseListGpu(it->second);
            displayLists.erase(it);
        }
    }
}

void glNewList(GLuint list, GLenum mode)
{
    DisplayList& entry = displayLists[list];
    releaseListGpu(entry);
    entry.cmds.clear();
    recordingList = &entry;
    recordingExecutes = mode == GL_COMPILE_AND_EXECUTE;
}

void glEndList()
{
    if (recordingList != nullptr)
    {
        for (ListCmd& entry : recordingList->cmds)
        {
            if (entry.isDraw)
            {
                // Static geometry moves to a GPU buffer once, at build time.
                uploadDrawToGpu(entry.draw);
                if (entry.draw.vbo == 0)
                {
                    // No VBO path: keep the CPU copy, trimmed to size.
                    entry.draw.pos.shrink_to_fit();
                    entry.draw.color.shrink_to_fit();
                    entry.draw.normal.shrink_to_fit();
                    entry.draw.tex0.shrink_to_fit();
                    entry.draw.tex1.shrink_to_fit();
                }
            }
        }
        recordingList->cmds.shrink_to_fit();
    }
    recordingList = nullptr;
    recordingExecutes = false;
}

void glCallList(GLuint list)
{
    const auto it = displayLists.find(list);
    if (it == displayLists.end())
    {
        return;
    }
    for (const ListCmd& cmd : it->second.cmds)
    {
        if (cmd.isDraw)
        {
            drawCmd(cmd.draw);
        }
        else
        {
            applyMatrix(cmd.matrix);
        }
    }
}

void glCallLists(GLsizei count, GLenum type, const void* lists)
{
    if (lists == nullptr || type != GL_UNSIGNED_INT)
    {
        return;
    }
    const GLuint* ids = static_cast<const GLuint*>(lists);
    for (GLsizei i = 0; i < count; ++i)
    {
        glCallList(ids[i]);
    }
}

void glDrawArrays(GLenum mode, GLint first, GLsizei count)
{
    if (count <= 0)
    {
        return;
    }
    // Fast path: outside list recording the client arrays are already in
    // place, so draw directly instead of copying. GL_QUADS, generated texcoords
    // and constant-alpha blending need the capture path, since drawCmd folds
    // the blend constant into the colour for GLES1.
    const bool needsConstantAlpha = constantAlphaBlend && blendConstantAlpha < 1.0f;
    if (recordingList == nullptr && mode != GL_QUADS && !needsConstantAlpha && (texGenMask & (TexGenS | TexGenT)) == 0 && realDrawArrays != nullptr)
    {
        realDrawArrays(mode, first, count);
        return;
    }
    DrawCmd cmd = captureArrays(mode, first, count);
    applyTexGen(cmd);
    submitDraw(expandQuads(cmd));
}

// ---------------------------------------------------------------------------
// GLSL stubs: GLES1 has no shader pipeline. Reporting a failed compile makes
// the engine's optional gamma pass fall back to the normal framebuffer.
// ---------------------------------------------------------------------------
GLuint glCreateShader(GLenum)
{
    return 0;
}

void glShaderSource(GLuint, GLsizei, const char* const*, const GLint*)
{
}

void glCompileShader(GLuint)
{
}

void glGetShaderiv(GLuint, GLenum pname, GLint* params)
{
    if (params != nullptr)
    {
        *params = 0;
    }
}

void glGetShaderInfoLog(GLuint, GLsizei bufSize, GLsizei* length, char* infoLog)
{
    if (infoLog != nullptr && bufSize > 0)
    {
        std::snprintf(infoLog, static_cast<std::size_t>(bufSize), "shaders unavailable on GLES1");
    }
    if (length != nullptr)
    {
        *length = 0;
    }
}

GLuint glCreateProgram()
{
    return 0;
}

void glAttachShader(GLuint, GLuint)
{
}

void glLinkProgram(GLuint)
{
}

void glGetProgramiv(GLuint, GLenum pname, GLint* params)
{
    if (params != nullptr)
    {
        *params = 0;
    }
}

void glGetProgramInfoLog(GLuint, GLsizei bufSize, GLsizei* length, char* infoLog)
{
    if (infoLog != nullptr && bufSize > 0)
    {
        std::snprintf(infoLog, static_cast<std::size_t>(bufSize), "shaders unavailable on GLES1");
    }
    if (length != nullptr)
    {
        *length = 0;
    }
}

void glUseProgram(GLuint)
{
}

GLint glGetUniformLocation(GLuint, const char*)
{
    return -1;
}

void glUniform1f(GLint, GLfloat)
{
}

} // extern "C"

// ---------------------------------------------------------------------------
// LWJGL-style helpers and buffer wrappers from platform/GL.h.
// ---------------------------------------------------------------------------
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
    glGenBuffers(count, buffers);
}

void glBindBufferARB(GLBuint target, GLBuint buffer)
{
    glBindBuffer(target, buffer);
}

void glBufferDataARB(GLBuint target, const GLByteBuffer& buffer, GLBuint usage)
{
    glBufferData(target, static_cast<GLsizeiptr>(buffer.remaining()), buffer.ptr(), usage);
}

void glGenQueriesARB(GLIntBuffer&)
{
}

void glBeginQueryARB(GLBuint, GLBuint)
{
}

void glEndQueryARB(GLBuint)
{
}

void glGetQueryObjectuARB(GLBuint, GLBuint, GLIntBuffer& buffer)
{
    if (buffer.remaining() > 0)
    {
        // No occlusion queries on GLES1: report finished and visible, since 0
        // would cull every chunk.
        buffer.put(1);
    }
}

void glDeleteTextures(const GLIntBuffer& buffer)
{
    ::glDeleteTextures(static_cast<int>(buffer.remaining()), buffer.ptr());
}

void glCallLists(const GLIntBuffer& buffer)
{
    const std::size_t count = buffer.remaining();
    for (std::size_t i = 0; i < count; ++i)
    {
        ::glCallList(buffer.get(buffer.position + i));
    }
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
    glTexGenfv(coord, pname, buffer.ptr());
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

void gluMultMatrixVecf(const float* m, const float* in, float* out)
{
    for (int i = 0; i < 4; i++)
    {
        out[i] = in[0] * m[0 * 4 + i] + in[1] * m[1 * 4 + i] + in[2] * m[2 * 4 + i] + in[3] * m[3 * 4 + i];
    }
}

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

    float in[4] = { winx, winy, winz, 1.0f };
    in[0] = (in[0] - static_cast<GLBfloat>(view[0])) / static_cast<GLBfloat>(view[2]);
    in[1] = (in[1] - static_cast<GLBfloat>(view[1])) / static_cast<GLBfloat>(view[3]);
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
    const float f = 1.0f / std::tan(fovy * static_cast<GLBfloat>(3.14159265358979323846) / 360.0f);
    const float m[16] = { f / aspect, 0.0f, 0.0f, 0.0f, 0.0f, f, 0.0f, 0.0f, 0.0f, 0.0f, (zFar + zNear) / (zNear - zFar), -1.0f, 0.0f, 0.0f, (2.0f * zFar * zNear) / (zNear - zFar), 0.0f };
    ::glMultMatrixf(m);
}

GLCapabilities glbGetCapabilities()
{
    // Multitexture and the fixed-function path are core GLES1; ARB queries and
    // VBOs are not, so the engine uses client arrays. There is no SRC_COLOR
    // source factor either, so the glint path takes its squared-texture
    // emulation.
    return GLCapabilities{ true, true, false, false, false };
}

} // namespace RevisionEngine::platform

// ---------------------------------------------------------------------------
// Between GL.h and GLES headers some names need to remain importable by the
// engine's translation units; the definitions above satisfy those symbols.
// ---------------------------------------------------------------------------
