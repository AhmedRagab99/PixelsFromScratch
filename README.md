# Pixels From Scratch

A software rasterizer written from scratch in C++ while following the
[tinyrenderer](https://github.com/ssloy/tinyrenderer) course. There is no
OpenGL, Metal or GPU pipeline: every pixel is written by the CPU into a
framebuffer. SDL3 is used only to open a window and show that framebuffer.

## What it renders right now

An `.obj` model (`african_head`), drawn as random-colored filled triangles
with backface culling.

![Filled triangles with backface culling](screenshots/filled-backface-culling.png)

The screenshots were rendered at 900×900 with the project's own drawing code.
The app opens a 300×300 window by default. The window is resizable, and the
framebuffer resizes with it, so drag it larger for the same detail.

### Steps so far

| Wireframe: edges and vertices | Filled, no culling | Filled, backface culling |
|---|---|---|
| ![Wireframe](screenshots/wireframe.png) | ![No culling](screenshots/filled-no-culling.png) | ![Culling](screenshots/filled-backface-culling.png) |
| Red edges from Bresenham lines, white 3×3 vertex dots. | Back-facing triangles are drawn too, in file order, so they paint over the front. | Triangles facing away from the camera are skipped. The front of the face is clean. |

The wireframe was rendered with `drawTriangle()` plus the vertex dots. The
running app does not draw it.

## Features

- **Framebuffer** (`FrameBuffer.h`): RGBA pixels with a bounds-checked `setPixel`
  that also flips `y`, so the model is the right way up.
- **Lines**: Bresenham integer line drawing (`drawLine`).
- **OBJ loader** (`Model.h`): positions, texture coordinates and normals, with
  triangle-fan triangulation of quads and n-gons.
- **Orthographic projection**: model space `[-1,1]` is mapped to the screen.
- **Triangle fill**: scanline algorithm (`fillTriangle`). It sorts the vertices
  by `y`, then draws one horizontal span per row between the long edge and the
  short edge.
- **Backface culling**: skips a triangle when its 3D normal does not point at
  the camera (`n.z <= 0`).

## Build and run

Requirements: CMake 3.24+, a C++26-capable compiler (the project is built with
Apple clang), and the dependencies in `external/` (SDL3, glm, imgui).

```sh
cmake -B build
cmake --build build
./build/Rasterization/Rasterization
```

The model path is baked in at build time (`OBJ_DIR` points at the `obj/` folder
in this repo), so you can launch the executable from any directory.

## Project layout

```
Rasterization/src/
  main.cpp         entry point
  Application.h    window, main loop, projection, line / triangle drawing
  FrameBuffer.h    pixel buffer and Color
  Model.h          OBJ loader
obj/               sample models and textures (from the tinyrenderer course)
screenshots/       images used in this README
```

## Known limitations

- **No z-buffer.** Triangles are drawn in file order. Backface culling removes
  the back of the head, but front-facing triangles can still overlap wrongly
  (for example around the nose, lips and ears).
- No lighting yet. The colors are random per triangle.
- Orthographic only, with no perspective or camera.
- No textures, although the loader already reads texture coordinates.
- The whole model is redrawn every frame.

## Next steps

1. Flat shading, using the face normal and a light direction.
2. Z-buffer, with a barycentric-coordinates triangle fill.
3. Perspective camera, with model, view and projection matrices.
4. Texture mapping from the `.tga` diffuse maps.

## Credits

The `obj/` models come from the tinyrenderer course by Dmitry V. Sokolov. The
`diablo3_pose` model is credited in its own `readme.txt`.
