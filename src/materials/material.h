#pragma once
#include "core/math.h"
enum class MaterialType { Diffuse, Mirror, Glass };
struct Material {
    Vec3 color{0.7,0.7,0.7};
    Vec3 emission{};
    MaterialType type=MaterialType::Diffuse;
};
