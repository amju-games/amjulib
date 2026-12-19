// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026
#ifndef AMJU_GL_H_OPENGL_BASE_INCLUDED
#define AMJU_GL_H_OPENGL_BASE_INCLUDED

#include <string>
#include <vector>
#include "AmjuGL-Impl.h"

namespace Amju
{
// Check for wrong thread, and for openGL error code.
void CheckOpenGLError(const char* stmt, const char* fname, int line);

// If logging is enabled, log the statement/filename/line.
void LogOpenGLStatement(const char* stmt, const char* fname = nullptr, int line = 0);

#ifdef _DEBUG

#define GL_CHECK(stmt) do { \
LogOpenGLStatement(#stmt, __FILE__, __LINE__); \
stmt; \
CheckOpenGLError(#stmt, __FILE__, __LINE__); \
} while (0)

#else

// Release: don't check GL calls
#define GL_CHECK(stmt) stmt;

#endif

class AmjuGLOpenGLBase : public AmjuGLImpl
{
public:
  // Call before drawing anything
  virtual void BeginScene();

  // Call when all drawing finished: Impl must swap buffers
  virtual void EndScene();

  // Set viewport as screen coords
  virtual void Viewport(int x, int y, int w, int h);

  // Call once at app startup, once GL context created
  virtual void Init();

  // Call at start of drawing every frame.
  // Specify clear colour
  virtual void InitFrame(float clearR, float clearG, float clearB);

  virtual void PushAttrib(uint32 attrib);
  virtual void PopAttrib();

  // Call to delete Texture handle
  virtual void DestroyTextureHandle(AmjuGL::TextureHandle*);

  // Call to use a Texture once set up
  virtual void UseTexture(AmjuGL::TextureHandle, int textureUnitId);

  virtual void SetTextureMode(AmjuGL::TextureMode tm);
  virtual void SetTextureFilter(AmjuGL::TextureFilter tf);

  // TODO can do this in ES?
  virtual void UpdateTexture(const AmjuGL::TextureHandle th, int x, int y, int w, int h, const uint8* data);
 
  virtual void DestroyShader(Shader*);

protected:
  friend class GLShader;
  // True if shaders are supported on this machine
  static bool s_shaderSupport;  
}; // class
} // namespace Amju

#endif

