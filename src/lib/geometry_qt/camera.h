#pragma once
#include "matrices.h"

class Camera {
public:
    Mat4 viewMatrix() const;
    Mat4 projectionMatrix(float aspect) const;
    void orbit(float dx, float dy);
    void zoom(float delta);
private:
    float m_yaw = 0.0f, m_pitch = 0.0f, m_distance = 4.0f;
    float m_fovDeg = 45.0f, m_near = 0.1f, m_far = 100.0f;
};
