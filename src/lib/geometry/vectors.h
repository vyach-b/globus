#pragma once
#include <array>
#include <cmath>
#include <numeric>

using Vec2 = std::array<float, 2>;
using Vec3 = std::array<float, 3>;

inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3{a[0]+b[0], a[1]+b[1], a[2]+b[2]}; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3{a[0]-b[0], a[1]-b[1], a[2]-b[2]}; }
inline Vec3 operator*(const Vec3& v, float s) { return Vec3{v[0]*s, v[1]*s, v[2]*s}; }
inline Vec3 operator*(float s, const Vec3& v) { return v * s; }

inline float dot(const Vec3& a, const Vec3& b) {
    return std::inner_product(a.begin(), a.end(), b.begin(), 0.0f);
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3{
        a[1]*b[2] - a[2]*b[1],
        a[2]*b[0] - a[0]*b[2],
        a[0]*b[1] - a[1]*b[0]
    };
}

inline float length(const Vec3& v) { return std::sqrt(dot(v, v)); }

inline Vec3 normalize(const Vec3& v) {
    const float len = length(v);
    return len > 1e-8f ? v * (1.0f / len) : Vec3{0.0f, 0.0f, 0.0f};
}
