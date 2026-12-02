#include "scene.h"
#include <limits>

bool Scene::intersect(const Ray& ray, double limit, Hit& hit) const {
    bool found=false;
    for(const auto& box:boxes) {
        double near=-std::numeric_limits<double>::infinity();
        double far=limit;
        Vec3 nearNormal{}, farNormal{};
        bool valid=true;
        for(int axis=0;axis<3;++axis) {
            double origin=component(ray.origin,axis), direction=component(ray.direction,axis);
            double lower=component(box.minimum,axis), upper=component(box.maximum,axis);
            if(std::abs(direction)<1e-12) {
                if(origin<lower || origin>upper) { valid=false; break; }
                continue;
            }
            double a=(lower-origin)/direction, b=(upper-origin)/direction;
            Vec3 n{};
            if(axis==0) n.x=-1;
            if(axis==1) n.y=-1;
            if(axis==2) n.z=-1;
            Vec3 m=-n;
            if(a>b) { std::swap(a,b); std::swap(n,m); }
            if(a>near) { near=a; nearNormal=n; }
            if(b<far) { far=b; farNormal=m; }
            if(near>far) { valid=false; break; }
        }
        double distance=near>1e-5?near:far;
        Vec3 normal=near>1e-5?nearNormal:farNormal;
        if(valid && distance>1e-5 && distance<limit) {
            limit=distance;
            hit={distance,ray.origin+ray.direction*distance,normal,box.material};
            found=true;
        }
    }
    return found;
}

