#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string Shader::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Не удалось открыть шейдер: " + path);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
GLuint Shader::compile(GLenum type, const std::string& source, const std::string& path) {
    GLuint shader = glCreateShader(type);
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);
    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::string log(static_cast<size_t>(length), '\0');
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error("Ошибка компиляции " + path + ":\n" + log);
    }
    return shader;
}
Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    GLuint vs = compile(GL_VERTEX_SHADER, readFile(vertexPath), vertexPath);
    GLuint fs = 0;
    try {
        fs = compile(GL_FRAGMENT_SHADER, readFile(fragmentPath), fragmentPath);
        id_ = glCreateProgram();
        glAttachShader(id_, vs);
        glAttachShader(id_, fs);
        glLinkProgram(id_);
        GLint success = GL_FALSE;
        glGetProgramiv(id_, GL_LINK_STATUS, &success);
        if (!success) {
            GLint length = 0;
            glGetProgramiv(id_, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<size_t>(length), '\0');
            glGetProgramInfoLog(id_, length, nullptr, log.data());
            throw std::runtime_error("Ошибка линковки шейдеров:\n" + log);
        }
    } catch (...) {
        glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        throw;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
}
Shader::~Shader() { if (id_) glDeleteProgram(id_); }
void Shader::use() const { glUseProgram(id_); }
void Shader::setBool(const std::string& n, bool v) const { glUniform1i(glGetUniformLocation(id_, n.c_str()), v); }
void Shader::setInt(const std::string& n, int v) const { glUniform1i(glGetUniformLocation(id_, n.c_str()), v); }
void Shader::setFloat(const std::string& n, float v) const { glUniform1f(glGetUniformLocation(id_, n.c_str()), v); }
void Shader::setVec3(const std::string& n, const glm::vec3& v) const { glUniform3fv(glGetUniformLocation(id_, n.c_str()), 1, &v[0]); }
void Shader::setMat4(const std::string& n, const glm::mat4& v) const { glUniformMatrix4fv(glGetUniformLocation(id_, n.c_str()), 1, GL_FALSE, &v[0][0]); }
