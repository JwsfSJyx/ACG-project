#include "path_tracer.h"
#include "materials/bsdf.h"
#include "lights/environment.h"
#include "lights/direct_lighting.h"

Vec3 trace(const Scene& scene, Ray ray, Sampler& sampler) {
    Vec3 radiance{}, throughput{1,1,1};
    bool previousSpecular=true;
    for(int depth=0;depth<10;++depth) {
        Hit hit{};
        if(!scene.intersect(ray,1e30,hit)) {
            radiance=radiance+throughput*sky(ray.direction);
            break;
        }
        const auto& material=scene.materials[hit.material];
        if(previousSpecular) radiance=radiance+throughput*material.emission;
        if(dot(material.emission,material.emission)>0) break;
        Vec3 normal=dot(hit.normal,ray.direction)<0?hit.normal:-hit.normal;
        Vec3 origin=hit.position+normal*1e-4;
        if(material.type==MaterialType::Diffuse) {
            radiance=radiance+sampleDirectLighting(scene,origin,normal,material,throughput,sampler);
        }
        const auto sample=sampleBsdf(material,ray,hit,sampler);
        ray=sample.ray;
        throughput=throughput*sample.weight;
        previousSpecular=sample.delta;
        if(depth>=3) {
            double survival=std::clamp(std::max({throughput.x,throughput.y,throughput.z}),0.05,0.95);
            if(sampler.next()>survival) break;
            throughput=throughput/survival;
        }
    }
    return radiance;
}
