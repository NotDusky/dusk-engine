#pragma once

#include <unordered_set>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/gl.h>

#include "model.h"

class Shader {
public:
  Shader(int type);
  ~Shader();

  void load_str(const char *source);

  void load_file(const char *filename);

  inline unsigned int get_id() { return shader_id; };

private:
  unsigned int shader_id;
};

class ShaderProgram {
  friend Model;

public:
  ShaderProgram();
  ~ShaderProgram();

  void attach_shader(Shader shader);

  void link();

  void enable();

  void render();

private:
  unsigned int program_id;

  std::unordered_set<Model*> models;

  void render_model(Model* model);
};
