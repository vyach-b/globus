#include "markergenerator.h"
#include <cmath>

namespace MarkerGenerator {
namespace {
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
}

MarkerGeometry generate(const std::vector<std::pair<float, float>>& latLon, float radius) {
    MarkerGeometry geo;
    geo.positions.reserve(latLon.size());
    for (const auto& [latDeg, lonDeg] : latLon) {
        const float lat = latDeg * kDegToRad;
        const float lon = lonDeg * kDegToRad;
        geo.positions.push_back(Vec3{
            radius * std::cos(lat) * std::cos(lon),
            radius * std::sin(lat),
            radius * std::cos(lat) * std::sin(lon)
        });
    }
    return geo;
}
}
