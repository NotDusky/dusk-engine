#include "window.h"
#include <GLFW/glfw3.h>

Window::Window(int width, int height) {
  window = glfwCreateWindow(width, height, "window", NULL, NULL);
  glfwSetFramebufferSizeCallback(window, Window::framebuffer_size_callback);
}

Window::~Window() {
  glfwDestroyWindow(window);
}

void Window::set_current() {
  glfwMakeContextCurrent(window);
}

bool Window::should_close() {
  return glfwWindowShouldClose(window);
}

void Window::start() {
  int width, height;
  glfwGetFramebufferSize(window, &width, &height);
  glViewport(0, 0, width, height);
}

void Window::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
  glViewport(0, 0, width, height);
}
