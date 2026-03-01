#pragma once

#include <string>

#include "render/Shader.hpp"

namespace nova::render {

class SkinPreviewRenderer {
public:
    bool initialize();
    bool loadSkinTexture(const std::string& pngPath);
    void draw(float rotationRadians) const;

private:
    Shader shader_;
    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int texture_ = 0;
};

} // namespace nova::render
