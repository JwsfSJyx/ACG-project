#pragma once
#include "material.h"
#include "core/sampler.h"
#include "geometry/box.h"
struct BsdfSample {
    Ray ray;
    Vec3 weight;
    bool delta;
};
// Weight includes BSDF*cos/pdf, or the discrete-event equivalent for delta lobes.
BsdfSample sampleBsdf(const Material&, const Ray&, const Hit&, Sampler&);
