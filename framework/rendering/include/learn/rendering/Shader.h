#pragma once

#include <glad/glad.h>

#include <filesystem>
#include <glm/matrix.hpp>
#include <string>

namespace learn {


class Shader {
 public:
  unsigned int ID;

  Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
  ~Shader();
  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;
  void use();
  void setBool(const std::string& name, bool value) const;
  void setInt(const std::string& name, int value) const;
  void setFloat(const std::string& name, float value) const;
  void setVec3(const std::string& name, float v1, float v2, float v3);
  void setVec3(const std::string& name, glm::vec3 vec);
  void setMat4(const std::string& name, glm::mat4 mat);
};

}  // namespace learn
