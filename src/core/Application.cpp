#include "core/OpenGL.h"
#include "core/Application.h"
#include <thread>
#include <chrono>
#include "core/Window.h"
#include "core/InputManager.h"
#include "core/Timer.h"
#include "renderer/Renderer.h"
#include "scene/Camera.h"
#include "scene/Scene.h"
#include "ui/UILayer.h"

#include <stdexcept>
#include <iostream>

Application* Application::s_instance = nullptr;

// ─────────────────────────────────────────────────────────────────────────────
Application::Application(const Config& cfg)
    : m_config(cfg)
{
    if (s_instance)
        throw std::runtime_error("Application already exists.");
    s_instance = this;

    init();
}

Application::~Application()
{
    shutdown();
    s_instance = nullptr;
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::init()
{
    // 1. Window + OpenGL context
    Window::Props wProps;
    wProps.title   = m_config.title;
    wProps.width   = m_config.width;
    wProps.height  = m_config.height;
    wProps.vsync   = m_config.vsync;
    wProps.msaa    = m_config.msaa;
    wProps.samples = m_config.samples;

    m_window = std::make_unique<Window>(wProps);
    m_window->makeContextCurrent();

    // 2. Load OpenGL functions via GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        throw std::runtime_error("Failed to initialize GLAD.");

    std::cout << "[GL] Vendor:   " << glGetString(GL_VENDOR)   << "\n";
    std::cout << "[GL] Renderer: " << glGetString(GL_RENDERER) << "\n";
    std::cout << "[GL] Version:  " << glGetString(GL_VERSION)  << "\n";

    // 3. Input
    m_input = std::make_unique<InputManager>();
    m_input->init(m_window->handle());

    // 4. Renderer
    m_renderer = std::make_unique<Renderer>();
    m_renderer->init(m_config.width, m_config.height);

    // 5. Scene + Camera
    m_scene = std::make_unique<Scene>();

    // 6. UI
    m_ui = std::make_unique<UILayer>();
    m_ui->init(m_window->handle());

    // 7. Timer
    m_timer = std::make_unique<Timer>();

    // Set initial camera aspect ratio
    m_scene->camera().setAspect((float)m_config.width / (float)m_config.height);

    // Resize callback
    m_window->setResizeCallback([this](int w, int h) {
        m_renderer->onResize(w, h);
        m_scene->camera().setAspect((float)w / (float)h);
    });

    std::cout << "[FORM] Initialized.\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::shutdown()
{
    m_ui->shutdown();
    m_renderer->shutdown();
    std::cout << "[FORM] Shutdown complete.\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::run()
{
    constexpr float kTargetDt = 1.f / 300.f; // 300 FPS cap

    while (m_running && !m_window->shouldClose())
    {
        float dt = m_timer->tick();

        // Sleep remaining time to cap at 300 FPS
        float remaining = kTargetDt - dt;
        if (remaining > 0.0005f)
        {
            auto sleepUs = (long long)(remaining * 1e6f);
            std::this_thread::sleep_for(std::chrono::microseconds(sleepUs));
        }

        m_window->pollEvents();
        m_input->update();

        onUpdate(dt);
        onRender();
        onUI();

        m_window->swapBuffers();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::onUpdate(float dt)
{
    (void)dt; // Reserved for animations and physics
    auto& cam   = m_scene->camera();
    auto& input = *m_input;

    // ── Orbital camera controls ──────────────────────────────────────────
    const float orbitSpeed = 0.008f;
    const float panSpeed   = 0.003f * cam.radius();
    const float zoomSpeed  = 0.12f;

    glm::vec2 delta = input.mouseDelta();

    // Clamp delta to avoid huge jumps
    delta = glm::clamp(delta, glm::vec2(-50.f), glm::vec2(50.f));

    // LMB = orbit
    if (input.isMouseDown(InputManager::MouseButton::Left))
        cam.orbit(-delta.x * orbitSpeed, delta.y * orbitSpeed);

    // MMB or RMB = pan
    if (input.isMouseDown(InputManager::MouseButton::Middle) ||
        input.isMouseDown(InputManager::MouseButton::Right))
        cam.pan(-delta.x * panSpeed, delta.y * panSpeed);

    // Scroll = zoom
    float scroll = input.scrollDelta();
    if (scroll != 0.f)
        cam.zoom(-scroll * zoomSpeed);

    // F = frame all
    if (input.isKeyPressed(GLFW_KEY_F))
        cam.frameAll();

    // Numpad view presets
    if (input.isKeyPressed(GLFW_KEY_KP_1)) cam.setViewPreset("front");
    if (input.isKeyPressed(GLFW_KEY_KP_3)) cam.setViewPreset("side");
    if (input.isKeyPressed(GLFW_KEY_KP_7)) cam.setViewPreset("top");
    if (input.isKeyPressed(GLFW_KEY_KP_5)) cam.setViewPreset("persp");

    // Esc = quit
    if (input.isKeyPressed(GLFW_KEY_ESCAPE))
        quit();
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::onRender()
{
    m_scene->camera().setAspect(m_window->aspectRatio());
    m_renderer->resetStats();
    m_renderer->beginFrame();
    m_renderer->drawGrid(m_scene->camera());
    m_renderer->drawScene(*m_scene, m_scene->camera());
    m_renderer->drawViewCube(m_scene->camera());
    m_renderer->endFrame();
}

// ─────────────────────────────────────────────────────────────────────────────
void Application::onUI()
{
    m_ui->beginFrame();
    m_ui->draw(*this);
    m_ui->endFrame();
}
