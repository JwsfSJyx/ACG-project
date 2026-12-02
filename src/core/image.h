#pragma once
#include "math.h"
#include <filesystem>
#include <vector>
void writeImage(const std::filesystem::path&,int width,int height,const std::vector<Vec3>&);
