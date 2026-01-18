#pragma once
#include <chrono>

#include "window.hpp"
#include "renderer.hpp"
    
class App {
public:
    App(const std::string& title) {
        glewExperimental = GL_TRUE;
        glfwInit();
        
        window_.init(title);
        renderer_.init();
    }

    ~App() {
        glfwTerminate();
    }
    
    void run() {
        using clock = std::chrono::high_resolution_clock;
        
        running_ = true;
        
        constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;
        float accumulator = 0.0f;

        window_.clear();
        window_.swap_buffers();

        on_start(renderer_);

        auto prev = clock::now();

        while(running_ && !window_.should_close()) {
            auto now = clock::now();
            float frame_dt = std::chrono::duration<float>(now - prev).count();
            frame_dt = std::min(frame_dt, FIXED_TIMESTEP);
            prev = now;
            
            accumulator += frame_dt;

            window_.poll_events();
            
            while (accumulator >= FIXED_TIMESTEP) {
                on_update(FIXED_TIMESTEP);
                accumulator -= FIXED_TIMESTEP;
            }
            
            window_.clear();
            on_render(renderer_);
            window_.swap_buffers();
        }

        on_stop();

        window_.destroy();
    }

    void stop() {
        running_ = false;
        window_.close();
    }

protected:
    virtual void on_start(Renderer& r) = 0;
    virtual void on_update(float dt) = 0;
    virtual void on_render(Renderer& r) = 0;
    virtual void on_stop() {};

    void set_fullscreen(bool fullscreen) {
        window_.set_fullscreen(fullscreen);
    }

    void toggle_fullscreen() {
        window_.toggle_fullscreen();
    }

    bool is_fullscreen() const {
        return window_.is_fullscreen();
    }

    Eigen::Vector2i window_size() const {
        return window_.size();
    }

    int window_width() const {
        return window_.width();
    }

    int window_height() const {
        return window_.height();
    }

    int get_key(int key = GLFW_KEY_UNKNOWN) {
        return glfwGetKey(window_.handle(), key);
    }

private:
    Window window_;
    Renderer renderer_;

    bool running_;
};