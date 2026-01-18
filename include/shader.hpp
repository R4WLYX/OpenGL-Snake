#pragma once
#include <iostream>
#include <string>

#include <GL/glew.h>

#include <Eigen/Dense>

#include "file.hpp"

class Shader {
public:
    Shader() : program_(glCreateProgram()) {}
    ~Shader() { glDeleteProgram(program_); }

    void load(const std::string& vert_file, const std::string& frag_file) {
        std::string vert_src = read_file(vert_file);
        std::string frag_src = read_file(frag_file);
        
        compile_attach(vert_src, GL_VERTEX_SHADER);
        compile_attach(frag_src, GL_FRAGMENT_SHADER);
        glLinkProgram(program_);

        int success;
        glGetProgramiv(program_, GL_LINK_STATUS, &success);
        if(!success) {
            char info[512];
            glGetProgramInfoLog(program_, 512, nullptr, info);
            std::cerr << "Shader linking failed: " << info << "\n";
        }
    }

    void bind() { glUseProgram(program_); }
    void unbind() { glUseProgram(0); }

    void set_uniform_bool(const std::string& name, bool x) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniform1i(location, x ? 1 : 0);
    }

    void set_uniform_1f(const std::string& name, float x) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniform1f(location, x);
    }

    void set_uniform_vec2f(const std::string& name, float x, float y) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniform2f(location, x, y);
    }

    void set_uniform_vec3f(const std::string& name, float x, float y, float z) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniform3f(location, x, y, z);
    }

    void set_uniform_vec4f(const std::string& name, float x, float y, float z, float w) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniform4f(location, x, y, z, w);
    }

    void set_uniform_mat4f(const std::string& name, const Eigen::Matrix4f& mat) {
        int location = glGetUniformLocation(program_, name.c_str());
        glUniformMatrix4fv(location, 1, GL_FALSE, mat.data());
    }

private:
    unsigned int program_;

    void compile_attach(const std::string& src, unsigned int type) {
        unsigned int shader = glCreateShader(type);
        const char* csrc = src.c_str();
        glShaderSource(shader, 1, &csrc, nullptr);
        glCompileShader(shader);

        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if(!success) {
            char info[512];
            glGetShaderInfoLog(shader, 512, nullptr, info);
            std::cerr << "Shader compilation failed: " << info << "\n";
        }

        glAttachShader(program_, shader);
        glDeleteShader(shader);
    }
};