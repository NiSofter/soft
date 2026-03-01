#include "render/BackgroundRenderer.hpp"

#include <glad/gl.h>

namespace nova::render {

bool BackgroundRenderer::initialize() {
    const std::string vs = R"(
        #version 330 core
        const vec2 verts[3] = vec2[](vec2(-1,-1), vec2(3,-1), vec2(-1,3));
        out vec2 uv;
        void main() {
            gl_Position = vec4(verts[gl_VertexID],0,1);
            uv = (verts[gl_VertexID] + 1.0) * 0.5;
        }
    )";
    const std::string fs = R"(
        #version 330 core
        in vec2 uv;
        out vec4 frag;
        uniform float uTime;
        uniform float uSpeed;
        float blob(vec2 p, vec2 c, float r){ return smoothstep(r, r-0.2, length(p-c)); }
        void main() {
            vec2 p = uv;
            vec3 color = vec3(0.08,0.09,0.12);
            for(int i=0;i<4;i++) {
                float t = uTime * uSpeed * (0.03 + i*0.02);
                vec2 c = vec2(0.5) + vec2(cos(t+i), sin(t*1.3+i*0.7)) * (0.2 + i*0.08);
                float b = blob(p, c, 0.35 + i*0.05);
                color += vec3(0.2,0.35,0.65) * b * 0.35;
            }
            frag = vec4(color, 1.0);
        }
    )";

    glGenVertexArrays(1, &vao_);
    return shader_.load(vs, fs);
}

void BackgroundRenderer::draw(float time, float speed) {
    shader_.use();
    glUniform1f(glGetUniformLocation(shader_.id(), "uTime"), time);
    glUniform1f(glGetUniformLocation(shader_.id(), "uSpeed"), speed);
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

} // namespace nova::render
