#include "spheregenerator.h"
#include <cmath>
#include <cstddef>

namespace SphereGenerator {
namespace { constexpr float kPi = 3.14159265358979323846f; }

SphereGeometry generate(float radius, int stacks, int slices) {
    SphereGeometry geo;
    geo.vertices.reserve(static_cast<std::size_t>((stacks + 1) * (slices + 1)));
    geo.indices.reserve(static_cast<std::size_t>(stacks * slices * 6));

    for (int i = 0; i <= stacks; ++i) {
        const float phi    = kPi * static_cast<float>(i) / stacks;
        const float sinPhi = std::sin(phi);
        const float cosPhi = std::cos(phi);
        const float v      = static_cast<float>(i) / stacks;

        for (int j = 0; j <= slices; ++j) {
            const float theta    = 1.5f * kPi - 2.0f * kPi * static_cast<float>(j) / slices;
            const float sinTheta = std::sin(theta);
            const float cosTheta = std::cos(theta);
            const float u        = static_cast<float>(j) / slices;

            const Vec3 n{ sinPhi * cosTheta, cosPhi, sinPhi * sinTheta };

            geo.vertices.push_back(Vertex{
                Vec3{ n[0] * radius, n[1] * radius, n[2] * radius },
                n,
                Vec2{ u, 1.0f - v }
            });
        }
    }

    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            const unsigned int a = static_cast<unsigned int>(i * (slices + 1) + j);
            const unsigned int b = a + static_cast<unsigned int>(slices + 1);
            geo.indices.push_back(a); geo.indices.push_back(b); geo.indices.push_back(a + 1);
            geo.indices.push_back(a + 1); geo.indices.push_back(b); geo.indices.push_back(b + 1);
        }
    }
    return geo;
}
}
