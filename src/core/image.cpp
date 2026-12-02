#include "image.h"
#include <fstream>
#include <stdexcept>
namespace {
unsigned char encode(double value) {
    value=std::max(0.0,value);
    value=value/(1+value);
    value=value<=0.0031308?12.92*value:1.055*std::pow(value,1/2.4)-0.055;
    return static_cast<unsigned char>(255*std::clamp(value,0.0,1.0)+0.5);
}
}
void writeImage(const std::filesystem::path& output,int width,int height,const std::vector<Vec3>& pixels) {
    if(output.has_parent_path()) std::filesystem::create_directories(output.parent_path());
    std::ofstream file(output,std::ios::binary);
    if(!file) throw std::runtime_error("Cannot open output: "+output.string());
    file<<"P6\n"<<width<<' '<<height<<"\n255\n";
    for(auto pixel:pixels) {
        unsigned char rgb[]{encode(pixel.x),encode(pixel.y),encode(pixel.z)};
        file.write(reinterpret_cast<const char*>(rgb),3);
    }
    file.close();
    if(!file) throw std::runtime_error("Failed writing output");
}
