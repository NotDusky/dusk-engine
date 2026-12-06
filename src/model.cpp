#include "model.h"

#include "shader.h"
#include "texture.h"
#include <iostream>

Model::Model() {}

Model::Model(ShaderProgram *shader) : shader(shader) {};

Model::Model(ShaderProgram *shader, Mesh mesh, Texture texture)
    : mesh(mesh), texture(texture) {
  attach_to_shader(shader);
}

void Model::attach_to_shader(ShaderProgram *shader) {
  if (this->shader) {
    this->shader->models.erase(this);
  }
  this->shader = shader;
  if (!shader) {
    std::cout << "ERROR::MODEL::SHADER_PROGRAM_ATTACH\n"
              << "Shader program not provided.\n"
              << std::endl;
    return;
  }
  shader->models.insert(this);
}

void Model::bind_all() {
    mesh.bind();
    texture.bind();
    int col_uloc = glGetUniformLocation(shader->program_id, "Color");
    if (col_uloc >= 0) {
      glUniform3f(col_uloc, color[0], color[1], color[2]);
    }
}
