#pragma once
#include <random>
#include <vector>

#include "app.hpp"
#include "apple.hpp"
#include "instance.hpp"
#include "snake.hpp"

constexpr float CELL_SIZE = 20.0f;
constexpr int APPLE_COUNT = 16;

class Test : public App {
public:
    Test() : App("Hello World!") {}

protected:
    void on_start(Renderer& r) override {
        shader.load("res/shaders/vert.glsl", "res/shaders/frag.glsl");
        r.set_shader(shader);

        toggle_fullscreen();

        Eigen::Vector2i size = window_size();
        camera.set_orthographic(size.x(), size.y());

        int cells_x = 0;
        int cells_y = 0;

        for (float y = 0; y < float(size.y()); y += CELL_SIZE) {
            cells_x = 0;
            for (float x = 0; x < float(size.x()); x += CELL_SIZE) {
                grid.emplace_back(Instance{
                    .pos_x = x + CELL_SIZE / 2.0f,
                    .pos_y = y + CELL_SIZE / 2.0f,
                    .z_order = -1.0f,
                    .scale_x = CELL_SIZE - 1.0f,
                    .scale_y = CELL_SIZE - 1.0f,
                    .r = 0.1f, .g = 0.1f, .b = 0.1f,
                    .a = 1.0f
                });
                cells_x++;
            }
            cells_y++;
        }

        dist_x = std::uniform_int_distribution<int>(0, cells_x);
        dist_y = std::uniform_int_distribution<int>(0, cells_y);

        for (int i = 0; i < APPLE_COUNT; ++i) {
            apples.emplace_back(Apple{dist_x(engine), dist_y(engine)});

            while (apples[i].x == cells_x / 2 && apples[i].y == cells_y / 2) {
                apples[i] = Apple{dist_x(engine), dist_y(engine)};
            }

            apple_instances.emplace_back(Instance{
               .pos_x = apples[i].x * CELL_SIZE + CELL_SIZE / 2.0f,
               .pos_y = apples[i].y * CELL_SIZE + CELL_SIZE / 2.0f,
               .z_order = -0.5f,
               .scale_x = CELL_SIZE - 1.0f,
               .scale_y = CELL_SIZE - 1.0f,
               .r = 0.6f, .g = 0.1f, .b = 0.0f,
               .round = true
            });
        }

        snake.init(CELL_SIZE, cells_x / 2, cells_y / 2);
    }

    void on_update(float dt) override {
        if (!stopped) {
            int snake_dir = get_snake_dir();
            snake.update(dt, snake_dir);

            for (int i = 0; i < apples.size(); i++) {
                Apple& apple = apples[i];
                Instance& apple_inst = apple_instances[i];

                if (apple.x == snake.pos_x() && apple.y == snake.pos_y()) {
                    snake.eat();

                    apple.x = dist_x(engine);
                    apple.y = dist_y(engine);

                    apple_inst.pos_x = apple.x * CELL_SIZE + CELL_SIZE / 2.0f;
                    apple_inst.pos_y = apple.y * CELL_SIZE + CELL_SIZE / 2.0f;
                }
            }
        }

        stopped |= snake.dead();

        if (stopped && get_key(GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            stop();
        }
    }

    void on_render(Renderer& r) override {
        r.draw_instanced(grid.data(), grid.size(), camera, 1);
        r.draw_instanced(apple_instances.data(), apple_instances.size(), camera);
        r.draw_instanced(snake.instances(), snake.length(), camera);
    }

    void on_stop() override {};

private:
    Shader shader;
    Camera camera;

    std::vector<Instance> grid;

    std::vector<Apple> apples;
    std::vector<Instance> apple_instances;

    Snake snake;

    std::mt19937 engine{std::random_device{}()};

    std::uniform_int_distribution<int> dist_x;
    std::uniform_int_distribution<int> dist_y;

    bool stopped = false;

    int get_snake_dir() {
        static int dir = -1;
        static int rebound = 0;
        constexpr int REBOUND_FRAMES = 5;

        if (rebound > 0) {
            --rebound;
            return dir;
        }

        int new_dir = dir;

        if (get_key(GLFW_KEY_W) == GLFW_PRESS && dir != 1) new_dir = 0;
        if (get_key(GLFW_KEY_S) == GLFW_PRESS && dir != 0) new_dir = 1;
        if (get_key(GLFW_KEY_A) == GLFW_PRESS && dir != 3) new_dir = 2;
        if (get_key(GLFW_KEY_D) == GLFW_PRESS && dir != 2) new_dir = 3;

        if (new_dir != dir) {
            dir = new_dir;
            rebound = REBOUND_FRAMES;
        }

        return dir;
    }
};