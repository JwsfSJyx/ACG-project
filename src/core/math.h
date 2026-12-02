#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

constexpr double pi = 3.14159265358979323846;
struct Vec3 {
    double x = 0, y = 0, z = 0;
    Vec3 operator+(Vec3 b) const { return {x+b.x,y+b.y,z+b.z}; }
    Vec3 operator-(Vec3 b) const { return {x-b.x,y-b.y,z-b.z}; }
    Vec3 operator-() const { return {-x,-y,-z}; }
    Vec3 operator*(double s) const { return {x*s,y*s,z*s}; }
    Vec3 operator*(Vec3 b) const { return {x*b.x,y*b.y,z*b.z}; }
    Vec3 operator/(double s) const { return *this*(1/s); }
};
inline double dot(Vec3 a, Vec3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }
inline Vec3 normalize(Vec3 v) { return v/std::sqrt(dot(v,v)); }
inline double component(Vec3 v, int axis) { return axis==0?v.x:(axis==1?v.y:v.z); }
