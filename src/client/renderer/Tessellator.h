#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "platform/GL.h"
#include "client/renderer/GLAllocation.h"

namespace RevisionEngine
{

// Builds vertex buffers for quads and lines and flushes them to OpenGL.
class Tessellator
{
public:
    Tessellator(int i);
    ~Tessellator() = default;
    Tessellator(const Tessellator&) = delete;
    Tessellator& operator=(const Tessellator&) = delete;

    static Tessellator instance;

    int draw();
    void startDrawingQuads();
    void startDrawing(int i);
    void setTextureUV(double d, double d1);
    void setBrightness(int i);
    void setColorOpaque_F(float f, float f1, float f2);
    void setColorRGBA_F(float f, float f1, float f2, float f3);
    void setColorOpaque(int i, int j, int k);
    void setColorRGBA(int i, int j, int k, int l);
    void addVertexWithUV(double d, double d1, double d2, double d3, double d4);
    void addVertex(double d, double d1, double d2);
    void setColorOpaque_I(int i);
    void setColorRGBA_I(int i, int j);
    void disableColor();
    void setNormal(float f, float f1, float f2);
    void setTranslationD(double d, double d1, double d2);
    void setTranslationF(float f, float f1, float f2);

    static void setColorAlphaMultiplier(float f);
    int getBrightness() const;
    double getYOffset() const;

private:
    static bool convertQuadsToTriangles;
    static bool tryVBO;
    static float colorAlphaMultiplier;

    RevisionEngine::platform::GLByteBuffer byteBuffer;
    RevisionEngine::platform::GLIntBuffer intBuffer;
    RevisionEngine::platform::GLFloatBuffer floatBuffer;
    RevisionEngine::platform::GLShortBuffer shortBuffer;
    std::vector<int> rawBuffer;
    int vertexCount;
    double textureU;
    double textureV;
    int brightness;
    int color;
    bool hasColor;
    bool hasTexture;
    bool hasBrightness;
    bool hasNormals;
    int rawBufferIndex;
    int addedVertices;
    bool isColorDisabled;
    int drawMode;
    double xOffset;
    double yOffset;
    double zOffset;
    int normal;
    bool isDrawing;
    bool useVBO;
    RevisionEngine::platform::GLIntBuffer vertexBuffers;
    int vboIndex;
    int vboCount;
    int bufferSize;

    void reset();
};

} // namespace RevisionEngine
