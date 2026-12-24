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
- Arrows or left mouse drag - rotate the camera
- Mouse wheel - zoom
- `W` `A` `S` `D` - move, `Q` / `E` - down / up
- `1` `2` `3` `4` - prepared camera views
- `N` - day / night (street lamps turn on at night)
- `L` - carousel lamps
- `R` - spotlights

## Credits

- Carousel horse: [3moji 3D Library](https://3moji.org) by Jeremy Edelblut, [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Converted to OBJ, pole removed, scaled, rotated and recolored.
- Libraries: GLFW, GLAD, GLM, stb_image, tinyobjloader