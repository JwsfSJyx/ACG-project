#pragma once
#include "scene/scene.h"
#include "core/sampler.h"
Vec3 trace(const Scene& scene, Ray ray, Sampler& sampler);
