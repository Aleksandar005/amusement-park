# Amusement Park

A small 3D amusement park with animated rides, built in C++ with OpenGL 3.3, GLFW, GLAD and GLM.

## Build and run

Requires CMake 3.16+ and a C++11 compiler. All libraries are included in `external/`.

```
cmake -S . -B build
cmake --build build
./build/amusement_park
```

Or open the folder in CLion and run the `amusement_park` target.

## Controls

- `Esc` - quit