#pragma once
#include <cassert>
#include <cstddef>

#include "shader.hpp"
#include "instance.hpp"
#include "quad.hpp"
#include "camera.hpp"

#ifndef MAX_INSTANCES
    #define MAX_INSTANCES 10000
#endif

class Renderer {
public:
    Renderer() = default;
    ~Renderer() = default;

    void init() {
        glGenVertexArrays(1, &vao_);
        glBindVertexArray(vao_);

        glGenBuffers(1, &vbo_);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_);
        glBufferData(GL_ARRAY_BUFFER, sizeof(Quad::vertices), Quad::vertices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2*sizeof(float)));

        glGenBuffers(1, &instance_vbo_);
        glBindBuffer(GL_ARRAY_BUFFER, instance_vbo_);
        glBufferData(GL_ARRAY_BUFFER, MAX_INSTANCES * 11 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

        glEnableVertexAttribArray(2); // pos (x,y,z)
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(0*sizeof(float)));
        glVertexAttribDivisor(2, 1);

        glEnableVertexAttribArray(3); // scale (x,y)
        glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
        glVertexAttribDivisor(3, 1);

        glEnableVertexAttribArray(4); // rot
        glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(5*sizeof(float)));
        glVertexAttribDivisor(4, 1);

        glEnableVertexAttribArray(5); // col (r,g,b,a)
        glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
        glVertexAttribDivisor(5, 1);

        glEnableVertexAttribArray(6); // round
        glVertexAttribPointer(6, 1, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(10*sizeof(float)));
        glVertexAttribDivisor(6, 1);

        glGenBuffers(1, &ibo_);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(Quad::indices), Quad::indices, GL_STATIC_DRAW);

        glBindVertexArray(0);
    }
    
    void set_shader(Shader& shader) {
        shader_ = &shader;
        shader_->bind();
    }

    void draw(const Instance& instance, Camera& camera, int draw_mode = 0) {
        assert(shader_);

        shader_->bind();
        shader_->set_uniform_mat4f("u_view", camera.view_matrix());
        shader_->set_uniform_mat4f("u_proj", camera.projection_matrix());
        shader_->set_uniform_bool ("u_instanced", false);

        shader_->set_uniform_vec3f("u_pos",   instance.pos_x, instance.pos_y, instance.z_order);
        shader_->set_uniform_vec2f("u_scale", instance.scale_x, instance.scale_y);
        shader_->set_uniform_1f   ("u_rot",   instance.rot);
        shader_->set_uniform_vec4f("u_color", instance.r, instance.g, instance.b, instance.a);
        shader_->set_uniform_1f   ("u_round", instance.round);

        glBindVertexArray(vao_);
        GLenum mode = (draw_mode == 1) ? GL_LINE_LOOP : GL_TRIANGLES;
        glDrawElements(mode, 6, GL_UNSIGNED_INT, nullptr);
    }

    void draw_instanced(const Instance* instances, size_t count, Camera& camera, int draw_mode = 0) {
        if (count == 0) return;
        assert(shader_);
        assert(count <= MAX_INSTANCES);
    
        shader_->bind();
        shader_->set_uniform_mat4f("u_view", camera.view_matrix());
        shader_->set_uniform_mat4f("u_proj", camera.projection_matrix());
        shader_->set_uniform_bool ("u_instanced", true);
    
        glBindBuffer(GL_ARRAY_BUFFER, instance_vbo_);
        glBufferSubData(GL_ARRAY_BUFFER, 0, count * sizeof(Instance), instances);
    
        glBindVertexArray(vao_);
        GLenum mode = (draw_mode == 1) ? GL_LINE_LOOP : GL_TRIANGLES;
        glDrawElementsInstanced(mode, 6, GL_UNSIGNED_INT, nullptr, count);
    }

private:
    Shader* shader_;
    GLuint vao_;
    GLuint vbo_;
    GLuint ibo_;
    GLuint instance_vbo_;
};