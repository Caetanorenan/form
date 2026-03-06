#pragma once

#include "core/OpenGL.h"
#include <glm/glm.hpp>
#include <functional>
#include <unordered_map>

// ─────────────────────────────────────────────────────────────────────────────
//  InputManager
//  Centralizes all keyboard and mouse input.
//  Decouples input from subsystems — subsystems query state, don't read GLFW.
// ─────────────────────────────────────────────────────────────────────────────
class InputManager
{
public:
    enum class MouseButton { Left = 0, Middle = 1, Right = 2 };

    void init(GLFWwindow* window);
    void update(); // Call once per frame BEFORE processing

    // ── Keyboard ────────────────────────────────────────────────────────────
    bool isKeyDown    (int key) const; // Held
    bool isKeyPressed (int key) const; // Only first frame
    bool isKeyReleased(int key) const;

    // ── Mouse ───────────────────────────────────────────────────────────────
    bool      isMouseDown    (MouseButton btn) const;
    bool      isMousePressed (MouseButton btn) const;
    bool      isMouseReleased(MouseButton btn) const;

    glm::vec2 mousePos()   const { return m_mousePos; }
    glm::vec2 mouseDelta() const { return m_mouseDelta; }
    float     scrollDelta() const { return m_scrollDelta; }

    // Normalized device coordinates [-1, 1]
    glm::vec2 mouseNDC(int vpWidth, int vpHeight) const;

private:
    static void keyCallback     (GLFWwindow*, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow*, int btn, int action, int mods);
    static void cursorPosCallback(GLFWwindow*, double x, double y);
    static void scrollCallback  (GLFWwindow*, double xoff, double yoff);

    // Current and previous frame state
    bool m_keysDown[GLFW_KEY_LAST]       = {};
    bool m_keysPrev[GLFW_KEY_LAST]       = {};
    bool m_mouseDown[3]                  = {};
    bool m_mousePrev[3]                  = {};

    glm::vec2 m_mousePos   = {};
    glm::vec2 m_mousePrev2 = {};
    glm::vec2 m_mouseDelta = {};
    float     m_scrollDelta = 0.f;
    float     m_scrollAccum = 0.f;
    bool      m_firstFrame  = true;

    static InputManager* s_instance;
};
