# My C OpenGL Voxel & Physics Sandbox (Beta 0.1)

A cross-platform 3D voxel builder and rigid-body physics sandbox written in pure C with OpenGL 3.3, GLFW, GLAD, cglm, and Nuklear.

## Features
- **Voxel Building:** Place (`E`) and break (`R`) Grass, Dirt, and Stone blocks (`1`/`2`/`3` or scroll wheel).
- **Rigid-Body Physics:** Spawn physics cubes (`G` or bottom bar), grab/carry/throw with Left-Click, stack cubes, and toggle gravity.
- **5-Slot Save Manager (`Loads`):** Save, load, and delete up to 5 world slots directly from the UI.
- **Live Sandbox Console (`</> Code`):** Run live commands (`gravity`, `spawn`, `explode`, `clear`).
- **Graphics:** 512x512 procedural texture atlas, directional sunlight, cast shadows, 2D crosshair, and 4x MSAA.

## Build From Source (Linux)
```bash
gcc src/main.c src/glad.c -Iinclude -lglfw -lGL -lm -ldl -o engine && ./engine
```
