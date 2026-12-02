#pragma once
#include "scene/scene.h"
#include <filesystem>
struct RenderSettings { int width=640, height=360, samples=32, threads=0; };
void render(const Scene& scene, const RenderSettings& settings, const std::filesystem::path& output);
