#pragma once

#include "core/OpenGL.h"
#include <glm/glm.hpp>

class Application;

class UILayer
{
public:
    void init(GLFWwindow* window);
    void shutdown();

    void beginFrame();
    void endFrame();
    void draw(Application& app);

private:
    void drawMarkingMenu();

    // Marking menu state
    bool      m_markingMenuOpen  = false;
    glm::vec2 m_markingMenuOrigin = {};
    int       m_hoveredItem       = -1;
};
