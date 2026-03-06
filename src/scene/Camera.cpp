#include "scene/Camera.h"
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <cmath>

static constexpr float PI     = glm::pi<float>();
static constexpr float TWO_PI = 2.f * PI;

// ─────────────────────────────────────────────────────────────────────────────
Camera::Camera(const State& state)
    : m_state(state)
{
    recalculate();
}

// ─────────────────────────────────────────────────────────────────────────────
void Camera::orbit(float dTheta, float dPhi)
{
    m_state.theta += dTheta;
    // Clamp phi to avoid gimbal lock at poles
    m_state.phi = std::clamp(m_state.phi + dPhi, 0.02f, PI - 0.02f);
    recalculate();
}

void Camera::pan(float dx, float dy)
{
    // Move target in the camera's local XY plane
    glm::vec3 right = glm::normalize(glm::cross(
        m_position - m_state.target, glm::vec3(0, 1, 0)));
    glm::vec3 up = glm::normalize(glm::cross(right,
        m_position - m_state.target));

    m_state.target += right * dx + up * dy;
    recalculate();
}

void Camera::zoom(float delta)
{
    m_state.radius = std::clamp(m_state.radius * (1.f + delta),
                                0.5f, 500.f);
    recalculate();
}

void Camera::frameAll()
{
    m_state.target = { 0.f, 0.f, 0.f };
    m_state.radius = 10.f;
    m_state.theta  = 0.785f;
    m_state.phi    = 1.047f;
    recalculate();
}

void Camera::setViewPreset(const std::string& preset)
{
    if      (preset == "front") { m_state.theta = 0.f;     m_state.phi = PI * 0.5f; }
    else if (preset == "back")  { m_state.theta = PI;       m_state.phi = PI * 0.5f; }
    else if (preset == "top")   { m_state.theta = 0.f;     m_state.phi = 0.01f; }
    else if (preset == "bottom"){ m_state.theta = 0.f;     m_state.phi = PI - 0.01f; }
    else if (preset == "side")  { m_state.theta = PI*0.5f;  m_state.phi = PI * 0.5f; }
    else if (preset == "persp") { m_state.theta = PI*0.25f; m_state.phi = PI * 0.35f; }
    recalculate();
}

// ─────────────────────────────────────────────────────────────────────────────
void Camera::setAspect(float aspect)
{
    m_aspect = aspect;
    recalculate();
}

void Camera::setFov(float fov)
{
    m_state.fov = std::clamp(fov, 5.f, 160.f);
    recalculate();
}

// ─────────────────────────────────────────────────────────────────────────────
Camera::Ray Camera::screenToRay(glm::vec2 ndc) const
{
    // Unproject two points at different depths
    glm::mat4 invVP = glm::inverse(m_projection * m_view);

    glm::vec4 near4 = invVP * glm::vec4(ndc.x, ndc.y, -1.f, 1.f);
    glm::vec4 far4  = invVP * glm::vec4(ndc.x, ndc.y,  1.f, 1.f);

    glm::vec3 nearPt = glm::vec3(near4) / near4.w;
    glm::vec3 farPt  = glm::vec3(far4)  / far4.w;

    return { nearPt, glm::normalize(farPt - nearPt) };
}

// ─────────────────────────────────────────────────────────────────────────────
void Camera::recalculate()
{
    // Z-up spherical → Cartesian
    // phi = angle from Z axis (0 = top), theta = angle around Z
    float x = m_state.target.x + m_state.radius
              * std::sin(m_state.phi) * std::sin(m_state.theta);
    float y = m_state.target.y + m_state.radius
              * std::sin(m_state.phi) * std::cos(m_state.theta);
    float z = m_state.target.z + m_state.radius * std::cos(m_state.phi);

    m_position = { x, y, z };

    // Z is up
    glm::vec3 up = (std::abs(m_state.phi) < 0.05f || std::abs(m_state.phi - glm::pi<float>()) < 0.05f)
        ? glm::vec3(0, 1, 0)   // avoid gimbal lock at poles
        : glm::vec3(0, 0, 1);

    m_view = glm::lookAt(m_position, m_state.target, up);

    if (m_projMode == ProjectionMode::Perspective)
    {
        m_projection = glm::perspective(
            glm::radians(m_state.fov),
            m_aspect,
            m_state.nearZ,
            m_state.farZ);
    }
    else
    {
        float half = m_state.radius * 0.5f;
        m_projection = glm::ortho(
            -half * m_aspect,  half * m_aspect,
            -half,             half,
             m_state.nearZ,    m_state.farZ);
    }
}
