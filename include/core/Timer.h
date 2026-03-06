#pragma once
#include <GLFW/glfw3.h>

// ─────────────────────────────────────────────────────────────────────────────
//  Timer — delta time and elapsed time tracking
// ─────────────────────────────────────────────────────────────────────────────
class Timer
{
public:
    Timer() : m_last(glfwGetTime()) {}

    // Returns delta time since last tick (seconds)
    float tick()
    {
        double now = glfwGetTime();
        float  dt  = (float)(now - m_last);
        m_last     = now;
        m_elapsed += dt;
        return dt;
    }

    float elapsed() const { return m_elapsed; }

private:
    double m_last    = 0.0;
    float  m_elapsed = 0.f;
};
