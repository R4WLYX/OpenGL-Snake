#pragma once
#include <string>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <Eigen/Dense>

class Window {
public:
    Window() = default;
    ~Window() = default;

    bool init(const std::string& title) {

        monitor_ = glfwGetPrimaryMonitor();
        glfwGetMonitorWorkarea(monitor_, &windowed_pos_.x(), &windowed_pos_.y(), &window_size_.x(), &window_size_.y());
        
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

        window_ = glfwCreateWindow(window_size_.x(), window_size_.y(), title.c_str(), nullptr, nullptr);
        if (!window_) return false;

        glfwSetWindowUserPointer(window_, this);
        glfwSetFramebufferSizeCallback(
            window_,
            [](GLFWwindow* w, int width, int height) {
                auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));

                self->window_size_.x()  = width;
                self->window_size_.y() = height;
                glViewport(0, 0, width, height);
            }
        );
        glfwSetWindowPosCallback(
            window_,
            [](GLFWwindow* w, int xpos, int ypos) {
                auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));

                if (!self->fullscreen_) {
                    self->windowed_pos_.x()  = xpos;
                    self->windowed_pos_.y() = ypos;
                }
            }
        );

        glfwMakeContextCurrent(window_);
        glfwSwapInterval(0);

        if (glewInit() != GLEW_OK) return false;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  

        return true;
    }

    Eigen::Vector2i size() const { return window_size_; }
    int width() const { return size().x(); }
    int height() const { return size().y(); }

    GLFWwindow* handle() const { return window_; }
    bool should_close() const { return glfwWindowShouldClose(window_); }

    void close() {
        if (window_) glfwSetWindowShouldClose(window_, GLFW_TRUE);
    }

    void destroy() {
        if (window_) glfwDestroyWindow(window_);
    }

    void set_fullscreen(bool fullscreen) {
        fullscreen_ = fullscreen;

        if (fullscreen) {
            glfwGetWindowPos(window_, &windowed_pos_.x(), &windowed_pos_.y());
            glfwGetWindowSize(window_, &windowed_size_.x(), &windowed_size_.y());

            const GLFWvidmode* mode = glfwGetVideoMode(monitor_);

            glfwSetWindowAttrib(window_, GLFW_DECORATED, GLFW_FALSE);
            glfwSetWindowAttrib(window_, GLFW_RESIZABLE, GLFW_FALSE);

            glfwSetWindowPos(window_, 0, 0);
            glfwSetWindowSize(window_, mode->width, mode->height);
        } else {
            glfwSetWindowAttrib(window_, GLFW_DECORATED, GLFW_TRUE);
            glfwSetWindowAttrib(window_, GLFW_RESIZABLE, GLFW_TRUE);

            glfwSetWindowPos(window_, windowed_pos_.x(), windowed_pos_.y());
            glfwSetWindowSize(window_, windowed_size_.x(), windowed_size_.y());
        }
    }
    void toggle_fullscreen() { set_fullscreen(!fullscreen_); }

    bool is_fullscreen() const { return fullscreen_; }

    void clear(float r = 0, float g = 0, float b = 0, float a = 1) {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void swap_buffers() {
        glfwSwapBuffers(window_);
    }

    void poll_events() {
        glfwPollEvents();
    }
    
private:
    Eigen::Vector2i window_size_{0, 0};
    Eigen::Vector2i windowed_pos_{0, 0};
    Eigen::Vector2i windowed_size_{0, 0};
    GLFWmonitor* monitor_ = nullptr;
    GLFWwindow* window_ = nullptr;
    bool fullscreen_ = false;
};