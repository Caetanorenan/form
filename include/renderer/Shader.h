#pragma once

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

// ─────────────────────────────────────────────────────────────────────────────
//  Shader
//  Compiles and links a GLSL vertex + fragment shader pair.
//  Provides a uniform cache for efficient uploads.
// ─────────────────────────────────────────────────────────────────────────────
class Shader
{
public:
    Shader() = default;
    ~Shader();

    // Load from .glsl files on disk
    static Shader fromFiles(const std::string& vertPath, const std::string& fragPath);

    // Load from source strings (useful for built-in shaders)
    static Shader fromSource(const std::string& vertSrc, const std::string& fragSrc);

    void bind()   const;
    void unbind() const;

    bool isValid() const { return m_programID != 0; }

    // ── Uniform setters ─────────────────────────────────────────────────────
    void setInt  (const std::string& name, int value);
    void setFloat(const std::string& name, float value);
    void setVec2 (const std::string& name, const glm::vec2& v);
    void setVec3 (const std::string& name, const glm::vec3& v);
    void setVec4 (const std::string& name, const glm::vec4& v);
    void setMat3 (const std::string& name, const glm::mat3& m);
    void setMat4 (const std::string& name, const glm::mat4& m);

private:
    Shader(uint32_t programID) : m_programID(programID) {}

    static uint32_t compileStage(uint32_t type, const std::string& src);
    static uint32_t linkProgram (uint32_t vert, uint32_t frag);

    int getUniformLocation(const std::string& name);

    uint32_t m_programID = 0;
    std::unordered_map<std::string, int> m_uniformCache;
};
