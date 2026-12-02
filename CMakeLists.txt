cmake_minimum_required(VERSION 3.20)
project(metro_renderer LANGUAGES CXX)
find_package(Threads REQUIRED)
add_executable(metro-renderer
    src/main.cpp
    src/scene/scene.cpp
    src/scene/station_builder.cpp
    src/rendering/renderer.cpp
    src/camera/camera.cpp
    src/core/image.cpp
    src/materials/bsdf.cpp
    src/lights/environment.cpp
    src/lights/direct_lighting.cpp
    src/integrators/path_tracer.cpp
)
target_compile_features(metro-renderer PRIVATE cxx_std_17)
target_include_directories(metro-renderer PRIVATE src)
target_link_libraries(metro-renderer PRIVATE Threads::Threads)
if(MSVC)
  target_compile_options(metro-renderer PRIVATE /W4 /O2)
else()
  target_compile_options(metro-renderer PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(MINGW)
  target_link_options(metro-renderer PRIVATE -static -static-libgcc -static-libstdc++)
endif()
