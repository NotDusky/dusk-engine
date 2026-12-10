#include "window.h"
#include <GLFW/glfw3.h>

std::map<Window::IDType, Window::Core *> Window::global_container;

Window::Core::Core(int width, int height) {
  window = glfwCreateWindow(width, height, "window", NULL, NULL);
  glfwSetFramebufferSizeCallback(window, Window::framebuffer_size_callback);
  glfwSetKeyCallback(window, input_callback);
}

Window::Core::~Core() {
  glfwDestroyWindow(window);
}

Window::IDType Window::add_core(Core *core) {
  static IDType current = 1;
  IDType new_id = current++;
  global_container[new_id] = core;
  return new_id;
}

Window Window::create(int width, int height) {
  Core *core = new Core(width, height);
  Window window;
  window.id = add_core(core);
  return window;
}

void Window::set_current() {
  glfwMakeContextCurrent(get_core(id)->window);
}

bool Window::should_close() {
  return glfwWindowShouldClose(get_core(id)->window);
}

void Window::start() {
  int width, height;
  glfwGetFramebufferSize(get_core(id)->window, &width, &height);
  glViewport(0, 0, width, height);
}

void Window::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
  glViewport(0, 0, width, height);
}

void Window::input_callback(GLFWwindow *glfw_window, int key, int scancode, int action, int mods) {
  Core* core = Window::get_core(glfw_window);
  // core->input.input_callback(key, action);
}
