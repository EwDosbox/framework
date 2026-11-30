#include "application.hpp"

#include "SceneObject.hpp"

#include <glm/fwd.hpp>
#include <memory>
#include <vector>

using namespace std;
using namespace glm;

Application::Application(int initial_width, int initial_height,
                         vector<string> arguments)
    : PV112Application(initial_width, initial_height, arguments) {
  this->width = initial_width;
  this->height = initial_height;

  imagesPath = lecture_folder_path / "images";
  objectsPath = lecture_folder_path / "objects";
  shadersPath = lecture_folder_path / "shaders";

  pForest = make_unique<World>(vec3(20), lecture_folder_path);
  pForest->Initialize();

  compile_shaders();
}

Application::~Application() { delete_shaders(); }

#pragma region Methods

void Application::delete_shaders() {
  for (unique_ptr<SceneObject> &object : pForest->GetObjects()) {
    object->DeleteShaders();
  }

  for (unique_ptr<SceneObject> &object : pForest->GetInstantiatedObjects()) {
    object->DeleteShaders();
  }
}

void Application::compile_shaders() {
  delete_shaders();
  for (unique_ptr<SceneObject> &object : pForest->GetObjects()) {
    object->InitShaders();
  }

  for (unique_ptr<SceneObject> &object : pForest->GetInstantiatedObjects()) {
    object->InitShaders();
  }
}

void Application::update(float delta) { pForest->AdvanceTime(delta); }

void Application::render() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);

  vec3 light_position = pForest->GetLightPosition();

  for (unique_ptr<SceneObject> &object : pForest->GetObjects()) {
    object->Draw(light_position);
  }

  for (unique_ptr<SceneObject> &object : pForest->GetInstantiatedObjects()) {
    object->DrawInstances(light_position);
  }
}

void Application::render_ui() { const float unit = ImGui::GetFontSize(); }

#pragma endregion
#pragma region Input Events

void Application::on_resize(int width, int height) {
  // Calls the default implementation to set the class variables.
  PV112Application::on_resize(width, height);
}

void Application::on_mouse_move(double x, double y) {
  camera.on_mouse_move(x, y);
}
void Application::on_mouse_button(int button, int action, int mods) {
  camera.on_mouse_button(button, action, mods);
}
void Application::on_key_pressed(int key, int scancode, int action, int mods) {
  // Calls default implementation that invokes compile_shaders when 'R key is
  // hit.
  PV112Application::on_key_pressed(key, scancode, action, mods);
}

#pragma endregion