#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/gl.h>

#include <stb_image.h>

class Texture {
public:
  Texture();
  Texture(const char* filename);

  bool load_texture(const char* filename);

  void bind();

  void set_to_default();

  static constexpr unsigned char default_texture[] = { 0xff, 0x00, 0xff };

private:
  unsigned int texture;
};
