#include "client/renderer/Tessellator.h"

#include <bit>
#include <cmath>
#include <stdexcept>

#include "client/renderer/OpenGlHelper.h"

namespace RevisionEngine
{

namespace
{

// Java (int)float: truncation toward zero with saturation at the int
// bounds (NaN -> 0, +inf -> Integer.MAX_VALUE, -inf -> Integer.MIN_VALUE).
int javaFloatToInt(float f)
{
    if (std::isnan(f))
    {
        return 0;
    }
    if (f >= 2147483647.0f)
    {
        return 0x7fffffff;
    }
    if (f <= -2147483648.0f)
    {
        return static_cast<int>(0x80000000u);
    }
    return static_cast<int>(f);
}

// Java (byte)int: keep the low 8 bits, sign-extended.
std::int8_t toByte(int i)
{
    unsigned char u = static_cast<unsigned char>(i & 0xff);
    if (u < 128)
    {
        return static_cast<std::int8_t>(u);
    }
    return static_cast<std::int8_t>(static_cast<int>(u) - 256);
}

int floatToRawIntBits(float f)
{
    return std::bit_cast<int>(f);
}

} // namespace

bool Tessellator::convertQuadsToTriangles = false;
bool Tessellator::tryVBO = false;
float Tessellator::colorAlphaMultiplier = 1.0f;
Tessellator Tessellator::instance(0x200000);

Tessellator::Tessellator(int i)
{
    vertexCount = 0;
    hasColor = false;
    hasTexture = false;
    hasBrightness = false;
    hasNormals = false;
    rawBufferIndex = 0;
    addedVertices = 0;
    isColorDisabled = false;
    isDrawing = false;
    useVBO = false;
    vboIndex = 0;
    vboCount = 10;
    bufferSize = i;
    textureU = 0.0;
    textureV = 0.0;
    brightness = 0;
    color = 0;
    drawMode = 0;
    xOffset = 0.0;
    yOffset = 0.0;
    zOffset = 0.0;
    normal = 0;
    byteBuffer = GLAllocation::createDirectByteBuffer(i * 4);
    intBuffer = byteBuffer.asIntBuffer();
    floatBuffer = byteBuffer.asFloatBuffer();
    shortBuffer = byteBuffer.asShortBuffer();
    rawBuffer.assign(static_cast<std::size_t>(i), 0);
    useVBO = Tessellator::tryVBO && RevisionEngine::platform::glbGetCapabilities().arbVertexBufferObject;
    if (useVBO)
    {
        vertexBuffers = GLAllocation::createDirectIntBuffer(vboCount);
        RevisionEngine::platform::glGenBuffersARB(
            static_cast<int>(vertexBuffers.remaining()), vertexBuffers.ptr());
    }
}

int Tessellator::draw()
{
    if (!isDrawing)
    {
        throw std::runtime_error("Not tesselating!");
    }
    isDrawing = false;
    if (vertexCount > 0)
    {
        intBuffer.clear();
        intBuffer.put(rawBuffer.data(), 0, static_cast<std::size_t>(rawBufferIndex));
        byteBuffer.position = 0;
        byteBuffer.limit = static_cast<std::size_t>(rawBufferIndex * 4);
        if (useVBO)
        {
            vboIndex = (vboIndex + 1) % vboCount;
            RevisionEngine::platform::glBindBufferARB(
                34962, static_cast<GLBuint>(vertexBuffers.get(static_cast<std::size_t>(vboIndex))));
            RevisionEngine::platform::glBufferDataARB(34962, byteBuffer, 35040);
        }
        if (hasTexture)
        {
            if (useVBO)
            {
                RevisionEngine::platform::glTexCoordPointer(2, 5126, 32, static_cast<std::int64_t>(12));
            }
            else
            {
                floatBuffer.position = 3;
                RevisionEngine::platform::glTexCoordPointer(2, 32, floatBuffer);
            }
            glEnableClientState(32888);
        }
        if (hasBrightness)
        {
            OpenGlHelper::setClientActiveTexture(OpenGlHelper::lightmapEnabled);
            if (useVBO)
            {
                RevisionEngine::platform::glTexCoordPointer(2, 5122, 32, static_cast<std::int64_t>(28));
            }
            else
            {
                shortBuffer.position = 14;
                RevisionEngine::platform::glTexCoordPointer(2, 32, shortBuffer);
            }
            glEnableClientState(32888);
            OpenGlHelper::setClientActiveTexture(OpenGlHelper::lightmapDisabled);
        }
        if (hasColor)
        {
            if (useVBO)
            {
                RevisionEngine::platform::glColorPointer(4, 5121, 32, static_cast<std::int64_t>(20));
            }
            else
            {
                byteBuffer.position = 20;
                RevisionEngine::platform::glColorPointer(4, true, 32, byteBuffer);
            }
            glEnableClientState(32886);
        }
        if (hasNormals)
        {
            if (useVBO)
            {
                RevisionEngine::platform::glNormalPointer(5121, 32, static_cast<std::int64_t>(24));
            }
            else
            {
                byteBuffer.position = 24;
                RevisionEngine::platform::glNormalPointer(32, byteBuffer);
            }
            glEnableClientState(32885);
        }
        if (useVBO)
        {
            RevisionEngine::platform::glVertexPointer(3, 5126, 32, static_cast<std::int64_t>(0));
        }
        else
        {
            floatBuffer.position = 0;
            RevisionEngine::platform::glVertexPointer(3, 32, floatBuffer);
        }
        glEnableClientState(32884);
        if (drawMode == 7 && Tessellator::convertQuadsToTriangles)
        {
            glDrawArrays(4, 0, vertexCount);
        }
        else
        {
            glDrawArrays(drawMode, 0, vertexCount);
        }
        glDisableClientState(32884);
        if (hasTexture)
        {
            glDisableClientState(32888);
        }
        if (hasBrightness)
        {
            OpenGlHelper::setClientActiveTexture(OpenGlHelper::lightmapEnabled);
            glDisableClientState(32888);
            OpenGlHelper::setClientActiveTexture(OpenGlHelper::lightmapDisabled);
        }
        if (hasColor)
        {
            glDisableClientState(32886);
        }
        if (hasNormals)
        {
            glDisableClientState(32885);
        }
    }
    int i = rawBufferIndex * 4;
    reset();
    return i;
}

void Tessellator::reset()
{
    vertexCount = 0;
    byteBuffer.clear();
    rawBufferIndex = 0;
    addedVertices = 0;
}

void Tessellator::startDrawingQuads()
{
    startDrawing(7);
}

void Tessellator::startDrawing(int i)
{
    if (isDrawing)
    {
        throw std::runtime_error("Already tesselating!");
    }
    isDrawing = true;
    reset();
    drawMode = i;
    hasNormals = false;
    hasColor = false;
    hasTexture = false;
    hasBrightness = false;
    isColorDisabled = false;
}

void Tessellator::setTextureUV(double d, double d1)
{
    hasTexture = true;
    textureU = d;
    textureV = d1;
}

void Tessellator::setBrightness(int i)
{
    hasBrightness = true;
    brightness = i;
}

void Tessellator::setColorOpaque_F(float f, float f1, float f2)
{
    setColorOpaque(javaFloatToInt(f * 255.0f), javaFloatToInt(f1 * 255.0f), javaFloatToInt(f2 * 255.0f));
}

void Tessellator::setColorRGBA_F(float f, float f1, float f2, float f3)
{
    setColorRGBA(javaFloatToInt(f * 255.0f), javaFloatToInt(f1 * 255.0f), javaFloatToInt(f2 * 255.0f), javaFloatToInt(f3 * 255.0f));
}

void Tessellator::setColorOpaque(int i, int j, int k)
{
    setColorRGBA(i, j, k, 255);
}

void Tessellator::setColorAlphaMultiplier(float f)
{
    colorAlphaMultiplier = f;
}

void Tessellator::setColorRGBA(int i, int j, int k, int l)
{
    if (isColorDisabled)
    {
        return;
    }
    if (colorAlphaMultiplier != 1.0f)
    {
        l = static_cast<int>(static_cast<float>(l) * colorAlphaMultiplier);
    }
    if (i > 255)
    {
        i = 255;
    }
    if (j > 255)
    {
        j = 255;
    }
    if (k > 255)
    {
        k = 255;
    }
    if (l > 255)
    {
        l = 255;
    }
    if (i < 0)
    {
        i = 0;
    }
    if (j < 0)
    {
        j = 0;
    }
    if (k < 0)
    {
        k = 0;
    }
    if (l < 0)
    {
        l = 0;
    }
    hasColor = true;
    if constexpr (std::endian::native == std::endian::little)
    {
        color = l << 24 | k << 16 | j << 8 | i;
    }
    else
    {
        color = i << 24 | j << 16 | k << 8 | l;
    }
}

void Tessellator::addVertexWithUV(double d, double d1, double d2, double d3, double d4)
{
    setTextureUV(d3, d4);
    addVertex(d, d1, d2);
}

void Tessellator::addVertex(double d, double d1, double d2)
{
    addedVertices++;
    if (drawMode == 7 && Tessellator::convertQuadsToTriangles && addedVertices % 4 == 0)
    {
        for (int i = 0; i < 2; i++)
        {
            int j = 8 * (3 - i);
            if (hasTexture)
            {
                rawBuffer[static_cast<std::size_t>(rawBufferIndex + 3)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 3)];
                rawBuffer[static_cast<std::size_t>(rawBufferIndex + 4)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 4)];
            }
            if (hasBrightness)
            {
                rawBuffer[static_cast<std::size_t>(rawBufferIndex + 7)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 7)];
            }
            if (hasColor)
            {
                rawBuffer[static_cast<std::size_t>(rawBufferIndex + 5)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 5)];
            }
            rawBuffer[static_cast<std::size_t>(rawBufferIndex + 0)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 0)];
            rawBuffer[static_cast<std::size_t>(rawBufferIndex + 1)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 1)];
            rawBuffer[static_cast<std::size_t>(rawBufferIndex + 2)] = rawBuffer[static_cast<std::size_t>(rawBufferIndex - j + 2)];
            vertexCount++;
            rawBufferIndex += 8;
        }
    }
    if (hasTexture)
    {
        rawBuffer[static_cast<std::size_t>(rawBufferIndex + 3)] = floatToRawIntBits(static_cast<float>(textureU));
        rawBuffer[static_cast<std::size_t>(rawBufferIndex + 4)] = floatToRawIntBits(static_cast<float>(textureV));
    }
    if (hasBrightness)
    {
        rawBuffer[static_cast<std::size_t>(rawBufferIndex + 7)] = brightness;
    }
    if (hasColor)
    {
        rawBuffer[static_cast<std::size_t>(rawBufferIndex + 5)] = color;
    }
    if (hasNormals)
    {
        rawBuffer[static_cast<std::size_t>(rawBufferIndex + 6)] = normal;
    }
    rawBuffer[static_cast<std::size_t>(rawBufferIndex + 0)] = floatToRawIntBits(static_cast<float>(d + xOffset));
    rawBuffer[static_cast<std::size_t>(rawBufferIndex + 1)] = floatToRawIntBits(static_cast<float>(d1 + yOffset));
    rawBuffer[static_cast<std::size_t>(rawBufferIndex + 2)] = floatToRawIntBits(static_cast<float>(d2 + zOffset));
    rawBufferIndex += 8;
    vertexCount++;
    if (vertexCount % 4 == 0 && rawBufferIndex >= bufferSize - 32)
    {
        draw();
        isDrawing = true;
    }
}

void Tessellator::setColorOpaque_I(int i)
{
    int j = i >> 16 & 0xff;
    int k = i >> 8 & 0xff;
    int l = i & 0xff;
    setColorOpaque(j, k, l);
}

void Tessellator::setColorRGBA_I(int i, int j)
{
    int k = i >> 16 & 0xff;
    int l = i >> 8 & 0xff;
    int i1 = i & 0xff;
    setColorRGBA(k, l, i1, j);
}

void Tessellator::disableColor()
{
    isColorDisabled = true;
}

void Tessellator::setNormal(float f, float f1, float f2)
{
    hasNormals = true;
    std::int8_t byte0 = toByte(javaFloatToInt(f * 127.0f));
    std::int8_t byte1 = toByte(javaFloatToInt(f1 * 127.0f));
    std::int8_t byte2 = toByte(javaFloatToInt(f2 * 127.0f));
    normal = (byte0 & 0xff) | (byte1 & 0xff) << 8 | (byte2 & 0xff) << 16;
}

void Tessellator::setTranslationD(double d, double d1, double d2)
{
    xOffset = d;
    yOffset = d1;
    zOffset = d2;
}

void Tessellator::setTranslationF(float f, float f1, float f2)
{
    xOffset += f;
    yOffset += f1;
    zOffset += f2;
}

void Tessellator::setTryVBOHarness(bool v)
{
    Tessellator::tryVBO = v;
}

void Tessellator::setConvertQuadsToTrianglesHarness(bool v)
{
    Tessellator::convertQuadsToTriangles = v;
}

bool Tessellator::getConvertQuadsToTriangles()
{
    return Tessellator::convertQuadsToTriangles;
}

bool Tessellator::getUseVBO() const
{
    return useVBO;
}

bool Tessellator::getIsDrawing() const
{
    return isDrawing;
}

int Tessellator::getVertexCount() const
{
    return vertexCount;
}

int Tessellator::getRawBufferIndex() const
{
    return rawBufferIndex;
}

int Tessellator::getAddedVertices() const
{
    return addedVertices;
}

const std::vector<int>& Tessellator::getRawBuffer() const
{
    return rawBuffer;
}

int Tessellator::rawBufferAt(std::size_t i) const
{
    return rawBuffer[i];
}

const RevisionEngine::platform::GLByteBuffer& Tessellator::getByteBuffer() const
{
    return byteBuffer;
}

const RevisionEngine::platform::GLIntBuffer& Tessellator::getIntBuffer() const
{
    return intBuffer;
}

const RevisionEngine::platform::GLFloatBuffer& Tessellator::getFloatBuffer() const
{
    return floatBuffer;
}

const RevisionEngine::platform::GLShortBuffer& Tessellator::getShortBuffer() const
{
    return shortBuffer;
}

const RevisionEngine::platform::GLIntBuffer& Tessellator::getVertexBuffers() const
{
    return vertexBuffers;
}

int Tessellator::getVboIndex() const
{
    return vboIndex;
}

int Tessellator::getVboCount() const
{
    return vboCount;
}

int Tessellator::getDrawMode() const
{
    return drawMode;
}

bool Tessellator::getHasTexture() const
{
    return hasTexture;
}

bool Tessellator::getHasColor() const
{
    return hasColor;
}

bool Tessellator::getHasBrightness() const
{
    return hasBrightness;
}

bool Tessellator::getHasNormals() const
{
    return hasNormals;
}

bool Tessellator::getIsColorDisabled() const
{
    return isColorDisabled;
}

int Tessellator::getBufferSize() const
{
    return bufferSize;
}

double Tessellator::getTextureU() const
{
    return textureU;
}

double Tessellator::getTextureV() const
{
    return textureV;
}

int Tessellator::getBrightness() const
{
    return brightness;
}

int Tessellator::getColor() const
{
    return color;
}

double Tessellator::getXOffset() const
{
    return xOffset;
}

double Tessellator::getYOffset() const
{
    return yOffset;
}

double Tessellator::getZOffset() const
{
    return zOffset;
}

int Tessellator::getNormal() const
{
    return normal;
}

} // namespace RevisionEngine
