#include "model.h"

#include <iostream>
#include "shader.h"

Model::Model(ShaderProgram *shader, Mesh mesh) : mesh(mesh), shader(shader) {
  if (!shader) {
    std::cout << "ERROR::MODEL::SHADER_PROGRAM_ATTACH\n"
              << "Shader program not provided.\n"
              << std::endl;
    return;
  }
  shader->models.insert(this);
}
