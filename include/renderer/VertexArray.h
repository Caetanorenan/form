#pragma once
#include <cstdint>

class VertexArray
{
public:
    VertexArray();
    ~VertexArray();

    void bind()   const;
    void unbind() const;

    uint32_t id() const { return m_id; }

private:
    uint32_t m_id = 0;
};
