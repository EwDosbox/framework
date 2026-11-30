#include "PlayerCamera.hpp"

#include "structs.hpp"

#define GLFW_INCLUDE_NONE
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

using namespace std;
using namespace glm;

void PlayerCamera::SetPosition(const vec3 &pos) { position = pos; }

void PlayerCamera::MoveWorld(const vec3 &delta) { position += delta; }

void PlayerCamera::MoveForward(float amount) {
  position += GetFlatForward() * amount;
}

void PlayerCamera::MoveRight(float amount) { position += GetRight() * amount; }

void PlayerCamera::SetRotation(float yaw, float pitch) {
  yawDeg = yaw;
  pitchDeg = std::clamp(pitch, -89.0f, 89.0f);
}

void PlayerCamera::Rotate(float delta_yaw, float delta_pitch) {
  SetRotation(yawDeg + delta_yaw, pitchDeg + delta_pitch);
}

void PlayerCamera::TurnLeft(float dt) { Rotate(-turnSpeed * dt, 0.0f); }

void PlayerCamera::TurnRight(float dt) { Rotate(turnSpeed * dt, 0.0f); }

void PlayerCamera::SetSpeeds(float move, float turn) {
  moveSpeed = move;
  turnSpeed = turn;
}

void PlayerCamera::SetProjection(float fov_degrees, float aspect, float near_p,
                                 float far_p) {
  fovDeg = fov_degrees;
  aspectRatio = aspect;
  nearPlane = near_p;
  farPlane = far_p;
}

glm::vec3 PlayerCamera::GetForward() const {
  float yaw_rad = radians(yawDeg);
  float pitch_rad = radians(pitchDeg);

  vec3 dir;
  dir.x = cos(yaw_rad) * cos(pitch_rad);
  dir.y = sin(pitch_rad);
  dir.z = sin(yaw_rad) * cos(pitch_rad);
  return normalize(dir);
}

glm::vec3 PlayerCamera::GetFlatForward() const {
  float yaw_rad = radians(yawDeg);
  return normalize(vec3(cos(yaw_rad), 0.0f, sin(yaw_rad)));
}

glm::vec3 PlayerCamera::GetRight() const {
  return normalize(cross(GetFlatForward(), vec3(0.0f, 1.0f, 0.0f)));
}

glm::mat4 PlayerCamera::GetViewMatrix() const {
  return lookAt(position, position + GetForward(), vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 PlayerCamera::GetProjectionMatrix() const {
  return perspective(radians(fovDeg), aspectRatio, nearPlane, farPlane);
}

void PlayerCamera::InitializeGPU() {
  glCreateBuffers(1, &camUBO);
  glNamedBufferData(camUBO, sizeof(CameraData), nullptr, GL_DYNAMIC_DRAW);
}

void PlayerCamera::UpdateGPU() const {
  CameraData data;
  data.view = GetViewMatrix();
  data.projection = GetProjectionMatrix();
  data.position = vec4(position, 1.0f);
  glNamedBufferSubData(camUBO, 0, sizeof(CameraData), &data);
}

void PlayerCamera::BindGPU() const {
  glBindBufferBase(GL_UNIFORM_BUFFER, UBOBinding, camUBO);
}