#pragma once

#include "vaos/renderer/GLFWContext.h"
#include "vaos/renderer/Material.h"
#include "vaos/renderer/Mesh/Mesh.h"
#include "vaos/numerics/Transform.h"

namespace vaos::renderer
{
  class RenderObject
  {
    const Mesh& mesh;
    const Material& shader;

  public:
    vaos::numerics::Transform transform;

    RenderObject(Mesh& mesh, Material& shader)
      : mesh(mesh), shader(shader), transform(vaos::numerics::Transform())
    {
    }

    RenderObject(Mesh& mesh, Material& shader, const numerics::Transform& transform)
      : mesh(mesh), shader(shader), transform(transform)
    {
    }

    void draw() const
    {
      glBindVertexArray(mesh.vao);
      // glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
      shader.drawShader(transform);
      glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
    }
  };
} // namespace vaos::renderer
