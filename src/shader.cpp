#include "shader.h"

Shader::Shader(int type) {
  shader_id = glCreateShader(type);
}

Shader::~Shader() {
  glDeleteShader(shader_id);
}

void Shader::load_str(const char *source) {
  glShaderSource(shader_id, 1, &source, NULL);
  glCompileShader(shader_id);

  int success;
  char infoLog[512];
  glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
  if (!success) {
      glGetShaderInfoLog(shader_id, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
      std::cout << "ERROR::SHADER::SOURCE::START\n" << source << "\nERROR::SHADER::SOURCE::END" << std::endl;
  }
}

ShaderProgram::ShaderProgram() {
  program_id = glCreateProgram();
}

ShaderProgram::~ShaderProgram() {
  glDeleteProgram(program_id);
}

void ShaderProgram::attach_shader(Shader shader) {
  glAttachShader(program_id, shader.get_id());
}

void ShaderProgram::link() {
  glLinkProgram(program_id);
  int success;
  char infoLog[512];
  glGetProgramiv(program_id, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program_id, 512, NULL, infoLog);
    std::cout << "ERROR::SHADER_PROGRAM::COMPILATION_FAILED\n" << infoLog << std::endl;
  }
}

void ShaderProgram::enable() {
  glUseProgram(program_id);
}

void ShaderProgram::render() {
  this->enable();
  for (auto model : models) {
    render_model(model);
  }
}

void ShaderProgram::render_model(Model *model) {
  model->get_mesh().bind();
  int col_uloc = glGetUniformLocation(program_id, "Color");
  if (col_uloc >= 0) {
    float *color = model->get_color();
    glUniform3f(col_uloc, color[0], color[1], color[2]);
  }
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
