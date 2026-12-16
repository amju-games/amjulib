// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026

#ifndef SCENE_NODE_CAMERA_H
#define SCENE_NODE_CAMERA_H

#include <array>
#include <Camera.h> // in AmjuGL
#include "SceneNode.h"

namespace Amju
{
// * SceneNodeCamera *
// Look-at camera, i.e. sets modelview matrix, but not projection matrix.
// Base class for perspective and ortho cameras, which do set the 
//  projection matrix.
class SceneNodeCamera : public SceneNode
{
public:
  SceneNodeCamera();

  void SetEyePos(const Vec3f&);
  void SetLookAtPos(const Vec3f&);
  void SetUpVec(const Vec3f&);

  const Vec3f& GetEyePos() const;
  const Vec3f& GetLookAtPos() const;

  virtual bool Load(File*) override;
  virtual void Draw() override;

  // Get modelview matrix
  const Matrix& GetModelViewMatrix() const { return m_modelview; }
  // Get projection matrix
  const Matrix& GetProjectionMatrix() const { return m_projection; }

protected:
  void SetFromCamera(const Camera& c);

  // Calc view transformation matrix from view dir and up vector
  // (like in gluLookAt)
  Matrix GetMatrix() const;

  Vec3f m_eye;
  Vec3f m_lookat;
  Vec3f m_up;

  Matrix m_modelview;
  Matrix m_projection;
};

class SceneNodeCameraPersp : public SceneNodeCamera
{
public:
  static const char* NAME;

  SceneNodeCameraPersp();
  virtual void Draw() override;
  virtual bool Load(File*) override;

  void SetPerspParams(float fovy, float aspect, float nearDist, float farDist);

protected:
  // Load the fov/aspect/near/far line.
  bool LoadPerspectiveParams(File* f);

protected:
  // fovy, aspect, near, far
  std::array<float, 4> m_perspective;
};

class SceneNodeCameraOrtho : public SceneNodeCamera
{
public:
  static const char* NAME;

  virtual void Draw() override;
  virtual bool Load(File*) override;

private:
  //float m_ortho[6];
  std::array<float, 6> m_ortho;
};

typedef RCPtr<SceneNodeCamera> PSceneNodeCamera;
}

#endif
