#include "renderer/Grid.h"
#include "core/OpenGL.h"
#include <iostream>

Grid::Grid()
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    build();
    upload();
    std::cout << "[Grid] Created VAO=" << m_vao << " VBO=" << m_vbo
              << " verts=" << m_vertCount << "\n";
}

Grid::~Grid()
{
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
}

// ─────────────────────────────────────────────────────────────────────────────
void Grid::build()
{
    m_verts.clear();

    const int   HALF      = 10;       // grid extends -10 to +10
    const float STEP      = 1.0f;
    const float extent    = (float)HALF;

    // Minor grid color
    glm::vec4 minor = { 0.28f, 0.32f, 0.38f, m_opacity };
    // Major grid color (every 5 units)
    glm::vec4 major = { 0.45f, 0.50f, 0.58f, m_opacity };

    // Lines parallel to Z axis (varying X)
    for (int i = -HALF; i <= HALF; ++i)
    {
        float x   = i * STEP;
        bool  isMajor = (i % 5 == 0);
        glm::vec4 col = isMajor ? major : minor;

        // Skip X=0 and Z=0 — those are axis lines drawn separately
        if (i == 0) continue;

        m_verts.push_back({ {x, 0.f, -extent}, col });
        m_verts.push_back({ {x, 0.f,  extent}, col });
    }

    // Lines parallel to X axis (varying Z)
    for (int i = -HALF; i <= HALF; ++i)
    {
        float z   = i * STEP;
        bool  isMajor = (i % 5 == 0);
        glm::vec4 col = isMajor ? major : minor;

        if (i == 0) continue;

        m_verts.push_back({ {-extent, 0.f, z}, col });
        m_verts.push_back({ { extent, 0.f, z}, col });
    }

    // X axis — red
    glm::vec4 axisX = { 0.85f, 0.25f, 0.25f, 0.9f };
    m_verts.push_back({ {-extent, 0.f, 0.f}, axisX });
    m_verts.push_back({ { extent, 0.f, 0.f}, axisX });

    // Z axis — blue
    glm::vec4 axisZ = { 0.25f, 0.40f, 0.85f, 0.9f };
    m_verts.push_back({ {0.f, 0.f, -extent}, axisZ });
    m_verts.push_back({ {0.f, 0.f,  extent}, axisZ });

    m_vertCount = (int)m_verts.size();
}

// ─────────────────────────────────────────────────────────────────────────────
void Grid::upload()
{
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
        m_verts.size() * sizeof(Vertex),
        m_verts.data(),
        GL_DYNAMIC_DRAW);

    // location 0 — position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, pos));

    // location 1 — color
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, color));

    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────────────────────
void Grid::setOpacity(float t)
{
    m_opacity = t;
    build();
    upload();
}

// ─────────────────────────────────────────────────────────────────────────────
void Grid::draw() const
{
    static int calls = 0;
    if (calls++ < 3)
        std::cout << "[Grid] draw() VAO=" << m_vao << " verts=" << m_vertCount << "\n";
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, m_vertCount);
    glBindVertexArray(0);
}
