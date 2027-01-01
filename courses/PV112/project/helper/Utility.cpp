#include "Utility.hpp"

#include <cmath>
#include <fstream>
#include <glm/ext.hpp>
#include <iostream>
#include <ostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

using namespace glm;
using namespace std;

string Utility::LoadFile(filesystem::path path) {
  ifstream file(path);

  stringstream string_stream;
  string_stream << file.rdbuf();

  return string_stream.str();
}

GLuint Utility::CompileShader(filesystem::path path, GLenum type) {
  GLuint shader = glCreateShader(type);
  string source = LoadFile(path);
  // cout << source << endl;
  const char *source_char = source.data();
  glShaderSource(shader, 1, &source_char, nullptr);
  glCompileShader(shader);

  return shader;
}

void Utility::DeleteShader(GLuint shader, GLuint program) {
  glDetachShader(program, shader);
  glDeleteShader(shader);
}

GLuint Utility::LoadTexture(filesystem::path file) {
  int width = -1, height = -1, components = -1;
  unsigned char *data = stbi_load(file.string().c_str(), &width, &height,
                                  &components, 4 /*RGBA*/);
  GLuint texture_id = -1;

  if (width > 0) {
    glCreateTextures(GL_TEXTURE_2D, 1, &texture_id);

    glTextureStorage2D(texture_id, std::log2(width) + 1, GL_RGBA8, width,
                       height);
    glTextureSubImage2D(texture_id, 0, 0, 0, width, height, GL_RGBA,
                        GL_UNSIGNED_BYTE, data);

    glGenerateTextureMipmap(texture_id);
  }

  glTextureParameteri(texture_id, GL_TEXTURE_MIN_FILTER,
                      GL_LINEAR_MIPMAP_LINEAR);
  glTextureParameteri(texture_id, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTextureParameteri(texture_id, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTextureParameteri(texture_id, GL_TEXTURE_WRAP_T, GL_REPEAT);

  stbi_image_free(data);
  return texture_id;
}

bool Utility::IsContained(vec3 actual, vec3 min, vec3 max) {
  if (IsContained(actual.x, min.x, max.x) &&
      IsContained(actual.y, min.y, max.y) &&
      IsContained(actual.z, min.z, max.z)) {
    return true;
  } else {
    return false;
  }
}

bool Utility::IsContained(int actual, int min, int max) {
  if (min < actual && max > actual) {
    return true;
  } else {
    return false;
  }
}

std::string Utility::ToString(glm::vec3 v) {
  return "x: " + to_string(v.x) + " y: " + to_string(v.y) +
         " z: " + to_string(v.z);
}

void Utility::Log(const std::string &message) { cout << message << endl; }