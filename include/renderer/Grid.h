#pragma once

#include <cstdint>
#include <vector>
#include <glm/glm.hpp>

// ─────────────────────────────────────────────────────────────────────────────
//  Grid
//  CPU-generated line grid on Y=0 plane.
//  Renders major lines, minor lines, and colored X/Z axis lines.
// ─────────────────────────────────────────────────────────────────────────────
class Grid
{
public:
    struct Vertex {
        glm::vec3 pos;
        glm::vec4 color;
    };

    Grid();
    ~Grid();

    void draw() const;
    void setOpacity(float t);

private:
    void build();
    void upload();

    std::vector<Vertex> m_verts;
    float    m_opacity = 0.6f;

    uint32_t m_vao = 0;
    uint32_t m_vbo = 0;
    int      m_vertCount = 0;
};
