# Rizen

One of my first 3D engines, written in C++ in 2021 and based on [Learn OpenGL](https://learnopengl.com).
A small world with sheep, shadows, generated terrain and a day and night cycle.

<img src="images/day.gif" height="290" alt="Day and night cycle"> <img src="images/terrain.gif" height="290" alt="Walking on hills and changing the terrain">
<img src="images/shadows.gif" height="290" alt="Shadow map resolution"> <img src="images/wireframe.gif" height="290" alt="Wireframe">

## Run

On macOS, with [Homebrew](https://brew.sh):

```bash
brew install cmake sdl2 glew glm
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release && make && cd ..
./build/app
```

## Controls (QWERTY)

- `W` `A` `S` `D`: move
- Left and right arrows: turn
- Mouse scroll: zoom, or turn the camera when scrolling sideways
- `G`: generate a new world
- `P`: wireframe
- `Escape`: quit

## Dependencies (downloaded by the build)

- [entt](https://github.com/skypjack/entt), entity component system
- [Dear ImGui](https://github.com/ocornut/imgui), interface
- [stb_image](https://github.com/nothings/stb), image loading
