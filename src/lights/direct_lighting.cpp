#include "direct_lighting.h"
Vec3 sampleDirectLighting(const Scene& scene, Vec3 origin, Vec3 normal, const Material& material, Vec3 throughput, Sampler& sampler) {
    // Sample one emitter uniformly, then one point on its surface.
    if(!scene.lights.empty()) {
        size_t index=std::min(static_cast<size_t>(sampler.next()*scene.lights.size()),scene.lights.size()-1);
        const auto& light=scene.lights[index];
        Vec3 target=light.center+light.edgeU*(sampler.next()-0.5)+light.edgeV*(sampler.next()-0.5);
        Vec3 offset=target-origin;
        double distanceSquared=dot(offset,offset), distance=std::sqrt(distanceSquared);
        Vec3 direction=offset/distance;
        double cosine=std::max(0.0,dot(normal,direction));
        double lightCosine=std::max(0.0,dot(light.normal,-direction));
        Hit blocker{};
        if(cosine>0 && lightCosine>0 && !scene.intersect({origin,direction},distance-1e-4,blocker)) {
            double area=std::sqrt(dot(cross(light.edgeU,light.edgeV),cross(light.edgeU,light.edgeV)));
            double weight=cosine*lightCosine*area*scene.lights.size()/(pi*distanceSquared);
            return throughput*material.color*light.emission*weight;
        }
    }
    return {};
}
