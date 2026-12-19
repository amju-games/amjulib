// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026
#ifndef AMJU_GL_H_INCLUDED
#define AMJU_GL_H_INCLUDED

#include <ostream>
#include <string>
#include <vector>
#include <AmjuTypes.h>
#include "Drawable.h"
#include "Colour.h"

#ifdef CreateWindow
#undef CreateWindow
#endif

namespace Amju
{
class AmjuGLImpl;
class AmjuGLWindowInfo;
class Shader;
class ShadowMap;

// ** AmjuGL **
// Wrapper around a graphics API implementation. 
// This wrapper is intended to provide a simple, portable, 
//  OpenGL - like interface to the underlying API.
struct AmjuGL
{
public:
  // Set implementation: OpenGL, DX, etc.
  // OWNERSHIP: passes to AmjuGL.
  // We delete the impl in Destroy(); impl should be allocated with new.
  static void SetImpl(AmjuGLImpl* impl);

  // Tell impl to destroy resources then deletes the impl.
  static void Destroy();

  static std::ostream& ReportState(std::ostream&);

  // Stats for which we can get a report result
  enum ReportStat
  {
    AMJU_NUM_DRAW_CALLS,
    AMJU_NUM_TRIS,
  };

  static int GetReportStat(ReportStat rs);

  // Flags for enable/disable
  enum Flags
  {
    AMJU_DEPTH_READ  = 0x0001,
    AMJU_LIGHTING    = 0x0002,
    AMJU_BLEND       = 0x0004,
    AMJU_TEXTURE_2D  = 0x0008,
    AMJU_DEPTH_WRITE = 0x0010,
    AMJU_CULLING     = 0x0020,
  };

  // Vertex: (x, y, z) abs coord, (u, v) texture coord and normal.
  // Now with added tangents and vertex colours!
  struct Vert
  {
    Vert() {}
    Vert(float x, float y, float z, float u, float v, float nx, float ny, float nz, float tanx = 1.0f, float tany = 0.0f, float tanz = 0.0f) :
      m_x(x), m_y(y), m_z(z), m_nx(nx), m_ny(ny), m_nz(nz), m_u(u), m_v(v), m_tanx(tanx), m_tany(tany), m_tanz(tanz) {}

    void SetColour(float r, float g, float b, float a = 1.0f)
    {
      m_r = r;
      m_g = g;
      m_b = b;
      m_a = a;
    }
    
    float m_x, m_y, m_z, m_nx, m_ny, m_nz, m_u, m_v, m_tanx, m_tany, m_tanz;
    float m_r = 1.0f, m_g = 1.0f, m_b = 1.0f, m_a = 1.0f;
  };
  typedef std::vector<Vert> Verts;


  struct Vec3
  {
    Vec3() {}
    Vec3(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    float m_x, m_y, m_z;
  };

  // For non-indexed triangle list, this is simply the 3 verts of a triangle.
  struct Tri
  {
    Tri() {}
    Tri(const Vert& v0, const Vert& v1, const Vert& v2) 
    { 
      Set(v0, v1, v2);
    }

    void Set(const Vert& v0, const Vert& v1, const Vert& v2)
    {
      m_verts[0] = v0;
      m_verts[1] = v1;
      m_verts[2] = v2;
    }
 
    // Convenience function to set the colour of all 3 vertices
    void SetColour(float r, float g, float b, float a = 1.0f)
    {
      m_verts[0].SetColour(r, g, b, a);
      m_verts[1].SetColour(r, g, b, a);
      m_verts[2].SetColour(r, g, b, a);
    }

    void SetColour(const Colour& c)
    {
      m_verts[0].SetColour(c.m_r, c.m_g, c.m_b, c.m_a);
      m_verts[1].SetColour(c.m_r, c.m_g, c.m_b, c.m_a);
      m_verts[2].SetColour(c.m_r, c.m_g, c.m_b, c.m_a);
    }

    Vert m_verts[3];
  };

  typedef std::vector<Tri> Tris;

  struct IndexedTriList
  { 
    // List of tris. Each tri has 3 verts, 3 UVs and 3 normals (x, y, z)
    struct Tri
    {
      int m_index[3]; // Each element is an index into an array of Verts
      int m_uvIndex[3]; // Each element is an index into an array of UVs
      Vec3 m_normals[3];
    };
    std::vector<Tri> m_indexes;
  };

  struct UV
  {
    UV() {}
    UV(float u, float v) : m_u(u), m_v(v) {}
    float m_u, m_v;
  };
  typedef std::vector<UV> UVs;

  // Call once at app startup
  static void Init();

  // Call to create window
  static bool CreateWindow(AmjuGLWindowInfo*);

  // Call before drawing anything
  static void BeginScene();

  // Call when all drawing finished
  static void EndScene();

  // Call to flip back/front buffers
  static void Flip();

  // Set viewport as screen coords
  static void Viewport(int x, int y, int w, int h);

  // Get last viewport settings
  static void GetViewport(int* x, int* y, int* w, int* h);

  // Set rotation, e.g. when rotating iPhone from landscape to portrait.
  // You will also need to adjust aspect ratio and probably the controls!!
  static void SetScreenRotation(float degs);
  static float GetScreenRotation();

  // Call at start of drawing every frame.
  // Specify clear colour
  static void SetClearColour(const Colour& col);

  static const Colour& GetClearColour();

  static void InitFrame();

  // Set up perspective projection matrix, by specifying field-of-view 
  //  and aspect ratio, and distances to the near and far planes (> 0).
  static void SetPerspectiveProjection(
    float fovDegrees, float aspectRatio, float near, float far);

  static void SetOrthoProjection(
    float left, float right, float top, float bottom, float near, float far);

  // Set 'camera': give position of eye, target position and Up vector
  static void LookAt(float eyeX, float eyeY, float eyeZ, float x, float y, float z, float upX, float upY, float upZ);

  // Set the current colour
  static void SetColour(float r, float g, float b, float a = 1.0f);
  static void SetColour(const Colour& colour);
  static const Colour& GetColour();

  static void Draw(Drawable* drawable);

  // Draw line in current colour between 2 absolute coords
  static void DrawLine(const Vec3& v1, const Vec3& v2);

  // Draw list of triangles
  static void DrawTriList(const Tris& tris);

  // Draw list of triangles using vertex indices - more efficient as data is
  //  more compact
  static void DrawIndexedTriList(
    const Verts& verts,
    const IndexedTriList& indexes);

#ifdef _DEBUG
  static bool IsWireFrameMode();
  static void SetIsWireFrameMode(bool);
#endif

  // Set current matrix stack
  enum MatrixMode 
  { 
    AMJU_MATRIX_NOTSETYET  = -1, 
    AMJU_MODELVIEW_MATRIX  =  0, 
    AMJU_PROJECTION_MATRIX =  1, 
    AMJU_TEXTURE_MATRIX    =  2
  };

  static void SetMatrixMode(MatrixMode);
  static MatrixMode GetMatrixMode();

  // Set the current Matrix to the identity
  static void SetIdentity();

  // Push/pop current matrix stack
  static void PushMatrix();
  static void PopMatrix();

  // Translate/Scale/Rotate top of current matrix stack
  static void Translate(float x, float y, float z);

  static void Scale(float x, float y, float z);

  static void RotateX(float degs);
  static void RotateY(float degs);
  static void RotateZ(float degs);

  // Get the current value of the given matrix
  static void GetMatrix(MatrixMode, float result[16]);

  // Multiply the currently selected matrix by the given matrix
  static void MultMatrix(const float matrix[16]);

  static void PushAttrib(uint32 attrib);
  static void PopAttrib();

  static void Enable(uint32 flags);
  static void Disable(uint32 flags);

  // Textures

  // Used to refer to texture 
  typedef unsigned int TextureHandle;

  // Call to delete Texture handle
  static void DestroyTextureHandle(TextureHandle*);

  enum TextureType { AMJU_TEXTURE_REGULAR, AMJU_TEXTURE_SPHERE_MAP };

  enum TextureDepth { AMJU_RGB, AMJU_RGBA };

  enum TextureMode { AMJU_TEXTURE_WRAP, AMJU_TEXTURE_CLAMP };

  enum TextureFilter { AMJU_TEXTURE_NICE, AMJU_TEXTURE_NEAREST };

  // Set up a texture: specify type, depth, width and height, and give data.
  // TextureHandle is set on return.
  static void SetTexture(
    TextureHandle*, 
    TextureType, 
    TextureDepth, 
    int width, 
    int height, 
    uint8* data);

  // Update rectangular region of an existing texture, e.g. glTexSubImage2D in OpenGL.
  static void UpdateTexture(const TextureHandle th, int x, int y, int w, int h, const uint8* data);

  // Call to use a Texture once set up
  static void UseTexture(TextureHandle th, int textureUnitId = 0);

  static void SetTextureType(TextureType tt);
  static void SetTextureMode(TextureMode tm);
  static void SetTextureFilter(TextureFilter tf);

  // Copy screen into buffer  - which should be allocated by caller.
  // Format of data is RGB888
  static void GetScreenshot(unsigned char* buffer, int x, int y, int w, int h);

  // Lighting

  struct LightColour  
  {
    LightColour() {}
    LightColour(float r, float g, float b) : m_r(r), m_g(g), m_b(b) {}

    float m_r, m_g, m_b;
  };

  static void DrawLighting(
    const LightColour& globalAmbient, 
    const LightColour& lightAmbient,
    const LightColour& lightDiffuse,
    const LightColour& lightSpecular,
    const Vec3& lightPos);

  static Shader* LoadShader(const std::string& shaderFileName);

  // Pass in nullptr to reset to default shader or use no shader 
  // (for OpenGL, ES1, DX9)
  static void UseShader(Shader*);

  static Shader* GetCurrentShader();

  // We prefix the given string if required to locate the dir
  //  for all shaders for a game.
  // NB No trailing slash.
  static void SetShaderPrefixDir(const std::string prefixDir);

  // Destroy the resources for the given Shader.
  static void DestroyShader(Shader*);

  // Get subdirectory for shader files for the current impl.
  static std::string GetShaderDir();

  // Abstract Factory: impl creates appropriate Drawable, 
  //  probably either TriangleListStatic or TriangleListDynamic.
  // But can also create special drawables,
  //  e.g. ShadowMap, Outliner, CelShader, etc.
  static Drawable* Create(int drawableTypeId);

}; // struct AmjuGL

} // namespace Amju

#endif

