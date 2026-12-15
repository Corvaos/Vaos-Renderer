#pragma once

// STD
#include <iostream>
#include <string>
#include <vector>

// VaosLib
#include "vaos/renderer/RenderObject.h"
#include "vaos/renderer/Camera.h"
#include "vaos/renderer/GLFWContext.h"

namespace vaos::renderer
{
  class Window
  {
  private:
    int width = 1920;
    int height = 1080;

    GLFWwindow* programWindow;

  public:
    bool active = true;

    Camera camera = {{0, 0, 0}};
    enum VIEW_TYPE viewType = PERSPECTIVE;
    float perspectiveFOV = 90.0f;

    numerics::Vector3<float> backgroundColor = numerics::Vector3(0.5, 0.5, 0.5);

    std::vector<RenderObject> objects;

    // ------------------- WINDOW INSTANTIATION -------------------
    Window(const std::string& name, int width, int height)
    {
      programWindow = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);

      if (!programWindow)
      {
        std::cerr << "Failed to create window" << std::endl;
        return;
      }

      glfwSetFramebufferSizeCallback(programWindow, framebuffer_size_callback);
      glfwSetKeyCallback(programWindow, Window::key_callback);
      // glfwSetScrollCallback(window, scroll_callback; // TODO

      glfwMakeContextCurrent(programWindow);
      glfwSwapInterval(1);


      if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
      {
        std::cerr << "Failed to init glad" << std::endl;
        return;
      }

      glfwGetFramebufferSize(programWindow, &width, &height);

      glViewport(0, 0, width, height);

      glEnable(GL_DEPTH_TEST);
    };

    // ------------------- CALLBACKS -------------------
    static void framebuffer_size_callback(GLFWwindow* window, const int width, const int height)
    {
      glViewport(0, 0, width, height);
    }

    static void key_callback(GLFWwindow* window, const int key, const int scancode,
                             const int action, const int mods)
    {
      if ((action == GLFW_PRESS || action == GLFW_REPEAT) && key == GLFW_KEY_ESCAPE)
      {
        glfwSetWindowShouldClose(window, true);
        return;
      }
    }

    // ------------------- OPERATIONS -------------------
    void render()
    {
      if (glfwWindowShouldClose(programWindow))
      {
        active = false;
        return;
      }

      glfwPollEvents();

      glfwGetFramebufferSize(programWindow, &width, &height);

      glClearColor(backgroundColor.x, backgroundColor.y, backgroundColor.z, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      camera.calcLookAtMatrix();

      for (const auto & material : Material::getAllMaterials())
      {
        material->setCameraView(camera.lookAtMatrix, width, height, viewType, perspectiveFOV);
      }

      for (vaos::renderer::RenderObject& object : objects)
      {
        object.draw();
      }

      glfwSwapBuffers(programWindow);
    }

    ~Window()
    {
      glfwTerminate();
    }
  };
} // namespace vaos::renderer
