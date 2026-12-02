#include "renderer.h"
#include "camera/camera.h"
#include "integrators/path_tracer.h"
#include "core/image.h"
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

void render(const Scene& scene, const RenderSettings& settings, const std::filesystem::path& output) {
    auto start=std::chrono::steady_clock::now();
    std::vector<Vec3> pixels(static_cast<size_t>(settings.width)*settings.height);
    std::atomic<int> nextRow{0};
    int count=settings.threads>0?settings.threads:static_cast<int>(std::thread::hardware_concurrency());
    count=std::max(1,std::min(count,settings.height));
    Camera camera(settings.width,settings.height);
    std::vector<std::thread> workers;
    for(int worker=0;worker<count;++worker) workers.emplace_back([&] {
        for(int y;(y=nextRow.fetch_add(1))<settings.height;) {
            for(int x=0;x<settings.width;++x) {
                // Pixel seeds keep results independent of worker scheduling.
                Sampler sampler(static_cast<uint32_t>(y*settings.width+x)^0x9e3779b9u);
                Vec3 sum{};
                for(int sample=0;sample<settings.samples;++sample) {
                    double pixelX=x+sampler.next();
                    double pixelY=y+sampler.next();
                    sum=sum+trace(scene,camera.generateRay(pixelX,pixelY,settings.width,settings.height),sampler);
                }
                pixels[static_cast<size_t>(y)*settings.width+x]=sum/settings.samples;
            }
        }
    });
    for(auto& worker:workers) worker.join();
    writeImage(output,settings.width,settings.height,pixels);
    double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"Rendered "<<settings.width<<'x'<<settings.height<<" at "<<settings.samples
             <<" spp with "<<count<<" threads in "<<seconds<<" seconds\n"<<output.string()<<'\n';
}
