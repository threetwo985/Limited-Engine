# Limited Engine (Beta 0.3)

![Limited Engine gameplay screenshot](<img width="1920" height="1080" alt="Screenshot from 2026-12-10 21-52-52" src="https://github.com/user-attachments/assets/51d224b5-d2b0-413f-ab5a-5e3c318d84bd" />
.png)

A fast 3D voxel builder, circuit simulator, Lua 5.4 scripting playground, and rigid-body physics sandbox written in pure C with OpenGL 3.3, GLFW, GLAD, cglm, stb_image, Lua 5.4, and Nuklear.

## Download & Play (No Terminal Needed!)
- **Windows:** Download `LimitedEngine-Windows-Beta0.3.zip`, extract all files into a folder, and double-click **`LimitedEngine-Windows.exe`**.
- **Linux:** Download `LimitedEngine-Linux-Beta0.3.zip`, extract all files into a folder, and double-click **`Play Limited Engine.sh`** (or run `./LimitedEngine-Linux`).

## What's New in Beta 0.3
- **128×64×128 8-Layer World + Single-Draw-Call Per-Face Mesh Batching:** Over 1 million blocks rendered in a single GPU draw call with voxel corner Ambient Occlusion (AO) and golden-hour horizon fog.
- **Main Menu & "Create New World" Screen:** Generate **8-Layer Flat** worlds or **Rolling Hills** with **Oak Trees**, **3D Winding Worm Caves**, and **Walk-Through Tall Grass** using custom seeds.
- **New Blocks (`1`–`11`):** Grass (`1`), Dirt (`2`), Stone (`3`), Power Switch (`4`), Wire (`5`), Lamp (`6`), NOT Gate (`7`), **Wood Log (`8`)**, **TNT Voxel Block (`9`)**, **Walk-Through Tall Grass (`0`)**, and **See-Through Tree Leaves (`11`)**.
- **Articulated 3D Chickens:** Multi-part hopping chickens with red combs, orange beaks, big eyes, flapping wings, and walking legs!
- **3D Target Block Highlight Wireframe** + **Embedded Lua 5.4 (`</> Code`)**.
