#pragma once

#include <memory>
#include <string>

// Forward declarations
class Window;
class Renderer;
class Scene;
class UILayer;
class InputManager;
class Timer;

// ─────────────────────────────────────────────────────────────────────────────
//  Application
//  Central hub. Owns all subsystems and drives the main loop.
// ─────────────────────────────────────────────────────────────────────────────
class Application
{
public:
    struct Config
    {
        std::string title   = "FORM v0.1";
        int         width   = 1440;
        int         height  = 900;
        bool        vsync   = true;
        bool        msaa    = true;
        int         samples = 8;
    };

    explicit Application(const Config& cfg = {});
    ~Application();

    // Non-copyable, non-movable (singleton-like ownership)
    Application(const Application&)            = delete;
    Application& operator=(const Application&) = delete;

    void run();
    void quit() { m_running = false; }

    // Subsystem accessors
    Window&       window()   { return *m_window; }
    Renderer&     renderer() { return *m_renderer; }
    Scene&        scene()    { return *m_scene; }
    UILayer&      ui()       { return *m_ui; }
    InputManager& input()    { return *m_input; }

    static Application& get() { return *s_instance; }

private:
    void init();
    void shutdown();
    void onUpdate(float dt);
    void onRender();
    void onUI();

    Config m_config;
    bool   m_running = true;

    std::unique_ptr<Window>       m_window;
    std::unique_ptr<Renderer>     m_renderer;
    std::unique_ptr<Scene>        m_scene;
    std::unique_ptr<UILayer>      m_ui;
    std::unique_ptr<InputManager> m_input;
    std::unique_ptr<Timer>        m_timer;

    static Application* s_instance;
};
