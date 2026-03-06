#include "core/Application.h"
#include <iostream>

int main()
{
    Application::Config cfg;
    cfg.title   = "FORM v0.1";
    cfg.width   = 1440;
    cfg.height  = 900;
    cfg.vsync   = true;
    cfg.msaa    = true;
    cfg.samples = 8;

    try
    {
        Application app(cfg);
        app.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "[FORM FATAL] " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
