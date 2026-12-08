#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>

// ------------------------------------------------------------------
// GL bridge types for the GL foundation classes; safe alongside
// <GL/glew.h> (no GL function declarations). glbGetCapabilities() mirrors
// Java's GLContext.getCapabilities(). The buffer classes model java.nio
// direct buffers (all four views share one backing array via shared_ptr;
// native byte order - little-endian, as the pinned JRE 8 build).
// ------------------------------------------------------------------

// GL bridge scalar types, at global scope so the extern "C" declarations in
// GL.h and the port classes can use them unqualified. Distinct names
// (GLB* = GL Bridge) avoid clashing with GLEW's GLuint/GLfloat etc.
typedef unsigned int GLBuint;
typedef float GLBfloat;

#if defined(_WIN32) && !defined(_WIN64)
#  define GLBCALL __stdcall
#else
#  define GLBCALL
#endif

namespace RevisionEngine::platform
{

struct GLCapabilities
{
    bool arbMultitexture;
    bool openGL13;
    bool arbOcclusionQuery;
    bool arbVertexBufferObject;
    bool blendSrcColor;
};

GLCapabilities glbGetCapabilities();

class GLByteBuffer;
class GLIntBuffer;
class GLFloatBuffer;
class GLShortBuffer;

class GLByteBuffer
{
public:
    std::shared_ptr<std::vector<unsigned char>> storage;
    std::size_t byteBase;
    std::size_t position;
    std::size_t limit;
    std::size_t capacity;

    GLByteBuffer() : storage(), byteBase(0), position(0), limit(0), capacity(0)
    {
    }

    explicit GLByteBuffer(std::size_t cap) : storage(std::make_shared<std::vector<unsigned char>>(cap)), byteBase(0), position(0), limit(cap), capacity(cap)
    {
    }

    GLByteBuffer(std::shared_ptr<std::vector<unsigned char>> s, std::size_t base, std::size_t cap) : storage(std::move(s)), byteBase(base), position(0), limit(cap), capacity(cap)
    {
    }

    void flip()
    {
        limit = position;
        position = 0;
    }

    void clear()
    {
        position = 0;
        limit = capacity;
    }

    std::size_t remaining() const
    {
        return limit > position ? limit - position : 0;
    }

    unsigned char* ptr()
    {
        return storage->data() + byteBase + position;
    }

    const unsigned char* ptr() const
    {
        return storage->data() + byteBase + position;
    }

    unsigned char get(std::size_t i) const
    {
        return (*storage)[byteBase + i];
    }

    void put(unsigned char v)
    {
        if (position >= limit)
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        (*storage)[byteBase + position++] = v;
    }

    // Java ByteBuffer.put(byte[]): copies the array at the current position.
    void put(const unsigned char* src, std::size_t length)
    {
        if (length > remaining())
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        std::memcpy(storage->data() + byteBase + position, src, length);
        position += length;
    }

    // Java ByteBuffer.getInt(int)/putInt(int) at an absolute byte offset,
    // host native byte order (little-endian, matching the pinned JRE 8).
    // RenderEngine uses these to build mipmap levels from imageData.
    int getInt(std::size_t byteOffset) const
    {
        int v;
        std::memcpy(&v, storage->data() + byteBase + byteOffset, 4);
        return v;
    }

    void putInt(std::size_t byteOffset, int v)
    {
        std::memcpy(storage->data() + byteBase + byteOffset, &v, 4);
    }

    GLIntBuffer asIntBuffer();
    GLFloatBuffer asFloatBuffer();
    GLShortBuffer asShortBuffer();
};

class GLIntBuffer
{
public:
    std::shared_ptr<std::vector<unsigned char>> storage;
    std::size_t byteBase;
    std::size_t position;
    std::size_t limit;
    std::size_t capacity;

    GLIntBuffer() : storage(), byteBase(0), position(0), limit(0), capacity(0)
    {
    }

    GLIntBuffer(std::shared_ptr<std::vector<unsigned char>> s, std::size_t base, std::size_t cap) : storage(std::move(s)), byteBase(base), position(0), limit(cap), capacity(cap)
    {
    }

    void flip()
    {
        limit = position;
        position = 0;
    }

    void clear()
    {
        position = 0;
        limit = capacity;
    }

    std::size_t remaining() const
    {
        return limit > position ? limit - position : 0;
    }

    GLBuint* ptr()
    {
        return reinterpret_cast<GLBuint*>(storage->data() + byteBase + position * 4);
    }

    const GLBuint* ptr() const
    {
        return reinterpret_cast<const GLBuint*>(storage->data() + byteBase + position * 4);
    }

    unsigned int get(std::size_t i) const
    {
        unsigned int v;
        std::memcpy(&v, storage->data() + byteBase + i * 4, 4);
        return v;
    }

    void put(unsigned int v)
    {
        if (position >= limit)
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        std::memcpy(storage->data() + byteBase + position * 4, &v, 4);
        position++;
    }

    // Java IntBuffer.put(int[], int offset, int length).
    void put(const int* src, std::size_t offset, std::size_t length)
    {
        if (length > remaining())
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        std::memcpy(storage->data() + byteBase + position * 4, src + offset, length * 4);
        position += length;
    }
};

class GLFloatBuffer
{
public:
    std::shared_ptr<std::vector<unsigned char>> storage;
    std::size_t byteBase;
    std::size_t position;
    std::size_t limit;
    std::size_t capacity;

    GLFloatBuffer() : storage(), byteBase(0), position(0), limit(0), capacity(0)
    {
    }

    GLFloatBuffer(std::shared_ptr<std::vector<unsigned char>> s, std::size_t base, std::size_t cap) : storage(std::move(s)), byteBase(base), position(0), limit(cap), capacity(cap)
    {
    }

    void flip()
    {
        limit = position;
        position = 0;
    }

    void clear()
    {
        position = 0;
        limit = capacity;
    }

    std::size_t remaining() const
    {
        return limit > position ? limit - position : 0;
    }

    float* ptr()
    {
        return reinterpret_cast<float*>(storage->data() + byteBase + position * 4);
    }

    const float* ptr() const
    {
        return reinterpret_cast<const float*>(storage->data() + byteBase + position * 4);
    }

    float get(std::size_t i) const
    {
        float v;
        std::memcpy(&v, storage->data() + byteBase + i * 4, 4);
        return v;
    }

    void put(float v)
    {
        if (position >= limit)
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        std::memcpy(storage->data() + byteBase + position * 4, &v, 4);
        position++;
    }

    // Java FloatBuffer.get(float[]): reads remaining() elements (or length,
    // whichever is smaller) into dest, advancing position.
    void get(float* dest, std::size_t length)
    {
        if (length > remaining())
        {
            throw std::overflow_error("java.nio.BufferUnderflowException");
        }
        std::memcpy(dest, storage->data() + byteBase + position * 4, length * 4);
        position += length;
    }
};

class GLShortBuffer
{
public:
    std::shared_ptr<std::vector<unsigned char>> storage;
    std::size_t byteBase;
    std::size_t position;
    std::size_t limit;
    std::size_t capacity;

    GLShortBuffer() : storage(), byteBase(0), position(0), limit(0), capacity(0)
    {
    }

    GLShortBuffer(std::shared_ptr<std::vector<unsigned char>> s, std::size_t base, std::size_t cap) : storage(std::move(s)), byteBase(base), position(0), limit(cap), capacity(cap)
    {
    }

    void flip()
    {
        limit = position;
        position = 0;
    }

    void clear()
    {
        position = 0;
        limit = capacity;
    }

    std::size_t remaining() const
    {
        return limit > position ? limit - position : 0;
    }

    short* ptr()
    {
        return reinterpret_cast<short*>(storage->data() + byteBase + position * 2);
    }

    const short* ptr() const
    {
        return reinterpret_cast<const short*>(storage->data() + byteBase + position * 2);
    }

    short get(std::size_t i) const
    {
        short v;
        std::memcpy(&v, storage->data() + byteBase + i * 2, 2);
        return v;
    }

    void put(short v)
    {
        if (position >= limit)
        {
            throw std::overflow_error("java.nio.BufferOverflowException");
        }
        std::memcpy(storage->data() + byteBase + position * 2, &v, 2);
        position++;
    }
};

inline GLIntBuffer GLByteBuffer::asIntBuffer()
{
    return GLIntBuffer(storage, byteBase + position, remaining() / 4);
}

inline GLFloatBuffer GLByteBuffer::asFloatBuffer()
{
    return GLFloatBuffer(storage, byteBase + position, remaining() / 4);
}

inline GLShortBuffer GLByteBuffer::asShortBuffer()
{
    return GLShortBuffer(storage, byteBase + position, remaining() / 2);
}

} // namespace RevisionEngine::platform
