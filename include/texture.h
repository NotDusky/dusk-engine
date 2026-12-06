#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/gl.h>

#include <stb_image.h>

class Texture {
public:
  Texture(const char* filename);

private:
  unsigned int texture;
};
