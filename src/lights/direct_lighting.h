#pragma once
#include "scene/scene.h"
#include "core/sampler.h"
Vec3 sampleDirectLighting(const Scene&, Vec3 origin, Vec3 normal, const Material&, Vec3 throughput, Sampler&);
