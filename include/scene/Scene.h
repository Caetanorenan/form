#pragma once

#include "scene/Camera.h"
#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>

// ─────────────────────────────────────────────────────────────────────────────
//  SceneObject — base for anything in the scene
// ─────────────────────────────────────────────────────────────────────────────
struct SceneObject
{
    std::string name;
    glm::mat4   transform = glm::mat4(1.f);
    bool        visible   = true;
    bool        selected  = false;
};

// ─────────────────────────────────────────────────────────────────────────────
//  Scene — owns all objects and the viewport camera
// ─────────────────────────────────────────────────────────────────────────────
class Scene
{
public:
    Scene();

    Camera&       camera()       { return m_camera; }
    const Camera& camera() const { return m_camera; }

    const std::vector<std::unique_ptr<SceneObject>>& objects() const { return m_objects; }

    void addObject(std::unique_ptr<SceneObject> obj);
    void clear();

private:
    Camera m_camera;
    std::vector<std::unique_ptr<SceneObject>> m_objects;
};
