#include "render/Shader.hpp"

#include <glad/gl.h>

namespace nova::render {

Shader::~Shader() {
    if (id_ != 0) {
        glDeleteProgram(id_);
    }
}

bool Shader::load(const std::string& vertexSrc, const std::string& fragmentSrc) {
    const auto compile = [](GLenum type, const std::string& src) {
        const GLuint shader = glCreateShader(type);
        const char* ptr = src.c_str();
        glShaderSource(shader, 1, &ptr, nullptr);
        glCompileShader(shader);
        GLint ok = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            glDeleteShader(shader);
            return 0u;
        }
        return shader;
    };

    const GLuint vs = compile(GL_VERTEX_SHADER, vertexSrc);
    const GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentSrc);
    if (!vs || !fs) {
        return false;
    }

    id_ = glCreateProgram();
    glAttachShader(id_, vs);
    glAttachShader(id_, fs);
    glLinkProgram(id_);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(id_, GL_LINK_STATUS, &ok);
    return ok == GL_TRUE;
}

void Shader::use() const {
    glUseProgram(id_);
}

} // namespace nova::render
