#pragma once

#include "render/Shader.hpp"

namespace nova::render {

class BackgroundRenderer {
public:
    bool initialize();
    void draw(float time, float speed);

private:
    Shader shader_;
    unsigned int vao_ = 0;
};

} // namespace nova::render
