#include "PlayerCamera.hpp"
#include "World.hpp"

#include <glm/fwd.hpp>

#define GLFW_INCLUDE_NONE
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <memory>

using namespace std;
using namespace glm;

PlayerCamera::PlayerCamera(class World *world) : world(world) {}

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

void PlayerCamera::SetAspectRatio(float aspect) {
  if (aspect > 0.0f) {
    aspectRatio = aspect;
  }
}

void PlayerCamera::RotateWorld(double dx, double dy) {
  yawDeg += static_cast<float>(dx) * turnSpeed;
  pitchDeg =
      std::clamp(pitchDeg - static_cast<float>(dy) * turnSpeed, -89.0f, 89.0f);

  if (yawDeg > 180.0f)
    yawDeg -= 360.0f;
  if (yawDeg < -180.0f)
    yawDeg += 360.0f;
}

void PlayerCamera::MoveWorld(glm::vec3 wishDir, float dt) {
  if (dt <= 0.0f)
    return;

  float yaw_rad = radians(yawDeg);
  vec3 forward = normalize(vec3(cos(yaw_rad), 0.0f, sin(yaw_rad)));
  vec3 worldUp(0.0f, 1.0f, 0.0f);
  vec3 right = normalize(cross(forward, worldUp));

  vec3 desiredDir(0.0f);
  if (length(wishDir) > 0.0001f) {
    vec3 clamped = length(wishDir) > 1.0f ? normalize(wishDir) : wishDir;
    // wishDir.z < 0 is forward (W), wishDir.x > 0 is right (D)
    desiredDir = normalize(right * clamped.x + forward * (-clamped.z));
    lastMove = desiredDir;
  }

  vec3 targetVel = desiredDir * moveSpeed;
  bool reversing = length(velocity) > 0.001f && length(desiredDir) > 0.001f &&
                   dot(normalize(velocity), desiredDir) < -0.2f;

  float rate =
      (length(desiredDir) < 0.001f || reversing) ? decelRate : accelRate;
  float alpha = 1.0f - std::exp(-rate * dt);

  velocity = mix(velocity, targetVel, alpha);
  if (length(velocity) < 0.001f && length(desiredDir) < 0.001f) {
    velocity = vec3(0.0f);
  }

  position += velocity * dt;

  if (world) {
    vec3 bounds = world->GetBounds();
    position.y = eyeHeight;
    position.x = std::clamp(position.x, -bounds.x, bounds.x);
    position.z = std::clamp(position.z, -bounds.z, bounds.z);
  }
}

void PlayerCamera::Initialize() {
  data = make_unique<CameraData>();

  glCreateBuffers(1, &camUBO);
  glNamedBufferData(camUBO, sizeof(CameraData), nullptr, GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER, UBOBinding, camUBO);
  UpdateGPU();
}

void PlayerCamera::UpdateGPU() {
  if (!data)
    return;

  float yaw_rad = radians(yawDeg);
  float pitch_rad = radians(pitchDeg);

  vec3 forward;
  forward.x = cos(yaw_rad) * cos(pitch_rad);
  forward.y = sin(pitch_rad);
  forward.z = sin(yaw_rad) * cos(pitch_rad);
  forward = normalize(forward);

  data->view = lookAt(position, position + forward, vec3(0.0f, 1.0f, 0.0f));
  data->projection =
      perspective(radians(fovDeg), aspectRatio, nearPlane, farPlane);
  data->position = vec4(position, 1.0f);

  glBindBufferBase(GL_UNIFORM_BUFFER, UBOBinding, camUBO);
  glNamedBufferSubData(camUBO, 0, sizeof(CameraData), data.get());
}