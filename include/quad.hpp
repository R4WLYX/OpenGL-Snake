#pragma once

struct Quad {
    inline static float vertices[16]{
        -0.5f, -0.5f, 0, 0,
         0.5f, -0.5f, 1, 0,
         0.5f,  0.5f, 1, 1,
        -0.5f,  0.5f, 0, 1
    };

    inline static unsigned int indices[6]{
        0, 1, 2,
        2, 3, 0
    };
};