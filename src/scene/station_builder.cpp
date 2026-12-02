#include "station_builder.h"

Scene makeStation() {
    Scene s;
    auto material=[&](Vec3 color, MaterialType type=MaterialType::Diffuse, Vec3 emission=Vec3{}) {
        s.materials.push_back({color,emission,type});
        return static_cast<int>(s.materials.size()-1);
    };
    int wall=material({0.69,0.70,0.68}), floor=material({0.48,0.49,0.46});
    int dark=material({0.045,0.06,0.075}), metal=material({0.72,0.75,0.78},MaterialType::Mirror);
    int purple=material({0.24,0.08,0.38}), yellow=material({0.86,0.57,0.08});
    int blue=material({0.045,0.16,0.28}), white=material({0.8,0.85,0.88});
    int lamp=material({1,1,1},MaterialType::Diffuse,{13,12.2,10.6});
    int glass=material({0.995,0.998,1.0},MaterialType::Glass);
    auto box=[&](Vec3 a,Vec3 b,int m) { s.boxes.push_back({a,b,m}); };
    constexpr double platformEnd=16.8;
    constexpr double corridorFront=16.8;
    constexpr double corridorBack=21.6;
    box({-4,-0.2,-2},{4,0,corridorBack},floor);
    box({-4,3.6,-2},{4,3.8,corridorBack},wall);
    box({3.9,0,-2},{4.1,3.6,corridorFront},wall);
    // Fixed glass continues the screen-door line to the perpendicular return.
    box({-3.90,0,platformEnd},{-3.70,0.22,corridorBack},white);
    box({-3.90,3.05,platformEnd},{-3.70,3.6,corridorBack},white);
    for(double z=platformEnd;z<corridorBack-0.01;z+=1.2) {
        box({-3.86,0.22,z},{-3.78,3.05,z+0.06},metal);
        box({-3.83,0.24,z+0.06},{-3.81,3.03,z+1.2},glass);
    }
    // Unlit track-side enclosure behind the longitudinal glass.
    box({-8,-0.3,platformEnd},{-3.9,0,corridorBack+0.3},dark);
    box({-8,3.5,platformEnd},{-3.9,3.7,corridorBack+0.3},dark);
    box({-8,0,platformEnd},{-7.8,3.5,corridorBack+0.3},dark);
    box({-8,0,platformEnd-0.2},{-3.9,3.5,platformEnd},dark);
    box({-4.1,0,-2},{-3.9,3.6,platformEnd},dark);
    // The exit passage turns toward +Z after the transverse connection.
    box({0,-0.2,corridorBack},{4,0,30},floor);
    box({0,3.6,corridorBack},{4,3.8,27},wall);
    box({-0.1,0,corridorBack},{0,3.6,27},wall);
    box({3.9,0,corridorFront},{4.1,3.6,27},wall);
    for(double z=0;z<platformEnd-0.01;z+=2.4) {
        box({-3.82,0,z},{-3.70,2.65,z+0.10},metal);
        box({-3.90,0.08,z+0.12},{-3.84,2.5,z+2.28},dark);
        box({-3.82,2.65,z},{-3.65,2.96,z+2.4},white);
        box({-3.64,2.70,z},{-3.62,2.77,z+2.4},purple);
        box({-3.65,1.0,z+0.3},{-3.60,1.04,z+2.0},metal);
    }
    // Perpendicular glass return forms an L with the screen-door extension.
    constexpr double glassRight=-0.6;
    box({-3.90,0,corridorBack},{glassRight,0.22,corridorBack+0.15},white);
    box({-3.90,3.05,corridorBack},{glassRight,3.6,corridorBack+0.15},white);
    for(double x=-3.84;x<glassRight;x+=1.1) {
        double end=std::min(x+1.1,glassRight);
        box({x,0.22,corridorBack},{x+0.06,3.05,corridorBack+0.08},metal);
        box({x+0.06,0.24,corridorBack+0.02},{end,3.03,corridorBack+0.04},glass);
    }
    box({glassRight,0,corridorBack},{0,3.6,corridorBack+0.2},wall);
    box({-8,-0.2,corridorBack+0.16},{glassRight,0,31},dark);
    box({-8,3.5,corridorBack+0.16},{glassRight,3.7,31},dark);
    box({-8,0,corridorBack+0.16},{-7.8,3.5,31},dark);
    box({glassRight,0,corridorBack+0.2},{glassRight+0.2,3.5,31},dark);
    box({-8,0,30.8},{glassRight+0.2,3.5,31},dark);
    // A framed end door and handle distinguish it from passenger sliding doors.
    box({-2.86,0.22,corridorBack-0.03},{-2.80,3.05,corridorBack},metal);
    box({-2.70,1.0,corridorBack-0.08},{-2.65,1.35,corridorBack},metal);
    // Daylight is admitted only beyond the gates, along the aligned exit leg.
    box({0,-0.2,27},{8,0,34},floor);
    for(double z=1;z<platformEnd;z+=3.5) {
        box({-2.8,3.48,z},{-1.4,3.52,z+0.24},lamp);
        s.lights.push_back({{-2.1,3.479,z+0.12},{1.4,0,0},{0,0,0.24},{0,-1,0},{13,12.2,10.6}});
        box({1.4,3.48,z},{2.8,3.52,z+0.24},lamp);
        s.lights.push_back({{2.1,3.479,z+0.12},{1.4,0,0},{0,0,0.24},{0,-1,0},{13,12.2,10.6}});
    }
    for(double z=0;z<corridorBack;z+=1.2) box({-3.4,0.002,z},{3.85,0.008,z+0.018},dark);
    box({-3.15,0.01,-2},{-3.04,0.018,platformEnd},yellow);
    for(double z=7;z<13;z+=1.05) {
        box({2.6,0.48,z},{3.48,0.60,z+0.88},purple);
        box({3.42,0.60,z},{3.56,1.45,z+0.88},purple);
        box({2.85,0,z+0.35},{3.02,0.48,z+0.53},metal);
    }
    // Hanging wayfinding sign and simple luminous direction bars.
    box({-0.8,2.65,7},{1.7,3.12,7.12},blue);
    for(double x=-0.55;x<1.5;x+=0.4) box({x,2.82,6.98},{x+0.22,2.95,7},lamp);
    // Gates occupy the separate exit leg, matching the reference floor plan.
    for(double x=0.3;x<3.9;x+=1.1) {
        box({x,0,24},{x+0.32,1.05,26},metal);
        box({x+0.04,1.05,24.1},{x+0.28,1.09,24.55},dark);
    }
    return s;
}
