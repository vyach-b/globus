#pragma once
#include <vector>
#include <utility>
#include "markergeometry.h"

namespace MarkerGenerator {
MarkerGeometry generate(const std::vector<std::pair<float, float>>& latLon, float radius);
}
