#pragma once

#include "geometry.hpp"

#include <glm/glm.hpp>

#include <memory>
#include <string>
#include <vector>

class World;

struct Material {
  glm::vec3 ambient_color = glm::vec3(0.1f);
  glm::vec3 diffuse_color = glm::vec3(0.8f);
  glm::vec3 specular_color = glm::vec3(1.0f);
  float shininess = 32.0f;
};

class SceneObject {
#pragma region Private
private:
  World *pWorld;
  std::unique_ptr<Geometry> pMeshData;
  std::string name;

  glm::vec3 position = glm::vec3();
  glm::vec3 rotation = glm::vec3();
  glm::vec3 scale = glm::vec3(1);

  Material material;
  GLuint texture = 0;

  bool isInstanced = false;

  std::vector<glm::mat4> pInstanceModels;
  GLuint SSBO = 0;
  static constexpr GLuint instanceBinding = 1;

  static GLuint shaderProgram;

  glm::mat4 ComputeModelMatrix() const;
  void UploadInstanceData();
#pragma endregion
#pragma region Public
public:
  glm::vec3 GetPosition();
  glm::vec3 GetRotation();
  glm::vec3 GetScale();

  bool SetPosition(glm::vec3 newPosition);
  bool SetPosition(float x, float y, float z);

  bool SetRotation(glm::vec3 newRotation);
  bool SetRotation(float x, float y, float z);

  bool SetScale(glm::vec3 newScale);
  bool SetScale(float x, float y, float z);

  void SetMaterial(const Material &new_material);
  void SetTexture(GLuint texture_id);

  SceneObject(World *world, std::string name,
              glm::vec3 position = glm::vec3{0.0f},
              glm::vec3 rotation = glm::vec3{0.0f},
              glm::vec3 scale = glm::vec3{1.0f}, Material mat = Material());
  SceneObject(World *world, std::string name, std::vector<glm::mat4> instances);

  void InitShaders();
  void DeleteShaders();

  void Draw(const glm::vec3 &light_position);
  void DrawInstances(const glm::vec3 &light_position);

  void AddInstance(const glm::mat4 &model);
  int GetInstanceCount() const;
};
#pragma endregion
