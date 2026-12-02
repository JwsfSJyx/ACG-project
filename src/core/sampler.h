#pragma once
#include "core/math.h"
#include <random>
class Sampler {
    std::mt19937 engine;
    std::uniform_real_distribution<double> distribution{0,1};
public:
    explicit Sampler(uint32_t seed):engine(seed) {}
    double next() { return distribution(engine); }
    Vec3 cosineHemisphere(Vec3 normal) {
        double radius=std::sqrt(next()), angle=2*pi*next();
        Vec3 tangent=normalize(cross(std::abs(normal.x)>0.9?Vec3{0,1,0}:Vec3{1,0,0},normal));
        return tangent*(radius*std::cos(angle))+cross(normal,tangent)*(radius*std::sin(angle))
            +normal*std::sqrt(std::max(0.0,1-radius*radius));
    }
};
