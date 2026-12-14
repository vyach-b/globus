#include "camera.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
}

Mat4 Camera::viewMatrix() const {
    const float yawRad = m_yaw * kDegToRad;
    const float pitchRad = m_pitch * kDegToRad;
    const Vec3 eye{
        m_distance * std::cos(pitchRad) * std::sin(yawRad),
        m_distance * std::sin(pitchRad),
        m_distance * std::cos(pitchRad) * std::cos(yawRad)
    };
    return lookAt(eye, Vec3{0,0,0}, Vec3{0,1,0});
}

Mat4 Camera::projectionMatrix(float aspect) const {
    return perspective(m_fovDeg * kDegToRad, aspect, m_near, m_far);
}

void Camera::orbit(float dx, float dy) {
    m_yaw += dx * 0.4f;
    m_pitch = std::clamp(m_pitch + dy * 0.4f, -89.0f, 89.0f);
}

void Camera::zoom(float delta) {
    if (delta > 0) m_distance *= 0.9f;
    else if (delta < 0) m_distance *= 1.1f;
    m_distance = std::clamp(m_distance, 1.5f, 20.0f);
}
