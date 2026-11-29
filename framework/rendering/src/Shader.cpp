#include <learn/rendering/Shader.h>

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace learn {


namespace {

std::string readSource(const std::filesystem::path& path) {
  std::ifstream file(path);
  std::ostringstream source;
  source << file.rdbuf();
  if (!source || file.bad())
    throw std::runtime_error("Cannot read shader: " + path.string());
  return source.str();
}

GLuint compileShader(GLenum type, const std::string& source, const std::filesystem::path& path) {
  const GLuint shader = glCreateShader(type);
  const char* data = source.c_str();
  glShaderSource(shader, 1, &data, nullptr);
  glCompileShader(shader);

  GLint success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char log[2048] = {};
    glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
    glDeleteShader(shader);
    throw std::runtime_error(path.string() + "\n" + log);
  }
  return shader;
}

}  // namespace

Shader::Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath) {
  const auto vertexSource = readSource(vertexPath);
  const auto fragmentSource = readSource(fragmentPath);
  const GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexSource, vertexPath);
  GLuint fragment;
  try {
    fragment = compileShader(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath);
  } catch (...) {
    glDeleteShader(vertex);
    throw;
  }

  ID = glCreateProgram();
  glAttachShader(ID, vertex);
  glAttachShader(ID, fragment);
  glLinkProgram(ID);
  glDeleteShader(vertex);
  glDeleteShader(fragment);

  GLint success;
  glGetProgramiv(ID, GL_LINK_STATUS, &success);
  if (!success) {
    char log[2048] = {};
    glGetProgramInfoLog(ID, sizeof(log), nullptr, log);
    glDeleteProgram(ID);
    throw std::runtime_error(vertexPath.string() + " + " + fragmentPath.string() + "\n" + log);
  }
}

Shader::~Shader() { glDeleteProgram(ID); }

void Shader::use() { glUseProgram(ID); }

void Shader::setBool(const std::string &name, bool value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

void Shader::setInt(const std::string &name, int value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const {
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setVec3(const std::string &name, float v1, float v2, float v3) {
  glUniform3f(glGetUniformLocation(ID, name.c_str()), v1, v2, v3);
}

void Shader::setVec3(const std::string &name, glm::vec3 vec) {
  glUniform3f(glGetUniformLocation(ID, name.c_str()), vec.x, vec.y, vec.z);
}

void Shader::setMat4(const std::string &name, glm::mat4 mat) {
  glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE,
                     &mat[0][0]);
}

}  // namespace learn
