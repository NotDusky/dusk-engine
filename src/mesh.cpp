#include "mesh.h"

Mesh::GlobalContainer Mesh::global_container;

Mesh::Core::Core(float *vertices, unsigned int num_vertices,
                 unsigned int *indices, unsigned int num_indices) {
  glGenVertexArrays(1, &vertex_array);
  glGenBuffers(1, &vertex_buffer);
  glGenBuffers(1, &element_buffer);

  glBindVertexArray(vertex_array);

  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
  glBufferData(GL_ARRAY_BUFFER, num_vertices * sizeof(float), vertices,
               GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, num_indices * sizeof(float), indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
}

void Mesh::Core::bind() {
  glBindVertexArray(vertex_array);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer);
}

Mesh::Mesh() : id(0) {};

Mesh::IDType Mesh::add_mesh(Core *core) {
  static IDType current_id = 1;
  IDType new_id = current_id++;
  global_container[new_id] = core;
  return new_id;
}

Mesh Mesh::load_mesh(float *vertices, unsigned int num_vertices,
                     unsigned int *indices, unsigned int num_indices) {
  Core *core = new Core(vertices, num_vertices, indices, num_indices);
  Mesh mesh;
  mesh.id = add_mesh(core);
  return mesh;
}

Mesh Mesh::load_mesh(std::vector<float> vertices,
                     std::vector<unsigned int> indices) {
  Core *core = new Core(vertices.data(), vertices.size(), indices.data(),
                        indices.size());
  Mesh mesh;
  mesh.id = add_mesh(core);
  return mesh;
}

void Mesh::bind() { Mesh::get_core(id)->bind(); }
