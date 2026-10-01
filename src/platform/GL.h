#pragma once

#include "platform/GLTypes.h"

// Minimal GL bridge for GLAllocation/OpenGlCapsChecker/OpenGlHelper.
// Real build: glGenLists/glGenTextures/glDeleteLists/glDeleteTextures come
// from opengl32.lib (__stdcall); the 3 GL 1.3 multitexture calls
// (glActiveTexture/glClientActiveTexture/glMultiTexCoord2f, __cdecl) are
// defined in GL.cpp vs GLEW's table; harnesses link their own stubs.
// Do not include <GL/glew.h> in this TU.

#ifdef __cplusplus
extern "C" {
#endif

GLBuint __stdcall glGenLists(int range);
void __stdcall glGenTextures(int count, GLBuint* textures);
void __stdcall glDeleteLists(GLBuint list, int range);
void __stdcall glDeleteTextures(int count, const GLBuint* textures);
void glActiveTexture(GLBuint texture);
void glClientActiveTexture(GLBuint texture);
void glMultiTexCoord2f(GLBuint target, GLBfloat s, GLBfloat t);

// GL 1.0/1.1 texture + lighting state calls used by the render foundation
// (RenderEngine, TexturePackCustom/Default, TextureFX, RenderHelper). All
// exported by opengl32.lib like the four above.
void __stdcall glBindTexture(GLBuint target, GLBuint texture);
void __stdcall glTexParameteri(GLBuint target, int pname, int param);
void __stdcall glDisable(GLBuint cap);
void __stdcall glEnable(GLBuint cap);
void __stdcall glColorMaterial(GLBuint face, GLBuint mode);
void __stdcall glShadeModel(GLBuint mode);

// GL 1.0 immediate-mode geometry used by FontRenderer.
void __stdcall glBegin(GLBuint mode);
void __stdcall glEnd();
void __stdcall glTexCoord2f(GLBfloat s, GLBfloat t);
void __stdcall glVertex3f(GLBfloat x, GLBfloat y, GLBfloat z);
void __stdcall glVertex2f(GLBfloat x, GLBfloat y);
void __stdcall glColor3f(GLBfloat red, GLBfloat green, GLBfloat blue);
void __stdcall glColor4f(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha);

// GL 1.1 client-state / draw entry points, exported by opengl32.lib like
// the four above (harnesses link their own stub definitions).
void __stdcall glEnableClientState(GLBuint cap);
void __stdcall glDisableClientState(GLBuint cap);
void __stdcall glDrawArrays(GLBuint mode, int first, int count);

const char* __stdcall glGetString(GLBuint name);

// GL 1.0/1.1 matrix + display-list entry points used by the render model
// stack (ModelRenderer), also exported by opengl32.lib.
void __stdcall glPushMatrix();
void __stdcall glPopMatrix();
void __stdcall glTranslatef(GLBfloat x, GLBfloat y, GLBfloat z);
void __stdcall glRotatef(GLBfloat angle, GLBfloat x, GLBfloat y, GLBfloat z);
void __stdcall glMultMatrixf(const GLBfloat* m);
void __stdcall glNewList(GLBuint list, GLBuint mode);
void __stdcall glEndList();
void __stdcall glCallList(GLBuint list);

// GL 1.0/1.1 viewport / clear / matrix / transform entry points used by the
// client demo render pass (Minecraft::render). Also exported by opengl32.lib.
void __stdcall glViewport(int x, int y, int width, int height);
void __stdcall glClearColor(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha);
void __stdcall glClear(GLBuint mask);
GLBuint __stdcall glGetError();
void __stdcall glMatrixMode(GLBuint mode);
void __stdcall glLoadIdentity();
void __stdcall glOrtho(double left, double right, double bottom, double top, double zNear, double zFar);
void __stdcall glScalef(GLBfloat x, GLBfloat y, GLBfloat z);
void __stdcall glScaled(double x, double y, double z);
void __stdcall glFrustum(double left, double right, double bottom, double top, double zNear, double zFar);
void __stdcall glClearDepth(double depth);
void __stdcall glColorMask(bool red, bool green, bool blue, bool alpha);
void __stdcall glDepthMask(bool flag);
void __stdcall glBlendFunc(GLBuint sfactor, GLBuint dfactor);
void __stdcall glCullFace(GLBuint mode);
void __stdcall glAlphaFunc(GLBuint func, GLBfloat ref);
void __stdcall glDepthFunc(GLBuint func);
void __stdcall glNormal3f(GLBfloat nx, GLBfloat ny, GLBfloat nz);
void __stdcall glFogf(GLBuint pname, GLBfloat param);
void __stdcall glFogi(GLBuint pname, int param);
void __stdcall glLineWidth(GLBfloat width);
void __stdcall glPolygonOffset(GLBfloat factor, GLBfloat units);

// GL 1.0 texture-coordinate-generation calls used by RenderEndPortal,
// exported by opengl32.lib like the rest above.
void __stdcall glTexGeni(GLBuint coord, GLBuint pname, int param);

// GL 1.1 framebuffer copy call used by GuiMainMenu's panorama blur.
// Exported by opengl32.lib.
void __stdcall glCopyTexSubImage2D(GLBuint target, int level, int xoffset, int yoffset, int x, int y, int width, int height);

// GL 1.1 framebuffer copy used by GuiMainMenu's panorama blur pipeline.
// Exported by opengl32.lib.
void __stdcall glCopyTexSubImage2D(GLBuint target, int level, int xoffset, int yoffset, int x, int y, int width, int height);

#ifdef __cplusplus
}
#endif

// ------------------------------------------------------------------
// Pointer wrappers for Tessellator and the render stack, mirroring LWJGL:
// buffer forms pass the pointer at the buffer's current position, the
// (type, stride, offset) forms a raw VBO byte offset. Not extern "C"
// (java.nio-style buffer types); real vs GLEW's __glew* pointers,
// harnesses vs injectable stubs; VBO names #undef'd in GL.cpp.
// ------------------------------------------------------------------
namespace RevisionEngine::platform
{

void glVertexPointer(int size, int stride, const GLFloatBuffer& buffer);
void glVertexPointer(int size, GLBuint type, int stride, std::int64_t offset);
void glColorPointer(int size, bool unsignedByte, int stride, const GLByteBuffer& buffer);
void glColorPointer(int size, GLBuint type, int stride, std::int64_t offset);
void glTexCoordPointer(int size, int stride, const GLFloatBuffer& buffer);
void glTexCoordPointer(int size, int stride, const GLShortBuffer& buffer);
void glTexCoordPointer(int size, GLBuint type, int stride, std::int64_t offset);
void glNormalPointer(int stride, const GLByteBuffer& buffer);
void glNormalPointer(GLBuint type, int stride, std::int64_t offset);
void glGenBuffersARB(int count, GLBuint* buffers);
void glBindBufferARB(GLBuint target, GLBuint buffer);
void glBufferDataARB(GLBuint target, const GLByteBuffer& buffer, GLBuint usage);

// GL_ARB_occlusion_query entry points used by RenderGlobal's per-chunk
// visibility culling (LWJGL's org.lwjgl.opengl.ARBOcclusionQuery). The two
// buffer forms mirror LWJGL's glGenQueriesARB(IntBuffer) /
// glGetQueryObjectuARB(id, pname, IntBuffer) overloads: the buffer argument
// passes the pointer at the buffer's current position. GL.cpp defines them
// against GLEW's __glew* function pointers (the names are GLEW macros there,
// #undef'd before defining), gated at runtime by glbGetCapabilities().
void glGenQueriesARB(GLIntBuffer& buffer);
void glBeginQueryARB(GLBuint target, GLBuint id);
void glEndQueryARB(GLBuint target);
void glGetQueryObjectuARB(GLBuint id, GLBuint pname, GLIntBuffer& buffer);

// Buffer-based texture/lighting/query wrappers mirroring LWJGL: the buffer
// argument passes the pointer at its current position. glGetFloat/
// glGetInteger write into the buffer (non-const); glLight/glLightModel
// read a 4-float buffer; glTexImage2D/glTexSubImage2D upload imageData.
void glDeleteTextures(const GLIntBuffer& buffer);
void glCallLists(const GLIntBuffer& buffer);
void glFog(GLBuint pname, const GLFloatBuffer& buffer);
void glGetFloat(GLBuint pname, GLFloatBuffer& buffer);
void glGetInteger(GLBuint pname, GLIntBuffer& buffer);
void glLight(GLBuint light, GLBuint pname, const GLFloatBuffer& buffer);
void glLightModel(GLBuint pname, const GLFloatBuffer& buffer);
void glTexGen(GLBuint coord, GLBuint pname, const GLFloatBuffer& buffer);
void glTexImage2D(GLBuint target, int level, int internalFormat, int width, int height, int border, GLBuint format, GLBuint type, const GLByteBuffer& buffer);
void glTexSubImage2D(GLBuint target, int level, int xOffset, int yOffset, int width, int height, GLBuint format, GLBuint type, const GLByteBuffer& buffer);

// LWJGL org.lwjgl.util.glu.GLU.gluUnProject (Project.gluUnProject), the
// only GLU call the client makes (ActiveRenderInfo). Pure matrix math, no
// GL calls; reads the three matrices/buffers at their current position and
// writes the object coordinates into objectCoords. Returns false on a
// singular matrix, matching LWJGL's boolean result.
bool gluUnProject(GLBfloat winx, GLBfloat winy, GLBfloat winz, const GLFloatBuffer& modelview, const GLFloatBuffer& projection, const GLIntBuffer& viewport, const GLFloatBuffer& objectCoords);

// LWJGL org.lwjgl.util.glu.GLU.gluPerspective (Project.gluPerspective):
// builds the perspective projection matrix and multiplies it into the
// current matrix (EntityRenderer). Pure matrix math, no GL calls.
void gluPerspective(GLBfloat fovy, GLBfloat aspect, GLBfloat zNear, GLBfloat zFar);

} // namespace RevisionEngine::platform
