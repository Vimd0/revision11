#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "platform/GL.h"
#include "client/renderer/GLAllocation.h"

namespace RevisionEngine
{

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

    static void setTryVBOHarness(bool v);
    static void setConvertQuadsToTrianglesHarness(bool v);
    static void setColorAlphaMultiplier(float f);
    static bool getConvertQuadsToTriangles();
    bool getUseVBO() const;
    bool getIsDrawing() const;
    int getVertexCount() const;
    int getRawBufferIndex() const;
    int getAddedVertices() const;
    const std::vector<int>& getRawBuffer() const;
    int rawBufferAt(std::size_t i) const;
    const RevisionEngine::platform::GLByteBuffer& getByteBuffer() const;
    const RevisionEngine::platform::GLIntBuffer& getIntBuffer() const;
    const RevisionEngine::platform::GLFloatBuffer& getFloatBuffer() const;
    const RevisionEngine::platform::GLShortBuffer& getShortBuffer() const;
    const RevisionEngine::platform::GLIntBuffer& getVertexBuffers() const;
    int getVboIndex() const;
    int getVboCount() const;
    int getDrawMode() const;
    bool getHasTexture() const;
    bool getHasColor() const;
    bool getHasBrightness() const;
    bool getHasNormals() const;
    bool getIsColorDisabled() const;
    int getBufferSize() const;
    double getTextureU() const;
    double getTextureV() const;
    int getBrightness() const;
    int getColor() const;
    double getXOffset() const;
    double getYOffset() const;
    double getZOffset() const;
    int getNormal() const;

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
