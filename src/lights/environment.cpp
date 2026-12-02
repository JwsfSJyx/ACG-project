#include "environment.h"
Vec3 sky(Vec3 direction) {
    double t=std::clamp(direction.y*0.5+0.5,0.0,1.0);
    return Vec3{0.35,0.42,0.50}*(1-t)+Vec3{0.75,0.87,1.0}*t;
}
