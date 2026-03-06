#include "renderer/VertexArray.h"
#include <glad/glad.h>

VertexArray::VertexArray()  { glGenVertexArrays(1, &m_id); }
VertexArray::~VertexArray() { if (m_id) glDeleteVertexArrays(1, &m_id); }
void VertexArray::bind()    const { glBindVertexArray(m_id); }
void VertexArray::unbind()  const { glBindVertexArray(0); }
