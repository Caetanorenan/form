#pragma once

#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// ─────────────────────────────────────────────────────────────────────────────
//  Camera
//  Orbital (turntable) camera — standard for 3D modeling software.
//  Controlled by spherical coordinates around a target point.
//
//  Spherical coords:
//    theta  — azimuth (horizontal rotation, Y axis)
//    phi    — elevation (vertical angle from top)
//    radius — distance from target
// ─────────────────────────────────────────────────────────────────────────────
class Camera
{
public:
    enum class ProjectionMode { Perspective, Orthographic };

    struct State
    {
        glm::vec3 target  = { 0.f, 0.f, 0.f };
        float     theta   = 0.785f;   // 45°
        float     phi     = 1.047f;   // 60°
        float     radius  = 10.f;
        float     fov     = 45.f;
        float     nearZ   = 0.1f;
        float     farZ    = 1000.f;
    };

    Camera() { recalculate(); }
    explicit Camera(const State& state);

    // ── Update ──────────────────────────────────────────────────────────────
    void orbit(float dTheta, float dPhi);
    void pan  (float dx, float dy);
    void zoom (float delta);
    void frameAll();           // Reset to see all objects
    void setViewPreset(const std::string& preset); // "front","top","side","persp"

    // ── Matrices ────────────────────────────────────────────────────────────
    const glm::mat4& view()       const { return m_view; }
    const glm::mat4& projection() const { return m_projection; }
    glm::mat4        viewProjection() const { return m_projection * m_view; }

    // ── Accessors ───────────────────────────────────────────────────────────
    const glm::vec3& position() const { return m_position; }
    const glm::vec3& target()   const { return m_state.target; }
    float fov()                 const { return m_state.fov; }
    float radius()              const { return m_state.radius; }

    void setAspect(float aspect);
    void setFov(float fov);
    void setProjectionMode(ProjectionMode mode);

    const State& state() const { return m_state; }

    // ── Ray casting (for picking) ────────────────────────────────────────────
    // Returns a world-space ray from camera through screen point (ndc)
    struct Ray { glm::vec3 origin, direction; };
    Ray screenToRay(glm::vec2 ndc) const;

private:
    void recalculate();

    State           m_state;
    ProjectionMode  m_projMode = ProjectionMode::Perspective;
    float           m_aspect   = 16.f / 9.f;

    glm::vec3 m_position  = { 0.f, 0.f, 10.f };
    glm::mat4 m_view       = glm::mat4(1.f);
    glm::mat4 m_projection = glm::mat4(1.f);
};
