#pragma once

#include "glad/glad.h"
#include <GL/gl.h>
#include <glm/glm.hpp>

class PlayerCamera {
private:
  glm::vec3 position{0.0f, 1.5f, 8.0f};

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
  void SetPosition(const glm::vec3 &pos);
  void MoveWorld(const glm::vec3 &delta);
  void MoveForward(float amount);
  void MoveRight(float amount);

  void SetRotation(float yaw, float pitch = 0.0f);
  void SetSpeeds(float move, float turn);
  void SetProjection(float fov_degrees, float aspect, float near_p,
                     float far_p);

  void Rotate(float delta_yaw, float delta_pitch = 0.0f);
  void TurnLeft(float dt);
  void TurnRight(float dt);

  glm::vec3 GetPosition() const { return position; }
  float GetYaw() const { return yawDeg; }
  float GetPitch() const { return pitchDeg; }

  glm::vec3 GetForward() const;
  glm::vec3 GetFlatForward() const;
  glm::vec3 GetRight() const;
  glm::mat4 GetViewMatrix() const;
  glm::mat4 GetProjectionMatrix() const;

  void InitializeGPU();
  void UpdateGPU() const;
  void BindGPU() const;
  GLuint getUBOBinding() const { return UBOBinding; }
};