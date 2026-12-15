#include "vaos/renderer/Mesh/MeshFactory.h"
#include "vaos/renderer/RenderObject.h"
#include "vaos/renderer/Window.h"

// Ease of access
using namespace vaos::renderer;

static void runApplication()
{
  // Prepare OpenGL
  GLFWContext::init();

  // Create User Window
  Window window = Window("Vaos Renderer", 3840, 2560);

  // Create asset location
  Shader::setAssetLocationPrefix("../assets/");
  Shader::compileShader("vertex.glsl", "fragment.glsl");

  Material::genMaterial(Shader::shaderPrograms[0]);

  // Create mesh
  window.objects.emplace_back(MeshFactory::getMesh("cube"), Material::getMaterial(0));

  window.camera.cameraPos = {0, 0, 0};

  double time = 0;
  // Rendering loop
  while (window.active)
  {
    time = glfwGetTime();
    window.camera.cameraPos = {cosf(time), 1+cosf(time), sinf(time)};
    window.camera.lookAt({0, 0, 0});

    window.render();
  }

  // Clean up
  GLFWContext::terminate();
}

// Run
int main()
{
  runApplication();

  return 0;
}
