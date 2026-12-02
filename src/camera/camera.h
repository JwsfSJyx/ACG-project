#pragma once
#include "core/ray.h"
struct Camera {
    Vec3 position, forward, right, up;
    double scale, aspect;
    Camera(int width,int height);
    Ray generateRay(double pixelX,double pixelY,int width,int height) const;
};
