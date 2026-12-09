#pragma once

#include "platform/GLTypes.h"

// Minimal GL bridge for GLAllocation, OpenGlCapsChecker and OpenGlHelper.
// Real builds link opengl32.lib; GL.cpp defines the three GL 1.3 multitexture calls.

#ifdef __cplusplus
extern "C" {
#endif

GLBuint GLBCALL glGenLists(int range);
void GLBCALL glGenTextures(int count, GLBuint* textures);
void GLBCALL glDeleteLists(GLBuint list, int range);
void GLBCALL glDeleteTextures(int count, const GLBuint* textures);
void glActiveTexture(GLBuint texture);
void glClientActiveTexture(GLBuint texture);
void glMultiTexCoord2f(GLBuint target, GLBfloat s, GLBfloat t);
// GL 1.4 glBlendColor (not exported by opengl32.lib); forwarded to GLEW in
// GL.cpp. Used for constant-alpha blending (GL_CONSTANT_ALPHA).
void glBlendColor(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha);
// GLSL entry points (GL 2.0), forwarded to GLEW in GL.cpp.
GLBuint glCreateShader(GLBuint type);
void glShaderSource(GLBuint shader, int count, const char* const* string, const int* length);
void glCompileShader(GLBuint shader);
void glGetShaderiv(GLBuint shader, GLBuint pname, int* params);
void glGetShaderInfoLog(GLBuint shader, int bufSize, int* length, char* infoLog);
GLBuint glCreateProgram();
void glAttachShader(GLBuint program, GLBuint shader);
void glLinkProgram(GLBuint program);
void glGetProgramiv(GLBuint program, GLBuint pname, int* params);
void glGetProgramInfoLog(GLBuint program, int bufSize, int* length, char* infoLog);
void glUseProgram(GLBuint program);
int glGetUniformLocation(GLBuint program, const char* name);
void glUniform1f(int location, GLBfloat value);

// GL 1.0/1.1 texture and lighting state calls used by the render foundation.
void GLBCALL glBindTexture(GLBuint target, GLBuint texture);
void GLBCALL glTexParameteri(GLBuint target, int pname, int param);
void GLBCALL glDisable(GLBuint cap);
void GLBCALL glEnable(GLBuint cap);
unsigned char GLBCALL glIsEnabled(GLBuint cap);
void GLBCALL glColorMaterial(GLBuint face, GLBuint mode);
void GLBCALL glShadeModel(GLBuint mode);

// GL 1.0 immediate-mode geometry used by FontRenderer.
void GLBCALL glBegin(GLBuint mode);
void GLBCALL glEnd();
void GLBCALL glTexCoord2f(GLBfloat s, GLBfloat t);
void GLBCALL glVertex3f(GLBfloat x, GLBfloat y, GLBfloat z);
void GLBCALL glVertex2f(GLBfloat x, GLBfloat y);
void GLBCALL glColor3f(GLBfloat red, GLBfloat green, GLBfloat blue);
void GLBCALL glColor4f(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha);

// GL 1.1 client-state / draw entry points, exported by opengl32.lib like
// the four above (harnesses link their own stub definitions).
void GLBCALL glEnableClientState(GLBuint cap);
void GLBCALL glDisableClientState(GLBuint cap);
void GLBCALL glDrawArrays(GLBuint mode, int first, int count);

const char* GLBCALL glGetString(GLBuint name);

// GL 1.0/1.1 matrix + display-list entry points used by the render model
// stack (ModelRenderer), also exported by opengl32.lib.
void GLBCALL glPushMatrix();
void GLBCALL glPopMatrix();
void GLBCALL glTranslatef(GLBfloat x, GLBfloat y, GLBfloat z);
void GLBCALL glRotatef(GLBfloat angle, GLBfloat x, GLBfloat y, GLBfloat z);
void GLBCALL glMultMatrixf(const GLBfloat* m);
void GLBCALL glNewList(GLBuint list, GLBuint mode);
void GLBCALL glEndList();
void GLBCALL glCallList(GLBuint list);

// GL 1.0/1.1 viewport / clear / matrix / transform entry points used by the
// client demo render pass (Minecraft::render). Also exported by opengl32.lib.
void GLBCALL glViewport(int x, int y, int width, int height);
void GLBCALL glClearColor(GLBfloat red, GLBfloat green, GLBfloat blue, GLBfloat alpha);
void GLBCALL glClear(GLBuint mask);
GLBuint GLBCALL glGetError();
void GLBCALL glMatrixMode(GLBuint mode);
void GLBCALL glLoadIdentity();
void GLBCALL glOrtho(double left, double right, double bottom, double top, double zNear, double zFar);
void GLBCALL glScalef(GLBfloat x, GLBfloat y, GLBfloat z);
void GLBCALL glScaled(double x, double y, double z);
void GLBCALL glFrustum(double left, double right, double bottom, double top, double zNear, double zFar);
void GLBCALL glClearDepth(double depth);
void GLBCALL glColorMask(bool red, bool green, bool blue, bool alpha);
void GLBCALL glDepthMask(bool flag);
void GLBCALL glBlendFunc(GLBuint sfactor, GLBuint dfactor);
void GLBCALL glCullFace(GLBuint mode);
void GLBCALL glAlphaFunc(GLBuint func, GLBfloat ref);
void GLBCALL glDepthFunc(GLBuint func);
void GLBCALL glNormal3f(GLBfloat nx, GLBfloat ny, GLBfloat nz);
void GLBCALL glFogf(GLBuint pname, GLBfloat param);
void GLBCALL glFogi(GLBuint pname, int param);
void GLBCALL glLineWidth(GLBfloat width);
void GLBCALL glPolygonOffset(GLBfloat factor, GLBfloat units);

// GL 1.0 scissor test, used to clip the Advanced Options list between its separators.
void GLBCALL glScissor(int x, int y, int width, int height);

// GL 1.0 texture-coordinate-generation calls used by RenderEndPortal,
// exported by opengl32.lib like the rest above.
void GLBCALL glTexGeni(GLBuint coord, GLBuint pname, int param);

// GL 1.1 framebuffer copy call used by GuiMainMenu's panorama blur.
// Exported by opengl32.lib.
void GLBCALL glCopyTexSubImage2D(GLBuint target, int level, int xoffset, int yoffset, int x, int y, int width, int height);

// GL 1.1 framebuffer copy used by GuiMainMenu's panorama blur pipeline.
// Exported by opengl32.lib.
void GLBCALL glCopyTexSubImage2D(GLBuint target, int level, int xoffset, int yoffset, int x, int y, int width, int height);

// GL 1.0 pixel transfers used by the debug-camera panorama capture: read one
// cube face back from the back buffer and force tightly packed RGB rows.
void glPixelStorei(GLBuint pname, int param);
void GLBCALL glReadPixels(int x, int y, int width, int height, GLBuint format, GLBuint type, void* pixels);

#ifdef __cplusplus
}
#endif

// LWJGL-style pointer wrappers for Tessellator and the render stack: buffer forms
// pass the current position, the (type, stride, offset) forms a raw VBO byte offset.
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

// ARB occlusion query entry points used by RenderGlobal's per-chunk visibility culling.
// Buffer forms pass the pointer at the buffer's current position.
void glGenQueriesARB(GLIntBuffer& buffer);
void glBeginQueryARB(GLBuint target, GLBuint id);
void glEndQueryARB(GLBuint target);
void glGetQueryObjectuARB(GLBuint id, GLBuint pname, GLIntBuffer& buffer);

// LWJGL-style buffer wrappers: the buffer argument passes its current position;
// glGet* write into it, glLight* read it, and glTexImage2D uploads imageData.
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

// LWJGL gluUnProject for ActiveRenderInfo. Pure matrix math; reads the matrices at
// their current position and returns false on a singular matrix.
bool gluUnProject(GLBfloat winx, GLBfloat winy, GLBfloat winz, const GLFloatBuffer& modelview, const GLFloatBuffer& projection, const GLIntBuffer& viewport, const GLFloatBuffer& objectCoords);

// LWJGL gluPerspective for EntityRenderer: builds the projection matrix and
// multiplies it into the current matrix. Pure matrix math.
void gluPerspective(GLBfloat fovy, GLBfloat aspect, GLBfloat zNear, GLBfloat zFar);

} // namespace RevisionEngine::platform
