#include "game.h"
#include <GLFW/glfw3.h>

Game::Game() {
  glfwInit();
}

Game::~Game() {
  glfwTerminate();
}

void Game::init() {
  Game game = Game::get_instance();
  game.window = new Window();
  game.window->set_current();

  gladLoadGL(glfwGetProcAddress);

  game.window->start();
}

void Game::run() {
  Game game = Game::get_instance();
  while (!game.window->should_close()) {
    game.window->swap();
    glfwPollEvents();
    glDrawArrays(GL_TRIANGLES, 0, 3);
  }
}
