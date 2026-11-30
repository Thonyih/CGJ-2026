# Assignment A3 - Pickagram, clean version (Group 3)

A3 built up step by step from the professor's code: Lecture 5 `hello-3d-world` and Lecture 6 `mesh-loader`. The earlier full version is in `../A3-pickagram/`.

## Run (Visual Studio Community 2022 or 2026)

1. Open **`A3-pickagram-clean.sln`**.
2. Press **F5**.

The first build takes about a minute, because of Assimp. After a build, you can also run `build\Debug\A3-pickagram-clean.exe` (or `build\Release\...`) by double-clicking it. The build copies the shaders next to it and the models to `build\assets\`.

## Controls

| Input | Action |
|---|---|
| LEFT / RIGHT arrow (hold) | Animate to the box / to the shark. Let go to stop halfway. |
| Left mouse drag | Move the table and everything on it, along the camera's right and front vectors |
| Right mouse drag | Orbit the camera |
| Scroll wheel | Move the camera closer / further |
| C | Switch camera |
| P | Switch between perspective and orthographic |

## Files

| Path | What |
|---|---|
| `src/A3-Assignment.cpp` | The whole program: scene graph, orbit camera, pieces, animation, input |
| `src/color-vs.glsl`, `color-fs.glsl` | The shaders: colour uniform, tinted per face by the normal |
| `assets/*.obj` | The 6 piece meshes and the table, exported from Blender |
| `Blender/make-pieces.py` | The Blender script that builds the meshes, saves `pieces.blend` and exports the `.obj` files |
| `Blender/pieces.blend` | The Blender file with the 6 pieces and the table |
| `docs/PIECE-SIZES.md` | The size of every mesh |
| `mgl/` | The professor's framework, unchanged |

Before zipping, delete `build\` and `.vs\`. Name the zip `a3_g3.zip`.
