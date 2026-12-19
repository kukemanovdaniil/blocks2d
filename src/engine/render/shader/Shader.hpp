#pragma once

#include <glm/glm.hpp>

#include <filesystem>
#include <string>

class Shader
{
public:
    Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void bind() const;
    void unbind() const;

    [[nodiscard]] bool isValid() const noexcept { return m_programID != 0; }

    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setVec4(const std::string& name, const glm::vec4& vec) const;
    void setInt(const std::string& name, int value) const;

private:
    [[nodiscard]] unsigned int compileShader(unsigned int type, const std::string& source) const;

    unsigned int m_programID = 0;
};
