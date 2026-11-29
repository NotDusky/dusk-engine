#pragma once

#include <iostream>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/gl.h>

class Shader {
public:
  Shader(int type);
  ~Shader();

  void load_str(const char *source);

  inline unsigned int get_id() { return shader_id; };

private:
  unsigned int shader_id;
};

class ShaderProgram {
public:
  ShaderProgram();
  ~ShaderProgram();

  void attach_shader(Shader shader);

  void link();

  void enable();

private:
  unsigned int program_id;
};
