#include "scene/Scene.h"
#include <iostream>

Scene::Scene()
{
    Camera::State s;
    s.target = { 0.f, 0.f, 0.f };
    s.theta  = 0.785f;
    s.phi    = 1.1f;
    s.radius = 20.f;
    s.fov    = 60.f;
    s.nearZ  = 0.01f;
    s.farZ   = 2000.f;

    m_camera = Camera(s);
    m_camera.setAspect(16.f / 9.f);

    // Verify state was applied
    std::cout << "[Scene] Camera phi=" << m_camera.state().phi
              << " radius=" << m_camera.state().radius
              << " pos=(" << m_camera.position().x << ","
              << m_camera.position().y << ","
              << m_camera.position().z << ")\n";
}

void Scene::addObject(std::unique_ptr<SceneObject> obj)
{
    m_objects.push_back(std::move(obj));
}

void Scene::clear()
{
    m_objects.clear();
}
