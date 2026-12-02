#include "rendering/renderer.h"
#include "scene/station_builder.h"
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc,char** argv) {
    try {
        RenderSettings settings;
        std::filesystem::path output="output/station.ppm";
        for(int i=1;i<argc;++i) {
            std::string argument=argv[i];
            if(argument=="--help") {
                std::cout<<"metro-renderer [--width N] [--height N] [--samples N] [--threads N] [--output FILE.ppm]\n";
                return 0;
            }
            if(i+1>=argc) throw std::runtime_error("Missing value for "+argument);
            std::string value=argv[++i];
            if(argument=="--output") { output=value; continue; }
            size_t consumed=0;
            int number=std::stoi(value,&consumed);
            if(consumed!=value.size() || number<=0) throw std::runtime_error("Expected positive integer for "+argument);
            if(argument=="--width") settings.width=number;
            else if(argument=="--height") settings.height=number;
            else if(argument=="--samples") settings.samples=number;
            else if(argument=="--threads") settings.threads=number;
            else throw std::runtime_error("Unknown option: "+argument);
        }
        render(makeStation(),settings,output);
    } catch(const std::exception& error) {
        std::cerr<<"Error: "<<error.what()<<'\n';
        return 1;
    }
}
