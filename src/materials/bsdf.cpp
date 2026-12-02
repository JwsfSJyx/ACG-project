#include "bsdf.h"
BsdfSample sampleBsdf(const Material& material, const Ray& incoming, const Hit& hit, Sampler& sampler) {
    Ray ray=incoming;
    Vec3 weight{1,1,1};
    bool delta=false;
    Vec3 normal=dot(hit.normal,ray.direction)<0?hit.normal:-hit.normal;
    Vec3 origin=hit.position+normal*1e-4;
    if(material.type==MaterialType::Glass) {
        bool entering=dot(hit.normal,ray.direction)<0;
        double eta=entering?1.0/1.5:1.5;
        double cosine=std::min(1.0,dot(-ray.direction,normal));
        double sineSquared=eta*eta*(1-cosine*cosine);
        double fresnel=0.04+0.96*std::pow(1-cosine,5);
        if(sineSquared>1 || sampler.next()<fresnel) {
            ray={origin,ray.direction-normal*(2*dot(ray.direction,normal))};
        } else {
            Vec3 direction=(ray.direction+normal*cosine)*eta-normal*std::sqrt(1-sineSquared);
            ray={hit.position-normal*1e-4,normalize(direction)};
            weight=material.color*(eta*eta);
        }
        delta=true;
    } else if(material.type==MaterialType::Mirror) {
        ray={origin,ray.direction-normal*(2*dot(ray.direction,normal))};
        weight=material.color;
        delta=true;
    } else {
        ray={origin,sampler.cosineHemisphere(normal)};
        weight=material.color;
    }
    return {ray,weight,delta};
}
