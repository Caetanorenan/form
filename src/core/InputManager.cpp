#include "core/OpenGL.h"
#include "core/InputManager.h"
#include <cstring>

InputManager* InputManager::s_instance = nullptr;

// ─────────────────────────────────────────────────────────────────────────────
void InputManager::init(GLFWwindow* window)
{
    s_instance = this;
    std::memset(m_keysDown, 0, sizeof(m_keysDown));
    std::memset(m_keysPrev, 0, sizeof(m_keysPrev));
    std::memset(m_mouseDown, 0, sizeof(m_mouseDown));
    std::memset(m_mousePrev, 0, sizeof(m_mousePrev));

    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
}

// ─────────────────────────────────────────────────────────────────────────────
void InputManager::update()
{
    std::memcpy(m_keysPrev,  m_keysDown,  sizeof(m_keysDown));
    std::memcpy(m_mousePrev, m_mouseDown, sizeof(m_mouseDown));

    if (m_firstFrame)
    {
        m_mousePrev2 = m_mousePos;
        m_firstFrame = false;
    }

    m_mouseDelta  = m_mousePos - m_mousePrev2;
    m_mousePrev2  = m_mousePos;
    m_scrollDelta = m_scrollAccum;
    m_scrollAccum = 0.f;
}

// ─────────────────────────────────────────────────────────────────────────────
bool InputManager::isKeyDown    (int key) const { return m_keysDown[key]; }
bool InputManager::isKeyPressed (int key) const { return  m_keysDown[key] && !m_keysPrev[key]; }
bool InputManager::isKeyReleased(int key) const { return !m_keysDown[key] &&  m_keysPrev[key]; }

bool InputManager::isMouseDown    (MouseButton btn) const { return m_mouseDown[(int)btn]; }
bool InputManager::isMousePressed (MouseButton btn) const { return  m_mouseDown[(int)btn] && !m_mousePrev[(int)btn]; }
bool InputManager::isMouseReleased(MouseButton btn) const { return !m_mouseDown[(int)btn] &&  m_mousePrev[(int)btn]; }

glm::vec2 InputManager::mouseNDC(int vpWidth, int vpHeight) const
{
    return {
         (m_mousePos.x / vpWidth)  * 2.f - 1.f,
        -((m_mousePos.y / vpHeight) * 2.f - 1.f)
    };
}

// ─────────────────────────────────────────────────────────────────────────────
void InputManager::keyCallback(GLFWwindow*, int key, int, int action, int)
{
    if (!s_instance || key < 0 || key >= GLFW_KEY_LAST) return;
    if (action == GLFW_PRESS)   s_instance->m_keysDown[key] = true;
    if (action == GLFW_RELEASE) s_instance->m_keysDown[key] = false;
}

void InputManager::mouseButtonCallback(GLFWwindow*, int btn, int action, int)
{
    if (!s_instance || btn < 0 || btn >= 3) return;
    s_instance->m_mouseDown[btn] = (action == GLFW_PRESS);
}

void InputManager::cursorPosCallback(GLFWwindow*, double x, double y)
{
    if (!s_instance) return;
    s_instance->m_mousePos = { (float)x, (float)y };
}

void InputManager::scrollCallback(GLFWwindow*, double, double yoff)
{
    if (!s_instance) return;
    s_instance->m_scrollAccum += (float)yoff;
}
