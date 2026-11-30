#pragma once

#include <iostream>
#include <map>
#include <vector>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/gl.h>

class Game;

class Mesh {
  friend Game;

private:
  class Core {
  public:
    Core(float *vertices, unsigned int num_vertices, unsigned int *indices,
         unsigned int num_indices);

    inline void set_vertices(float *data) { this->vertices = data; }

    inline float *get_data() { return vertices; };

    void bind();

  private:
    float *vertices;
    unsigned int *indices;
    unsigned int vertex_buffer;
    unsigned int vertex_array;
    unsigned int element_buffer;
  };

public:
  typedef unsigned int IDType;
  typedef std::map<IDType, Core *> GlobalContainer;

private:
  static GlobalContainer global_container;

  static IDType add_mesh(Core *);

  inline static Core *get_core(IDType id) {
    auto it = global_container.find(id);
    if (it == global_container.end()) {
      std::cout << "ERROR::MESH::GET_CORE\n"
                << "Core with id " << id << " not found\n"
                << std::endl;
      return nullptr;
    }
    return it->second;
  };

  IDType id;

public:
  Mesh();

  float *get_data() { return Mesh::get_core(id)->get_data(); };

  static Mesh load_mesh(float *vertices, unsigned int num_vertices,
                        unsigned int *indices, unsigned int num_indices);
  static Mesh load_mesh(std::vector<float> vertices, std::vector<unsigned int> indices);

  void bind();
};
