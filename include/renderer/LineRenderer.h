#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <cstdint>

// ─────────────────────────────────────────────────────────────────────────────
//  LineRenderer
//  Simple immediate-mode line drawing. Call begin(), addLine() N times,
//  then draw(). Useful for debug geometry, construction lines, etc.
// ─────────────────────────────────────────────────────────────────────────────
class LineRenderer
{
public:
    struct Vertex {
        glm::vec3 pos;
        glm::vec4 color;
    };

    LineRenderer();
    ~LineRenderer();

    // Clear lines for this frame
    void begin();

    // Add a single line segment
    void addLine(const glm::vec3& a, const glm::vec3& b,
                 const glm::vec4& color = { 1.f, 1.f, 1.f, 1.f });

    // Add a polyline (connected segments)
    void addPolyline(const std::vector<glm::vec3>& pts,
                     const glm::vec4& color = { 1.f, 1.f, 1.f, 1.f });

    // Upload and draw — call after all addLine()
    void draw();

    int lineCount() const { return (int)m_verts.size() / 2; }

private:
    void upload();

    std::vector<Vertex> m_verts;
    uint32_t m_vao = 0;
    uint32_t m_vbo = 0;
};
