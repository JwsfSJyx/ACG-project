#pragma once
#include "geometry/box.h"
#include "materials/material.h"
#include "lights/area_light.h"
#include <vector>
class Scene {
public:
    std::vector<Material> materials;
    std::vector<Box> boxes;
    std::vector<AreaLight> lights;
    bool intersect(const Ray& ray, double limit, Hit& hit) const;
};
