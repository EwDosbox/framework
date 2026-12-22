#pragma once

#include "glad/glad.h"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <memory>

struct CameraData {
  glm::mat4 view;
  glm::mat4 projection;
  glm::vec4 position;
};

class PlayerCamera {
private:
  glm::vec3 position{0.0f, 1.5f, 8.0f};
  std::unique_ptr<CameraData> data;

  float yawDeg = -90.0f;
  float pitchDeg = 0.0f;
  float fovDeg = 60.0f;

  float moveSpeed = 6.0f;
  float turnSpeed = 90.0f;

  float aspectRatio = 16.0f / 9.0f;

  float nearPlane = 0.1f;
  float farPlane = 100.0f;

  GLuint camUBO = 0;
  static const GLuint UBOBinding = 0;

public:
  void SetSpeeds(float move, float turn);
  void SetProjection(float fov_degrees, float aspect, float near_p,
                     float far_p);

  void RotateWorld(float delta_yaw, float delta_pitch = 0.0f);
  void MoveWorld(float delta);

  glm::vec3 GetPosition() const { return position; }
  float GetYaw() const { return yawDeg; }
  float GetPitch() const { return pitchDeg; }

  void Initialize();
  void UpdateGPU();
};