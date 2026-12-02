```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j 8
./build/metro-renderer.exe --width 640 --height 360 --samples 64 --output output/station.ppm
```
The output format is binary PPM. PPM contains display-ready, Reinhard-tone-mapped sRGB pixels. Pillow can convert it to PNG:

```powershell
python -c "from PIL import Image; Image.open('output/station.ppm').save('output/station.png')"
```
