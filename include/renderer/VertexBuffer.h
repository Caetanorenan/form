#pragma once
#include <cstdint>
#include <cstddef>

class VertexBuffer
{
public:
    VertexBuffer() = default;
    VertexBuffer(const void* data, size_t size);
    ~VertexBuffer();

    void bind()   const;
    void unbind() const;
    void uploadData(const void* data, size_t size);

private:
    uint32_t m_id = 0;
};
