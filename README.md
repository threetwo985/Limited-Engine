# My C OpenGL Voxel & Physics Sandbox (Beta 0.2)

A cross-platform 3D voxel builder, circuit simulator, Lua 5.4 scripting playground, and rigid-body physics sandbox written in pure C with OpenGL 3.3, GLFW, GLAD, cglm, stb_image, Lua 5.4, and Nuklear.

## What's New in Beta 0.2
- **32×16×32 3-Layer World + Hidden-Block Culling:** Expanded terrain with 2 Dirt layers + Grass surface and automatic occlusion culling for high FPS.
- **Real Embedded Lua 5.4 Scripting (`</> Code`):** Write real Lua loops and scripts (`spawn_toy`, `set_block`, `set_gravity`, `explode`, `clear`, `reset`) with 1-click **Paste** and **Copy** buttons.
- **Redstone-Style Circuits:** Power Switches (`4` + `F`), Conductive Wires (`5`), Circuit Lamps (`6`), and remote wire-triggered TNT detonation.
- **Physics Toys & Destructible Voxels:** TNT Crates (with expanding fireball, 12 flying sparks, chain reactions, and voxel craters), Super Bouncy Boxes, and Zero-G Boxes.
- **Custom Pixel-Art Texture Atlas (`atlas.png`):** Loads custom 512×512 PNG texture atlases via `stb_image.h`.

## Controls
- **WASD + Mouse:** Fly and look around (`SPACE` = Up, `Shift` = Down, `ESC` = Quit)
- **1–6 / Scroll Wheel:** Select block (`1` Grass, `2` Dirt, `3` Stone, `4` Power Switch, `5` Wire, `6` Lamp)
- **E / R:** Place / Break block
- **F:** Flip Power Switch ON / OFF
- **G / Left-Click Hold:** Throw physics cube / Gravity Gun grab
- **B:** Detonate all active TNT crates

## Build & Run (Linux)
```bash
sudo apt install -y libglfw3-dev liblua5.4-dev
gcc src/main.c src/glad.c -Iinclude -lglfw -lGL -llua5.4 -lm -ldl -o engine && ./engine
```
