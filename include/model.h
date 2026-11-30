#pragma once

#include "mesh.h"

class ShaderProgram;

class Model {
public:
  Model(ShaderProgram *shader, Mesh mesh);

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

private:
  float color[3] = {1.0f, 1.0f, 1.0f};
  ShaderProgram *shader;
  Mesh mesh;
};
