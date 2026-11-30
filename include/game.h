#pragma once

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "mesh.h"
#include "window.h"

class Game {
public:
  ~Game();

  static inline Game &get_instance() {
    static Game instance;
    return instance;
  }

  void run();

private:
  Game();

  void init();

  Window* window;
};
