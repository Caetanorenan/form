#pragma once
#include <cstdint>
#include <cstddef>

class IndexBuffer
{
public:
    IndexBuffer() = default;
    IndexBuffer(const uint32_t* data, uint32_t count);
    ~IndexBuffer();

    void bind()   const;
    void unbind() const;
    uint32_t count() const { return m_count; }

private:
    uint32_t m_id    = 0;
    uint32_t m_count = 0;
};
