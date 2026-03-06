#include "renderer/LineRenderer.h"
#include "core/OpenGL.h"

LineRenderer::LineRenderer()
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    // Allocate a large buffer upfront (dynamic)
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * 65536, nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, pos));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, color));

    glBindVertexArray(0);
}

LineRenderer::~LineRenderer()
{
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
}

void LineRenderer::begin()
{
    m_verts.clear();
}

void LineRenderer::addLine(const glm::vec3& a, const glm::vec3& b,
                           const glm::vec4& color)
{
    m_verts.push_back({ a, color });
    m_verts.push_back({ b, color });
}

void LineRenderer::addPolyline(const std::vector<glm::vec3>& pts,
                               const glm::vec4& color)
{
    for (size_t i = 0; i + 1 < pts.size(); ++i)
        addLine(pts[i], pts[i + 1], color);
}

void LineRenderer::draw()
{
    if (m_verts.empty()) return;

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0,
        m_verts.size() * sizeof(Vertex),
        m_verts.data());

    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, (GLsizei)m_verts.size());
    glBindVertexArray(0);
}
