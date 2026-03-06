#include "renderer/Shader.h"
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <glm/gtc/type_ptr.hpp>

// ─────────────────────────────────────────────────────────────────────────────
Shader::~Shader()
{
    if (m_programID)
        glDeleteProgram(m_programID);
}

// ─────────────────────────────────────────────────────────────────────────────
Shader Shader::fromFiles(const std::string& vertPath, const std::string& fragPath)
{
    auto readFile = [](const std::string& path) -> std::string {
        std::ifstream file(path);
        if (!file.is_open())
            throw std::runtime_error("Cannot open shader: " + path);
        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    };

    return fromSource(readFile(vertPath), readFile(fragPath));
}

Shader Shader::fromSource(const std::string& vertSrc, const std::string& fragSrc)
{
    uint32_t vert = compileStage(GL_VERTEX_SHADER,   vertSrc);
    uint32_t frag = compileStage(GL_FRAGMENT_SHADER, fragSrc);
    uint32_t prog = linkProgram(vert, frag);

    glDeleteShader(vert);
    glDeleteShader(frag);

    return Shader(prog);
}

// ─────────────────────────────────────────────────────────────────────────────
uint32_t Shader::compileStage(uint32_t type, const std::string& src)
{
    uint32_t shader = glCreateShader(type);
    const char* c   = src.c_str();
    glShaderSource(shader, 1, &c, nullptr);
    glCompileShader(shader);

    int ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(std::string("[Shader compile error]\n") + log);
    }
    return shader;
}

uint32_t Shader::linkProgram(uint32_t vert, uint32_t frag)
{
    uint32_t prog = glCreateProgram();
    glAttachShader(prog, vert);
    glAttachShader(prog, frag);
    glLinkProgram(prog);

    int ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
        glDeleteProgram(prog);
        throw std::runtime_error(std::string("[Shader link error]\n") + log);
    }
    return prog;
}

// ─────────────────────────────────────────────────────────────────────────────
void Shader::bind()   const { glUseProgram(m_programID); }
void Shader::unbind() const { glUseProgram(0); }

int Shader::getUniformLocation(const std::string& name)
{
    auto it = m_uniformCache.find(name);
    if (it != m_uniformCache.end()) return it->second;

    // Make sure this program is active before querying
    int currentProgram = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgram);
    if ((uint32_t)currentProgram != m_programID)
        glUseProgram(m_programID);

    int loc = glGetUniformLocation(m_programID, name.c_str());
    m_uniformCache[name] = loc;
    return loc;
}

void Shader::setInt  (const std::string& n, int v)              { glUniform1i (getUniformLocation(n), v); }
void Shader::setFloat(const std::string& n, float v)            { glUniform1f (getUniformLocation(n), v); }
void Shader::setVec2 (const std::string& n, const glm::vec2& v) { glUniform2fv(getUniformLocation(n), 1, glm::value_ptr(v)); }
void Shader::setVec3 (const std::string& n, const glm::vec3& v) { glUniform3fv(getUniformLocation(n), 1, glm::value_ptr(v)); }
void Shader::setVec4 (const std::string& n, const glm::vec4& v) { glUniform4fv(getUniformLocation(n), 1, glm::value_ptr(v)); }
void Shader::setMat3 (const std::string& n, const glm::mat3& m) { glUniformMatrix3fv(getUniformLocation(n), 1, GL_FALSE, glm::value_ptr(m)); }
void Shader::setMat4 (const std::string& n, const glm::mat4& m) { glUniformMatrix4fv(getUniformLocation(n), 1, GL_FALSE, glm::value_ptr(m)); }
