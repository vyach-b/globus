#include "orbitgenerator.h"
#include <cmath>
#include <cstddef>

namespace OrbitGenerator {
namespace { constexpr float kPi = 3.14159265358979323846f; }

LineGeometry generate(float radius, int segments) {
    LineGeometry geo;
    geo.points.reserve(static_cast<std::size_t>(segments + 1));
    for (int i = 0; i <= segments; ++i) {
        const float theta = 2.0f * kPi * static_cast<float>(i) / segments;
        geo.points.push_back(Vec3{ radius * std::cos(theta), 0.0f, radius * std::sin(theta) });
    }
    return geo;
}
}
