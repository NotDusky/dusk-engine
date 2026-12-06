#include "texture.h"

#include <iostream>

unsigned char default_texture[] = { 0xff, 0x00, 0xff };

Texture::Texture(const char *filename) {
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  int width, height, num_channels;
  unsigned char *data = stbi_load(filename, &width, &height, &num_channels, 0);

  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, default_texture);
    glGenerateMipmap(GL_TEXTURE_2D);
    std::cout << "ERROR::TEXTURE::INIT::LOAD_FILE\n"
              << "Failed to load file as image: "<< filename << "\n"
              << std::endl;
  }
  stbi_image_free(data);
}
