#pragma once

#include "glad/glad.h"
#include <GL/gl.h>
#include <glm/fwd.hpp>
#include <glm/glm.hpp>

#include <filesystem>
#include <string>

class Utility {
public:
  static std::string LoadFile(std::filesystem::path path);
  static GLuint CompileShader(std::filesystem::path path, GLenum type);
  static void DeleteShader(GLuint shader, GLuint program);
  static GLuint LoadTexture(std::filesystem::path file);
  static bool IsContained(glm::vec3 actual, glm::vec3 min, glm::vec3 max);
  static bool IsContained(int actual, int min, int max);

  static std::string ToString(glm::vec3 v);

  static void Log(const std::string &message);
};
