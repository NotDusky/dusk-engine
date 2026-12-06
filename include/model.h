#pragma once

#include "mesh.h"
#include "texture.h"

class ShaderProgram;

class Model {
public:
  Model();
  Model(ShaderProgram *shader);
  Model(ShaderProgram *shader, Mesh mesh, Texture texture);

  inline Mesh get_mesh() { return mesh; };

  inline float* get_color() { return color; };

  inline void set_color(float color[3]) {
    this->color[0] = color[0];
    this->color[1] = color[1];
    this->color[2] = color[2];
  }

  inline void set_color(float r, float g, float b) {
    this->color[0] = r;
    this->color[1] = g;
    this->color[2] = b;
  }

  void attach_to_shader(ShaderProgram *shader);

  inline void set_mesh(Mesh mesh) { this->mesh = mesh; };

  inline void set_texture(Texture texture) { this->texture = texture; };

  void bind_all();

private:
  float color[3] = {1.0f, 1.0f, 1.0f};
  ShaderProgram *shader = nullptr;
  Mesh mesh;
  Texture texture;
};
