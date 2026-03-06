#include "core/OpenGL.h"
#include "core/Window.h"
#include <stdexcept>
#include <iostream>

// ─────────────────────────────────────────────────────────────────────────────
Window::Window(const Props& props)
    : m_width(props.width), m_height(props.height)
{
    glfwSetErrorCallback(errorCallback);

    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW.");

    // OpenGL version: 4.1 core (compatible with macOS too)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // Required on macOS

    if (props.msaa)
    {
        glfwWindowHint(GLFW_SAMPLES, props.samples);
    }

    m_handle = glfwCreateWindow(props.width, props.height,
                                props.title.c_str(), nullptr, nullptr);
    if (!m_handle)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window.");
    }

    // Store pointer to this Window so callbacks can access it
    glfwSetWindowUserPointer(m_handle, this);
    glfwSetFramebufferSizeCallback(m_handle, framebufferSizeCallback);

    // Must make context current BEFORE setting swap interval
    glfwMakeContextCurrent(m_handle);

    if (props.vsync)
        glfwSwapInterval(1);
    else
        glfwSwapInterval(0);
}

Window::~Window()
{
    if (m_handle)
        glfwDestroyWindow(m_handle);
    glfwTerminate();
}

void Window::pollEvents()    { glfwPollEvents(); }
void Window::swapBuffers()   { glfwSwapBuffers(m_handle); }
void Window::makeContextCurrent() { glfwMakeContextCurrent(m_handle); }
bool Window::shouldClose() const  { return glfwWindowShouldClose(m_handle); }

// ─────────────────────────────────────────────────────────────────────────────
void Window::framebufferSizeCallback(GLFWwindow* win, int w, int h)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    self->m_width  = w;
    self->m_height = h;
    if (self->m_resizeFn)
        self->m_resizeFn(w, h);
}

void Window::errorCallback(int code, const char* desc)
{
    std::cerr << "[GLFW Error " << code << "] " << desc << "\n";
}
