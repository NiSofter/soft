#include "render/SkinPreviewRenderer.hpp"

#include <vector>

#include <glad/gl.h>
#include <lodepng.h>

namespace nova::render {

bool SkinPreviewRenderer::initialize() {
    const std::string vs = R"(
        #version 330 core
        layout(location=0) in vec3 aPos;
        layout(location=1) in vec2 aUv;
        out vec2 uv;
        uniform float uRot;
        void main(){
            mat2 r = mat2(cos(uRot), -sin(uRot), sin(uRot), cos(uRot));
            vec2 xz = r * aPos.xz;
            gl_Position = vec4(xz.x * 0.5, aPos.y * 0.8, xz.y * 0.2 + 0.2, 1.0);
            uv = aUv;
        }
    )";
    const std::string fs = R"(
        #version 330 core
        in vec2 uv;
        out vec4 frag;
        uniform sampler2D skin;
        void main(){ frag = texture(skin, uv); }
    )";

    if (!shader_.load(vs, fs)) return false;

    float vertices[] = {
        -0.3f,-0.6f,0.f, 0.f,1.f,
         0.3f,-0.6f,0.f, 1.f,1.f,
         0.3f, 0.6f,0.f, 1.f,0.f,
        -0.3f,-0.6f,0.f, 0.f,1.f,
         0.3f, 0.6f,0.f, 1.f,0.f,
        -0.3f, 0.6f,0.f, 0.f,0.f,
    };
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glGenTextures(1, &texture_);
    glBindTexture(GL_TEXTURE_2D, texture_);
    unsigned char pixel[] = {200, 200, 200, 255};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return true;
}

bool SkinPreviewRenderer::loadSkinTexture(const std::string& pngPath) {
    std::vector<unsigned char> image;
    unsigned width = 0;
    unsigned height = 0;
    if (lodepng::decode(image, width, height, pngPath) != 0) {
        return false;
    }

    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(width), static_cast<GLsizei>(height), 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, image.data());
    return true;
}

void SkinPreviewRenderer::draw(float rotationRadians) const {
    shader_.use();
    glUniform1f(glGetUniformLocation(shader_.id(), "uRot"), rotationRadians);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

} // namespace nova::render
