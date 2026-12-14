#pragma once
#include <array>
#include <cstddef>
#include <cmath>
#include "vectors.h"

using Mat3 = std::array<float, 9>;
using Mat4 = std::array<float, 16>;

constexpr std::size_t idx4(int row, int col) { return static_cast<std::size_t>(col * 4 + row); }
constexpr std::size_t idx3(int row, int col) { return static_cast<std::size_t>(col * 3 + row); }

inline Mat4 identity4() {
    return Mat4{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
}

inline Mat4 perspective(float fovYRad, float aspect, float nearP, float farP) {
    Mat4 r{};
    const float f = 1.0f / std::tan(fovYRad * 0.5f);
    r[idx4(0,0)] = f / aspect;
    r[idx4(1,1)] = f;
    r[idx4(2,2)] = (farP + nearP) / (nearP - farP);
    r[idx4(2,3)] = (2.0f * farP * nearP) / (nearP - farP);
    r[idx4(3,2)] = -1.0f;
    return r;
}

inline Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
    const Vec3 f = normalize(center - eye);
    const Vec3 s = normalize(cross(f, up));
    const Vec3 u = cross(s, f);
    Mat4 r = identity4();
    r[idx4(0,0)] =  s[0]; r[idx4(0,1)] =  s[1]; r[idx4(0,2)] =  s[2]; r[idx4(0,3)] = -dot(s, eye);
    r[idx4(1,0)] =  u[0]; r[idx4(1,1)] =  u[1]; r[idx4(1,2)] =  u[2]; r[idx4(1,3)] = -dot(u, eye);
    r[idx4(2,0)] = -f[0]; r[idx4(2,1)] = -f[1]; r[idx4(2,2)] = -f[2]; r[idx4(2,3)] =  dot(f, eye);
    return r;
}

inline Mat4 rotation(float angleRad, const Vec3& axis) {
    const Vec3 a = normalize(axis);
    const float c = std::cos(angleRad);
    const float s = std::sin(angleRad);
    const float t = 1.0f - c;
    Mat4 r = identity4();
    r[idx4(0,0)] = t*a[0]*a[0] + c;      r[idx4(0,1)] = t*a[0]*a[1] - s*a[2]; r[idx4(0,2)] = t*a[0]*a[2] + s*a[1];
    r[idx4(1,0)] = t*a[0]*a[1] + s*a[2]; r[idx4(1,1)] = t*a[1]*a[1] + c;      r[idx4(1,2)] = t*a[1]*a[2] - s*a[0];
    r[idx4(2,0)] = t*a[0]*a[2] - s*a[1]; r[idx4(2,1)] = t*a[1]*a[2] + s*a[0]; r[idx4(2,2)] = t*a[2]*a[2] + c;
    return r;
}

inline Mat4 multiply(const Mat4& A, const Mat4& B) {
    Mat4 r{};
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) sum += A[idx4(row, k)] * B[idx4(k, col)];
            r[idx4(row, col)] = sum;
        }
    }
    return r;
}

inline Mat3 normalMatrix(const Mat4& model) {
    const float a = model[idx4(0,0)], b = model[idx4(0,1)], c = model[idx4(0,2)];
    const float d = model[idx4(1,0)], e = model[idx4(1,1)], f = model[idx4(1,2)];
    const float g = model[idx4(2,0)], h = model[idx4(2,1)], i = model[idx4(2,2)];
    const float det = a*(e*i - f*h) - b*(d*i - f*g) + c*(d*h - e*g);
    if (std::abs(det) < 1e-8f) return Mat3{1,0,0, 0,1,0, 0,0,1};
    const float inv = 1.0f / det;
    return Mat3{
        (e*i - f*h) * inv, (c*h - b*i) * inv, (b*f - c*e) * inv,
        (f*g - d*i) * inv, (a*i - c*g) * inv, (c*d - a*f) * inv,
        (d*h - e*g) * inv, (b*g - a*h) * inv, (a*e - b*d) * inv
    };
}
