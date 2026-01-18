#pragma once
#include <vector>

#include "instance.hpp"

class Snake {
public:
    Snake() {
        _cells.reserve(512);
        _cell_instances.reserve(512);
        _cells.resize(5);
        _cell_instances.resize(5);
    }

    void init(float cell_size, int pos_x, int pos_y) {
        float half_cell_size = cell_size / 2.0f;
        _cell_size = cell_size;
        
        for (size_t i = 0; i < _cells.size(); i++) {
            _cells[i].x = pos_x;
            _cells[i].y = pos_y + (_cells.size() - 1) - i;
            _cells[i].spawned = false;
    
            _cell_instances[i].pos_x = int(_cells[i].x) * cell_size + half_cell_size;
            _cell_instances[i].pos_y = int(_cells[i].y) * cell_size + half_cell_size;
            
            _cell_instances[i].z_order = 1.0f;
    
            _cell_instances[i].scale_x = cell_size - 1.0f;
            _cell_instances[i].scale_y = cell_size - 1.0f;
    
            float t = float(i)/float(_cells.size() - 1);
            float r = (0.6f - 0.2f) * t + 0.2f;
            float g = (0.72f - 0.32f) * t + 0.32f;

            _cell_instances[i].r = r;
            _cell_instances[i].g = g;
            _cell_instances[i].b = 0.0f;
        }
    }

    void update(float dt, int dir = -1) {
        float dir_x = 0.0f, dir_y = 0.0f;

        switch (dir) {
            default: break;
            case 0: dir_y = -1.0f; break;
            case 1: dir_y =  1.0f; break;
            case 2: dir_x = -1.0f; break;
            case 3: dir_x =  1.0f; break;
        }

        float half_cell_size = _cell_size / 2.0f;

        float old_x = _cells[0].x;
        float old_y = _cells[0].y;

        _cells[0].x += dir_x * _v_x * dt;
        _cells[0].y += dir_y * _v_y * dt;

        float new_x = _cells[0].x;
        float new_y = _cells[0].y;

        _cell_instances[0].pos_x = int(new_x) * _cell_size + half_cell_size;
        _cell_instances[0].pos_y = int(new_y) * _cell_size + half_cell_size;

        bool head_moved = (int(old_x) != int(new_x)) || (int(old_y) != int(new_y));

        if (head_moved) {
            for (size_t i = _cells.size() - 1; i > 1; i--) {
                if (!_cells[i].spawned) {
                    _cells[i] = _cells[i - 1];
                    _cell_instances[i].pos_x = int(_cells[i].x) * _cell_size + half_cell_size;
                    _cell_instances[i].pos_y = int(_cells[i].y) * _cell_size + half_cell_size;
                } else {
                    _cells[i].spawned = false;
                }
            }
        
            _cells[1].x = old_x;
            _cells[1].y = old_y;
            _cell_instances[1].pos_x = int(old_x) * _cell_size + half_cell_size;
            _cell_instances[1].pos_y = int(old_y) * _cell_size + half_cell_size;
        }

        for (size_t i = 1; i < _cells.size(); i++) {
            _alive = _cells[0] != _cells[i];
            if (!_alive) break;
        }
    }

    void eat() {
        _cells.push_back(_cells.back());
        _cells.back().spawned = true;
        _cell_instances.push_back(_cell_instances.back());
    }

    bool dead() const { return !_alive; }

    int pos_x() const { return int(_cells[0].x); }
    int pos_y() const { return int(_cells[0].y); }

    const Instance* instances() const { return _cell_instances.data(); }
    const size_t length() const { return _cells.size(); }

private:
    struct Cell {
        float x, y;
        bool spawned;

        bool operator == (Cell& other) {
            return int(x) == int(other.x) && int(y) == int(other.y);
        }

        bool operator != (Cell& other) {
            return !(*this == other);
        }
    };

    std::vector<Cell> _cells;
    std::vector<Instance> _cell_instances;
    float _cell_size;

    float _v_x = 12.0f;
    float _v_y = 12.0f;

    bool _alive = true;
};