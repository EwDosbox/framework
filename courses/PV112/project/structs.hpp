#pragma once

#include <glm/glm.hpp>

struct CameraData {
  glm::mat4 view;
  glm::mat4 projection;
  glm::vec4 position;
};

struct Material {
  glm::vec3 ambient_color = glm::vec3(0.1f);
  glm::vec3 diffuse_color = glm::vec3(0.8f);
  glm::vec3 specular_color = glm::vec3(1.0f);
  float shininess = 32.0f;
};
