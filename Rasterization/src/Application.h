
#include "FrameBuffer.h"
#include "Model.h"
#include "SDL3/SDL.h"
#include "glm/fwd.hpp"
#include "glm/geometric.hpp"
#include <cstddef>
#include <iostream>
#include <ostream>
#include <random>
#include <stdexcept>
#include <utility>

struct LineSegment {
  glm::ivec2 a, b;
};
struct Triangle {
  glm::ivec2 a, b, c;
};
class MainApplication {

public:
  void run() {
    initWindow();
    loadObjModel();
    mainLoop();
    terminate();
  }

private:
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *screenTexture;

  uint32_t WIDTH = 300;
  uint32_t HEIGHT = 300;

  FrameBuffer fb = FrameBuffer(WIDTH, HEIGHT);
  Model model;

  std::vector<Vertex> outVertices;
  bool isObjLoaded;
  void mainLoop() {

    bool running = true;

    SDL_Event event;

    while (running) {
      while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
          running = false;
          break;
        case SDL_EVENT_WINDOW_RESIZED: {
          WIDTH = event.window.data1;
          HEIGHT = event.window.data2;
          fb.resize(WIDTH, HEIGHT);
          SDL_DestroyTexture(screenTexture);
          screenTexture =
              SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                                SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
          SDL_SetTextureScaleMode(screenTexture, SDL_SCALEMODE_NEAREST);
          break;
        }
        default:
          break;
        }
      }

      // clear the screen
      fb.clear();

      // drawLines();
      drawModel();

      // fillTriangle(Triangle{{7, 45}, {35, 100}, {45, 60}}, fb, Color::Red());

      // draw into sdl texture and present
      SDL_UpdateTexture(screenTexture, nullptr, fb.data(), fb.pitch());
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
    }
  }

  void drawModel() {
    // fixed seed: same random color per triangle on every frame (no flicker)
    std::mt19937 rng(42);
    for (size_t i = 0; i < outVertices.size(); i += 3) {
      Color color{uint8_t(rng()), uint8_t(rng()), uint8_t(rng()), 255};

      const Vertex &v0 = outVertices[i];
      const Vertex &v1 = outVertices[i + 1];
      const Vertex &v2 = outVertices[i + 2];

      // backface culling: the camera looks down -z, so a face is visible
      // only when its normal points toward +z
      glm::vec3 n =
          glm::cross(v1.position - v0.position, v2.position - v0.position);
      if (n.z <= 0)
        continue;

      fillTriangle(
          {project(v0.position), project(v1.position), project(v2.position)},
          fb, color);
    }
  }

  void fillTriangle(Triangle t, FrameBuffer &buffer, Color color) {
    // sort the vertex using bubble sort
    if (t.a.y > t.b.y)
      std::swap(t.a, t.b);
    if (t.a.y > t.c.y)
      std::swap(t.a, t.c);
    if (t.b.y > t.c.y)
      std::swap(t.b, t.c);

    int total = t.c.y - t.a.y; // height of the long edge a -> c
    if (total == 0)
      return; // flat triangle, nothing to fill

    for (int y = t.a.y; y <= t.c.y; y++) {
      // lower half uses short edge a -> b, upper half uses b -> c
      bool upper = y > t.b.y || t.b.y == t.a.y;
      glm::ivec2 start = upper ? t.b : t.a;
      glm::ivec2 end = upper ? t.c : t.b;

      // x on the long edge, and x on the short edge, for this row
      float xLong = t.a.x + (t.c.x - t.a.x) * float(y - t.a.y) / total;
      float xShort =
          start.x + (end.x - start.x) * float(y - start.y) / (end.y - start.y);

      // one horizontal line per row; drawLine orders left/right itself
      drawLine(LineSegment(glm::ivec2(xLong, y), glm::ivec2(xShort, y)), buffer,
               color);
    }
  }

  void drawTriangle(Triangle t, FrameBuffer &framebuffer, Color color) {
    drawLine({t.a, t.b}, framebuffer, color);
    drawLine({t.b, t.c}, framebuffer, color);
    drawLine({t.c, t.a}, framebuffer, color);
  }

  void loadObjModel() {

    isObjLoaded = model.loadObjModel(OBJ_DIR "/african_head/african_head.obj",
                                     outVertices);
    if (!isObjLoaded) {
      std::cerr << "failed to load the obj model" << std::endl;
      throw std::runtime_error("failed to load the model from disc");
    }
  }

  glm::ivec2 project(glm::vec3 v) { // First of all, (x,y) is an orthogonal
                                    // projection of the vector (x,y,z).
    return glm::ivec2(
        (v.x + 1.) * WIDTH / 2, // Second, since the input models are scaled to
                                // have fit in the [-1,1]^3 world coordinates,
        (v.y + 1.) * HEIGHT / 2); // we want to shift the vector (x,y) and then
                                  // scale it to span the entire screen.
  }

  void drawLines() {
    int ax = 7, ay = 3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;
    std::vector<LineSegment> points = {{{ax, ay}, {bx, by}},
                                       {{cx, cy}, {bx, by}},
                                       {{cx, cy}, {ax, ay}},
                                       {{ax, ay}, {cx, cy}}};
    std::vector<Color> colors = {Color::Blue(), Color::Green(), Color::Red(),
                                 Color::Yellow()};

    for (int i = 0; i < points.size(); i++) {
      drawLine(points[i], fb, colors[i]);
    }

    fb.setPixel(ax, ay, Color::White());
    fb.setPixel(bx, by, Color::White());
    fb.setPixel(cx, cy, Color::White());
  }

  void drawLine(LineSegment line, FrameBuffer &frame, Color color) {
    auto [a, b] = line; // copies: we swap the endpoints below
    bool steep = abs(a.x - b.x) < abs(a.y - b.y);
    if (steep) {
      std::swap(a.x, a.y);
      std::swap(b.x, b.y);
    }
    if (a.x > b.x) // make it left−to−right
      std::swap(a, b);
    int y = a.y;
    int ierror = 0;
    for (int x = a.x; x <= b.x; x++) {
      if (steep) {
        frame.setPixel(y, x, color);
      } else {
        frame.setPixel(x, y, color);
      }
      ierror += 2 * std::abs(b.y - a.y);
      y += (b.y > a.y ? 1 : -1) * (ierror > b.x - a.x);
      ierror -= 2 * (b.x - a.x) * (ierror > b.x - a.x);
    }
  }
  void initWindow() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
      std::cerr << "failed to init the sdl: " << SDL_GetError() << std::endl;
      throw std::runtime_error("sdl init failed ");
    }

    window = SDL_CreateWindow("my rasterizer screen", WIDTH, HEIGHT,
                              SDL_WINDOW_RESIZABLE);
    renderer = SDL_CreateRenderer(window, nullptr);
    screenTexture =
        SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                          SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if (!window || !renderer) {
      std::cerr << "failed to create sdl window or renderer " << SDL_GetError()
                << std::endl;
      SDL_Quit();
      throw std::runtime_error("failed to create the sdl window or renderer");
    }
  }

  // terminate the application and free the memory
  void terminate() {

    if (window || renderer || screenTexture) {
      SDL_DestroyWindow(window);
      SDL_DestroyTexture(screenTexture);
      SDL_DestroyRenderer(renderer);

      window = nullptr;
      renderer = nullptr;
      screenTexture = nullptr;
    }
    SDL_Quit();
  }
};
