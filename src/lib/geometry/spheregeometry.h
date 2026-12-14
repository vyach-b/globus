#pragma once
#include <vector>
#include "vertex.h"

struct SphereGeometry {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};
