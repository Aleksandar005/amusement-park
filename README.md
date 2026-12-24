# Amusement Park

A 3D amusement park carousel with day and night lighting, built in C++ with OpenGL 3.3.
Second homework for the Computer Graphics course (RAF, 2026/27).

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

## What is implemented

- **Transformations:** model, view and projection matrices. The carousel is a hierarchy: base, spinning part, horses that also move up and down.
- **Camera:** orbits around the scene, zooms, moves freely and glides to the prepared views.
- **Textures and models:** repeated textures with mipmaps, horse model loaded from an OBJ file.
- **Lighting:** Phong model (ambient, diffuse, specular) with the sun or moon, 8 lamps that spin with the carousel, 4 street lamps and 4 colored spotlights.
- **Surroundings:** fence, benches, street lamps and spotlights, built from transformed cubes.

## What is not mine

- Horse model and its texture: [3moji 3D Library](https://3moji.org) by Jeremy Edelblut, [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Converted to OBJ, pole removed, scaled, rotated and recolored.
- Grass, wood, roof and pillar textures: generated with a script written by Claude (AI).
- Libraries, taken from the course exercises: GLFW, GLAD, GLM (exercise 7), stb_image and tinyobjloader (exercise 9).
- Shaders, textures and lighting follow the approach from exercises 7-10.