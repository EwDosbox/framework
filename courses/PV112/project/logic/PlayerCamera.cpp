#include "PlayerCamera.hpp"

#define GLFW_INCLUDE_NONE
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <memory>

using namespace std;
using namespace glm;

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

void PlayerCamera::RotateWorld(float delta_yaw, float delta_pitch) {
  yawDeg = yawDeg + delta_yaw;
  pitchDeg = std::clamp(pitchDeg + delta_pitch, -89.0f, 89.0f);
}

void PlayerCamera::MoveWorld(float delta) {
  float yaw_rad = radians(yawDeg);
  vec3 flat_forward = normalize(vec3(cos(yaw_rad), 0.0f, sin(yaw_rad)));
  position += flat_forward * delta;
}

void PlayerCamera::Initialize() {
  data = make_unique<CameraData>();

  glCreateBuffers(1, &camUBO);
  glNamedBufferData(camUBO, sizeof(CameraData), &data, GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER, UBOBinding, camUBO);
  UpdateGPU();
}

void PlayerCamera::UpdateGPU() {
  float yaw_rad = radians(yawDeg);
  float pitch_rad = radians(pitchDeg);

  glm::vec3 forward;
  forward.x = cos(yaw_rad) * cos(pitch_rad);
  forward.y = sin(pitch_rad);
  forward.z = sin(yaw_rad) * cos(pitch_rad);
  forward = normalize(forward);

  data->view = lookAt(position, position + forward, vec3(0.0f, 1.0f, 0.0f));
  data->projection =
      perspective(radians(fovDeg), aspectRatio, nearPlane, farPlane);
  data->position = vec4(position, 1.0f);

  glBindBufferBase(GL_UNIFORM_BUFFER, UBOBinding, camUBO);
  glNamedBufferSubData(camUBO, 0, sizeof(CameraData), &data);
}