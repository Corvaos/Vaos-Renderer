#pragma once

#include "vaos/renderer/GLFWContext.h"

#include "vaos/renderer/Shader.h"
#include "vaos/numerics/Transform.h"

#include <memory>

namespace vaos::renderer
{
  class Material
  {
    unsigned int shader;
    GLint transformLocation;
    GLint viewLocation;
    GLint projectionLocation;

    // UNIMPLEMENTED
    float roughness{-1};

    inline static std::vector<std::unique_ptr<Material>> materials = {};

  public:
    // This has to be public (for some reason) for genMaterial() to access it.
    /// @author Corvaos
    /// @param shader the shader to be compiled into this material
    /// @param disableWarning disables warning message
    /// @warning You probably shouldn't be running this manually. Use genMaterial() instead.
    explicit Material(const unsigned int shader, const bool disableWarning = false)
    {
      this->shader = shader;
      if (!disableWarning)
      {
        std::cout << "!!! WARNING !!!" << std::endl <<
          "I recommend not building materials directly unless you know what you're doing. "
          "Use the genMaterial() method which automatically handles camera view shaders automatically."
          "If you know what you're doing, this warning can be disabled by passing true as a 2nd parameter." <<
          std::endl;
      }

      transformLocation = glGetUniformLocation(shader, "model");
      if (transformLocation == -1)
      {
        std::cerr << "Model uniform not found\n";
      }

      viewLocation = glGetUniformLocation(shader, "view");
      if (viewLocation == -1)
      {
        std::cerr << "View uniform not found\n";
        std::cerr << glGetUniformLocation(shader, "view") << std::endl;
      }

      projectionLocation = glGetUniformLocation(shader, "projection");
      if (projectionLocation == -1)
      {
        std::cerr << "Projection uniform not found\n";
      }
    }

    static void genMaterial(const unsigned int inputShader)
    {
      materials.emplace_back(std::make_unique<Material>(inputShader, true));
    }

    static Material& getMaterial(const int index)
    {
      return *materials[index];
    }

    static std::vector<std::unique_ptr<Material>>& getAllMaterials()
    {
      return materials;
    }


    void setCameraView(const numerics::Matrix4f& cameraView, const int width, const int height,
                       const VIEW_TYPE view = PERSPECTIVE, const float FOV = 45.0f) const
    {
      const float aspectRatio = static_cast<float>(width) / height;
      glUseProgram(shader);
      glUniformMatrix4fv(viewLocation, 1, GL_FALSE, cameraView.getData().data());
      if (view == PERSPECTIVE)
      {
        glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                           numerics::Matrix<float, 4, 4>::perspective(FOV, 0.1f, 100.0f,
                                                                      aspectRatio).getData().data());
      }
      else if (view == ORTHOGRAPHIC)
      {
        glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                           numerics::Matrix<float, 4, 4>::orthographic(-aspectRatio, aspectRatio, -1, 1, 0.1f, 100.0f).
                           getData().data());
      }
      else
      {
        std::cerr <<
          "!!! WARNING !!! \nYour view setting isn't a valid choice! Please use 'ORTHOGRAPHIC' or 'PERSPECTIVE'.\n";
      }
    }

    void drawShader(const vaos::numerics::Transform& transform) const
    {
      glUseProgram(shader);
      glUniformMatrix4fv(transformLocation, 1, GL_FALSE, transform.matrixFloat().getData().data());
    }

    ~Material() = default;
  };
} // namespace vaos::renderer
