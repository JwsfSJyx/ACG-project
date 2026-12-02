# Metro Renderer

A C++17 CPU path tracer for the ACG metro-station project. This directory is the standalone project root. Run the commands below from this directory. No absolute source or asset paths are embedded in the program.

## Build on Windows

With CMake and MinGW G++ installed:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j 8
./build/metro-renderer.exe --width 640 --height 360 --samples 64 --output output/station.ppm
```

MinGW runtime libraries are linked statically. Visual Studio can use its default CMake generator in a separate build directory and build with `--config Release`. Linux can use the default generator with `-DCMAKE_BUILD_TYPE=Release`; these additional platforms have not yet been verified.

The executable accepts `--width`, `--height`, `--samples`, `--threads`, and `--output`. All numeric arguments must be positive. Without `--threads`, it uses the hardware thread count. Relative output paths resolve from the working directory. The output format is binary PPM regardless of the filename extension. PPM contains display-ready, Reinhard-tone-mapped sRGB pixels. Pillow can convert it to PNG:

```powershell
python -c "from PIL import Image; Image.open('output/station.ppm').save('output/station.png')"
```

Pillow is optional and is not a renderer build dependency.

## Current implementation

- Box intersection with entry/exit normals and parallel-ray handling.
- Diffuse cosine-weighted path sampling, perfect mirror reflection, smooth dielectric reflection/refraction (IOR 1.5), and up to ten bounces.
- Explicit rectangular emitter sampling with shadow rays. Emission reached through diffuse sampling is omitted to avoid counting the same emitter contribution twice. This is next-event estimation, without MIS.
- Russian Roulette after the initial bounces, with survival compensation.
- Jittered pixel sampling, deterministic per-pixel seeds, and multithreaded row scheduling.
- Linear floating-point pixel accumulation followed by tone mapping and sRGB conversion.
- Procedural station blockout with platform edge, door-frame modules, benches, ceiling emitters, hanging sign placeholders, and fare gates.
- A simple analytic sky at the open far end. This is a development environment, not HDR image-based lighting.

The sign blocks and opaque platform-door panels are geometry placeholders. A transverse connection runs perpendicular to the platform doors at the platform end. Fixed glazing first extends the screen-door line, then turns 90 degrees across the platform end before meeting a short solid wall. This L-shaped assembly follows the supplied photo reference, adapted to an enclosed dark underground tunnel. The exit leg occupies the right portion of the platform width, with its outer wall aligned to the platform right wall; daylight enters beyond the gates. The default camera looks along the platform. Corridor glazing uses smooth dielectric transmission. The scene currently has no text textures or detailed exterior plaza. Direct emitter shadow queries still treat glass as an occluder; transmission is currently handled by continued path tracing.

## Source layout

| Location | Responsibility |
| --- | --- |
| `src/main.cpp` | CLI parsing and scene/render entry points |
| `src/core/math.h`, `ray.h`, `sampler.h` | Vector math, ray representation, random sampling |
| `src/core/image.cpp` | Tone mapping, sRGB encoding, PPM output |
| `src/camera/camera.cpp` | Camera frame and primary ray generation |
| `src/geometry/box.h` | Current box primitives and hit records |
| `src/scene/scene.cpp` | Scene intersection queries |
| `src/scene/station_builder.cpp` | Station geometry, materials, and lights |
| `src/materials/material.h`, `bsdf.cpp` | Material parameters and sampled scattering events |
| `src/lights/area_light.h`, `direct_lighting.cpp` | Rectangular light representation and direct-light estimation |
| `src/lights/environment.cpp` | Current analytic sky |
| `src/integrators/path_tracer.cpp` | Path state, emission, direct lighting, BSDF continuation, Russian Roulette |
| `src/rendering/renderer.cpp` | Worker scheduling and per-pixel averaging |

`BsdfSample::weight` includes the BSDF*cos/pdf factor (or discrete delta-event equivalent). The direct-light estimator currently supports Lambertian surfaces. Explicit BSDF evaluation and PDF queries will be added together with Principled/MIS. Triangle meshes and SAH BVH will extend geometry/scene intersection; texture mapping will supply material parameters; camera sampling will gain lens and time dimensions. These features are pending. This refactor preserves the initial renderer's lighting limitations and depth cap.

The refactor was checked with a deterministic 160x90, 16-spp render. The pre-refactor image and rebuilt two-thread and four-thread outputs had identical SHA-256 hashes.

No external renderer is used. The implementation follows the project's design discussion and the ray-tracing concepts studied in lab2. No lab2 source files or LongMarch dependencies have been copied into this initial version.
