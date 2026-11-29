#include <learn/rendering/Texture.h>

#include <glad/glad.h>
#include <stdexcept>
#include <string>

#include <stb_image.h>

namespace learn {


unsigned int loadTexture(const std::filesystem::path& path) {
  int width, height, channels;
  auto* pixels = stbi_load(path.string().c_str(), &width, &height, &channels, 0);
  if (!pixels)
    throw std::runtime_error("Cannot load texture: " + path.string());

  const GLenum formats[] = {GL_RED, GL_RG, GL_RGB, GL_RGBA};
  const GLenum format = formats[channels - 1];
  GLuint texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  GLint alignment;
  glGetIntegerv(GL_UNPACK_ALIGNMENT, &alignment);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,
               GL_UNSIGNED_BYTE, pixels);
  glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
  stbi_image_free(pixels);

  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  return texture;
}

}  // namespace learn
