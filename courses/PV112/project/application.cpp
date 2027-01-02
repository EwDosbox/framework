#include "application.hpp"

#include "ForestWorld.hpp"
#include "MenuWorld.hpp"
#include "SceneObject.hpp"
#include "Utility.hpp"

#include <glm/fwd.hpp>
#include <iostream>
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

  pInputHandler = make_unique<InputHandler>();
  SetWorld(make_unique<ForestWorld>(lecture_folder_path));
  pCurrentWorld->WorldLog("World Loaded");

  compile_shaders();
}

Application::~Application() {
  if (window) {
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }

  delete_shaders();
}

#pragma region Methods
void Application::delete_shaders() {
  if (!pCurrentWorld) {
    return;
  }

  for (unique_ptr<SceneObject> &object : pCurrentWorld->GetObjects()) {
    object->DeleteShaders();
  }

  for (unique_ptr<SceneObject> &object :
       pCurrentWorld->GetInstantiatedObjects()) {
    object->DeleteShaders();
  }
}

void Application::compile_shaders() {
  if (!pCurrentWorld) {
    return;
  }

  delete_shaders();
  for (unique_ptr<SceneObject> &object : pCurrentWorld->GetObjects()) {
    object->InitShaders();
  }

  for (unique_ptr<SceneObject> &object :
       pCurrentWorld->GetInstantiatedObjects()) {
    object->InitShaders();
  }
}

void Application::update(float delta) {
  if (!pCurrentWorld)
    return;

  SyncCursorMode();
  pCurrentWorld->AdvanceTime(delta);
  SyncCursorMode();

  if (pInputHandler) {
    pInputHandler->ClearFrameEdgeStates();
  }
}

void Application::render() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);

  if (!pCurrentWorld) {
    return;
  }

  vec3 light_position = pCurrentWorld->GetLightPosition();

  pCurrentWorld->UpdatePlayer();

  for (unique_ptr<SceneObject> &object : pCurrentWorld->GetObjects()) {
    object->Draw(light_position);
  }

  for (unique_ptr<SceneObject> &object :
       pCurrentWorld->GetInstantiatedObjects()) {
    object->DrawInstances(light_position);
  }
}
void Application::render_ui() { const float unit = ImGui::GetFontSize(); }

#pragma endregion
#pragma region Input Events

void Application::on_resize(int width, int height) {
  // Calls the default implementation to set the class variables.
  PV112Application::on_resize(width, height);
  if (height <= 0)
    return;

  glViewport(0, 0, width, height);
  if (pCurrentWorld) {
    pCurrentWorld->OnResize(width, height);
  }
  if (pInputHandler) {
    pInputHandler->ResetMouseTracking();
  }
}

void Application::on_mouse_move(double x, double y) {
  if (ImGui::GetIO().WantCaptureMouse || !pCurrentWorld || !pInputHandler)
    return;
  if (pCurrentWorld->GetState() == GameState::InGame) {
    pInputHandler->RegisterMouseMove(x, y);
    return;
  }
  // camera.on_mouse_move(x, y);
}
void Application::on_mouse_button(int button, int action, int mods) {
  if (ImGui::GetIO().WantCaptureMouse || !pCurrentWorld || !pInputHandler)
    return;
  if (pCurrentWorld->GetState() == GameState::InGame) {
    pInputHandler->RegisterMouseButton(button, action, mods);
    return;
  }
  // camera.on_mouse_button(button, action, mods);
}
void Application::on_key_pressed(int key, int scancode, int action, int mods) {
  // Calls default implementation that invokes compile_shaders when 'R key is
  // hit.
  (void)scancode;
  (void)mods;
  if (!ImGui::GetIO().WantCaptureKeyboard && pCurrentWorld) {
    pInputHandler->RegisterKeyStroke(key, action);
  }
  PV112Application::on_key_pressed(key, scancode, action, mods);
}
#pragma endregion
#pragma region My Own Methods

void Application::SetWorld(unique_ptr<World> nextWorld) {
  if (!nextWorld) {
    return;
  }

  pCurrentWorld = std::move(nextWorld);
  pCurrentWorld->SetInputHandler(pInputHandler.get());
  pCurrentWorld->Initialize();
}

void Application::SyncCursorMode() {
  if (!window || !pInputHandler)
    return;

  bool shouldLock = pCurrentWorld &&
                    pCurrentWorld->GetState() == GameState::InGame &&
                    !ImGui::GetIO().WantCaptureMouse;

  glfwSetInputMode(window, GLFW_CURSOR,
                   shouldLock ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
  pInputHandler->SetCursorLocked(shouldLock);
}
#pragma endregion
