#pragma once

#include <string>

namespace nova::render {

class Shader {
public:
    Shader() = default;
    ~Shader();

    bool load(const std::string& vertexSrc, const std::string& fragmentSrc);
    void use() const;
    unsigned int id() const { return id_; }

private:
    unsigned int id_ = 0;
};

} // namespace nova::render
