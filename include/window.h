#pragma once

#include <iostream>
#include <map>

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class InputHandler;

class Window {
private:
  class Core {
  public:
    Core(int width, int height);
    ~Core();

    GLFWwindow *window;
  };

public:
  typedef unsigned char IDType;

private:
  IDType id;
  static std::map<IDType, Core *> global_container;

  static IDType add_core(Core *);

  inline static Core *get_core(IDType id) {
    auto it = global_container.find(id);
    if (it == global_container.end()) {
      std::cout << "ERROR::WINDOW::GET_CORE\n"
                << "Core with id " << id << " not found\n"
                << std::endl;
      return nullptr;
    }
    return it->second;
  };

  inline static Core *get_core(GLFWwindow* glfw_window) {
    auto it = global_container.begin();
    while (it != global_container.end()) {
      if (it->second->window == glfw_window) {
        return it->second;
      }
    }
    std::cout << "ERROR::MESH::GET_CORE\n"
              << "Core with pointer " << glfw_window << " not found\n"
              << std::endl;
    return nullptr;
  };

  void on_size_change(int width, int height);

  static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

  static void input_callback(GLFWwindow *glfw_window, int key, int scancode, int action, int mods);

public:
  static Window create(int width = 640, int height = 480);

  void set_current();

  bool should_close();

  void start();

  inline void swap() { glfwSwapBuffers(get_core(id)->window); }
};
