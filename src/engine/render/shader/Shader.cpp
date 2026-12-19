#include "Shader.hpp"

#include "src/engine/filesystem/FileSystem.hpp"
#include "src/engine/log/Log.hpp"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath)
{
    const std::string vertexCode = FileSystem::readTextFile(vertexPath);
    const std::string fragmentCode = FileSystem::readTextFile(fragmentPath);

    if (vertexCode.empty() || fragmentCode.empty())
    {
        return;
    }

    const unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexCode);
    const unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentCode);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return;
    }

    m_programID = glCreateProgram();
    glAttachShader(m_programID, vertexShader);
    glAttachShader(m_programID, fragmentShader);
    glLinkProgram(m_programID);

    int success = 0;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(m_programID, 512, nullptr, infoLog);
        Log::print("Shader linking failed:");
        Log::print(infoLog);

        glDeleteProgram(m_programID);
        m_programID = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader()
{
    if (m_programID != 0)
    {
        glDeleteProgram(m_programID);
    }
}

void Shader::bind() const
{
    glUseProgram(m_programID);
}

void Shader::unbind() const
{
    glUseProgram(0);
}

unsigned int Shader::compileShader(unsigned int type, const std::string& source) const
{
    const unsigned int shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        Log::print("Shader compilation failed:");
        Log::print(infoLog);

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_programID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec4(const std::string& name, const glm::vec4& vec) const
{
    glUniform4fv(glGetUniformLocation(m_programID, name.c_str()), 1, glm::value_ptr(vec));
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(glGetUniformLocation(m_programID, name.c_str()), value);
}