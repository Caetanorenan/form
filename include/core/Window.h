#pragma once

#include "core/OpenGL.h"
#include <string>
#include <functional>

// ─────────────────────────────────────────────────────────────────────────────
//  Window
//  Wraps GLFWwindow. Manages creation, destruction, events, and swap.
// ─────────────────────────────────────────────────────────────────────────────
class Window
{
public:
    struct Props
    {
        std::string title;
        int  width, height;
        bool vsync;
        bool msaa;
        int  samples;
    };

    explicit Window(const Props& props);
    ~Window();

    void pollEvents();
    void swapBuffers();
    void makeContextCurrent();

    bool  shouldClose()  const;
    int   width()        const { return m_width; }
    int   height()       const { return m_height; }
    float aspectRatio()  const { return (float)m_width / (float)m_height; }

    GLFWwindow* handle() const { return m_handle; }

    // Resize callback (called by Application)
    using ResizeFn = std::function<void(int, int)>;
    void setResizeCallback(ResizeFn fn) { m_resizeFn = fn; }

private:
    static void framebufferSizeCallback(GLFWwindow* win, int w, int h);
    static void errorCallback(int code, const char* desc);

    GLFWwindow* m_handle = nullptr;
    int         m_width, m_height;
    ResizeFn    m_resizeFn;
};
