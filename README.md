# Limited Engine (Beta 0.4)

A fast 3D voxel builder, circuit simulator, Lua 5.4 game editor, and rigid-body physics sandbox written in pure C with OpenGL 3.3, GLFW, GLAD, cglm, stb_image, Lua 5.4, and Nuklear.

## Download & Play (No Terminal Needed!)
- **Windows:** Download `LimitedEngine-Windows-Beta0.4.zip`, extract all files into a folder, and double-click **LimitedEngine-Windows.exe**.
- **Linux:** Download `LimitedEngine-Linux-Beta0.4.zip`, extract all files into a folder, and double-click **Play Limited Engine.sh** (or run `./LimitedEngine-Linux`).

## What's New in Beta 0.4
- **256×96×256 World with `16×96×16` Chunk Engine:** 256 independent chunk VBOs with instant single-chunk dirty rebuilds.
- **Make Your Own Game Editor (`PLAY / STOP` + Real Per-Pixel GPU Ray Tracing):** Build custom 3D arenas, import `.lua` scripts or Blender `.obj` models (compressed to ≤ 256 triangles), and toggle **Software RT (`OFF` / `LOW` / `HIGH`)** with live reflections and shadows in **Settings**.
- **10-Slot Hotbar & Full Inventory (`I` Key):** Quick-equip all 13 blocks (including **Glass Tube Ball Chutes** and **Concrete**), rolling **3D Balls (`K`)**, physics boxes, and chickens.
- **Walk & Jump Player Physics (`V` Key + `Space` to Jump + `Ctrl` 3× Sprint):** Seamless switch between fly mode and first-person ground platforming with procedural retro sound effects.
