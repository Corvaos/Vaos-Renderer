#pragma once

#include "Mesh.h"

#include <map>
#include <cmath> // For circle/sphere
#include <string>
#include <iostream>

namespace vaos::renderer
{
  class MeshFactory
  {
    static constexpr double SQRT2 = 1.4142135623730951;
    static constexpr double SQRT3 = 1.7320508075688772;
    static constexpr double PI = std::numbers::pi;

  public:
    // -----------------------------------------------
    // ----------------- 2D POLYGONS -----------------
    // -----------------------------------------------
    static Mesh generateSquare()
    {
      if (!meshes.contains("square"))
      {
        const std::vector<vaos::numerics::Vector3<double>> vertices = {
          vaos::numerics::Vector3(1, 1, 0), vaos::numerics::Vector3(-1, 1, 0),
          vaos::numerics::Vector3(-1, -1, 0), vaos::numerics::Vector3(1, -1, 0)
        };
        const std::vector<unsigned int> indices = {0, 1, 2, 0, 2, 3};

        meshes.emplace("square", Mesh(vertices, indices));
      }
      return meshes.at("square");
    };


    static Mesh generateTriangle()
    {
      if (!meshes.contains("triangle"))
      {
        const std::vector<vaos::numerics::Vector3<double>> vertices = {
          vaos::numerics::Vector3<double>(0, SQRT3 / 3, 0),
          vaos::numerics::Vector3<double>(-SQRT3 / 2, -SQRT3 / 6, 0),
          vaos::numerics::Vector3<double>(SQRT3 / 2, -SQRT3 / 6, 0)
        };
        const std::vector<unsigned int> indices = {0, 1, 2};

        meshes.emplace("triangle", Mesh(vertices, indices));
      }
      return meshes.at("triangle");
    }


    static Mesh generateCircle(const int resolution)
    {
      std::string reference = "circle" + std::to_string(resolution);
      if (meshes.contains(reference))
      {
        return meshes.at(reference);
      }

      std::vector<vaos::numerics::Vector3<double>> vertices = {vaos::numerics::Vector3(0, 0, 0)};

      const double step = 2 * PI / resolution;
      for (int i = 0; i < resolution; i++)
      {
        vertices.emplace_back(
          std::cos(step * i), // x
          std::sin(step * i), // y
          0);
      }

      std::vector<unsigned int> ebo;

      for (int i = 0; i < resolution - 1; i++)
      {
        ebo.push_back(0); // center
        ebo.push_back(i + 1); // current
        ebo.push_back((i + 1) % resolution + 1); // adjacent
      }

      ebo.push_back(0);
      ebo.push_back(resolution);
      ebo.push_back(1);

      const Mesh mesh = Mesh(vertices, ebo);
      meshes.emplace(reference, mesh);

      return mesh;
    }


    // ----------------------------------------------
    // ----------------- 3D OBJECTS -----------------
    // ----------------------------------------------
    static Mesh generateCube()
    {
      if (!meshes.contains("cube"))
      {
        const std::vector<vaos::numerics::Vector3<double>> vertices = {
          {0.5, 0.5, 0.5}, {0.5, -0.5, 0.5}, {0.5, 0.5, -0.5}, {0.5, -0.5, -0.5},
          {-0.5, 0.5, 0.5}, {-0.5, -0.5, 0.5}, {-0.5, 0.5, -0.5}, {-0.5, -0.5, -0.5},
        };
        const std::vector<unsigned int> indices = {
          0, 3, 1, // +x face
          0, 2, 3,
          6, 5, 7, // -x face
          6, 4, 5,
          4, 1, 5, // +z face
          4, 1, 0,
          2, 7, 3, // -z face
          2, 6, 7,
          4, 2, 0, // +y face
          4, 6, 2,
          1, 7, 5, // -y face
          1, 3, 7
        };

        meshes.emplace("cube", Mesh(vertices, indices));
      }
      return meshes.at("cube");
    }

    static Mesh generateTetrahedron()
    {
      if (!meshes.contains("tetrahedron"))
      {
        const std::vector<vaos::numerics::Vector3<double>> vertices = {
          {-0.5, 0, -SQRT3 / 6}, {0.5, 0, -SQRT3 / 6}, {0, 0, SQRT3 / 3}, {0, SQRT3 * SQRT2 / 3, 0}
        };
        const std::vector<unsigned int> indices = {
          0, 1, 2,
          0, 2, 3,
          0, 1, 3,
          1, 2, 3
        };

        meshes.emplace("tetrahedron", Mesh(vertices, indices));
      }
      return meshes.at("tetrahedron");
    }

    static Mesh generateTrianglePyramid()
    {
      return generateTetrahedron();
    }


    static Mesh generateSphere(const int resolution)
    {
      std::string reference = "sphere" + std::to_string(resolution);
      if (meshes.contains(reference))
      {
        return meshes.at(reference);
      }

      std::vector<numerics::Vector3<double>> vertices = {};
      std::vector<unsigned int> ebo = {};

      /*
       * x = cos(phi) * sin(theta)
       * y = cos(theta)
       * z = sin(phi) * sin(theta)
       */

      const double step = 2 * PI / resolution;

      const Mesh sphereMesh = Mesh(vertices, ebo);
      meshes.emplace(reference, sphereMesh);

      return sphereMesh;
    }


    static inline std::map<std::string, Mesh> meshes = {};

    // ------------------ FETCH MESH ------------------
    static Mesh& getMesh(const std::string& meshName)
    {
      try
      {
        return meshes.at(meshName);
      }
      catch (std::exception& e)
      {
        if (meshName == "square")
        {
          generateSquare();
          return meshes.at("square");
        }
        if (meshName == "triangle")
        {
          generateTriangle();
          return meshes.at("triangle");
        }
        if (meshName == "cube")
        {
          generateCube();
          return meshes.at("cube");
        }
        if (meshName.substr(0, 6) == "circle")
        {
          generateCircle(stoi(meshName.substr(6, meshName.length())));
          return meshes.at(meshName);
        }
        if (meshName.substr(0, 6) == "sphere")
        {
          generateSphere(stoi(meshName.substr(6, meshName.length())));
          return meshes.at(meshName);
        }
        if (meshName == "tetrahedron" || meshName == "trianglePyramid")
        {
          generateTetrahedron();
          return meshes.at("tetrahedron");
        }
      }
      std::cerr << "MESH NOT FOUND: " << meshName << std::endl;
    }
  };
}
