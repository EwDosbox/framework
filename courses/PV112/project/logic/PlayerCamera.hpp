#pragma once

#include "glad/glad.h"
#include <GL/gl.h>
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <memory>

class World;

struct CameraData {
  glm::mat4 view;
  glm::mat4 projection;
  glm::vec4 position;
};

class PlayerCamera {
private:
  World *world = nullptr;

  static inline float eyeHeight = 0.5f;
  glm::vec3 position{0.0f, eyeHeight, 0.0f};
  glm::vec3 velocity{0.0f};
  glm::vec3 lastMove{0.0f};

  std::unique_ptr<CameraData> data;

  float yawDeg = -90.0f;
  float pitchDeg = 0.0f;
  float fovDeg = 60.0f;

  float moveSpeed = 0.15f;
  float turnSpeed = 0.12f;

  float accelRate = 18.0f;
  float decelRate = 24.0f;

  float aspectRatio = 16.0f / 9.0f;

  float nearPlane = 0.1f;
  float farPlane = 200.0f;

  GLuint camUBO = 0;
  static const GLuint UBOBinding = 0;

public:
  PlayerCamera(class World *world);

  void SetSpeeds(float move, float turn);
  void SetProjection(float fov_degrees, float aspect, float near_p,
                     float far_p);
  void SetAspectRatio(float aspect);

  void RotateWorld(double dx, double dy);
  void MoveWorld(glm::vec3 wishDir, float dt);

  glm::vec3 GetPosition() const { return position; }
  float GetYaw() const { return yawDeg; }
  float GetPitch() const { return pitchDeg; }
  float GetNearPlane() const { return nearPlane; }
  float GetFarPlane() const { return farPlane; }

  void Initialize();
  void UpdateGPU();
};