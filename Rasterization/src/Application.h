
#include "FrameBuffer.h"
#include "Model.h"
#include "SDL3/SDL.h"
#include "glm/fwd.hpp"
#include <cstddef>
#include <iostream>
#include <ostream>
#include <stdexcept>

struct Point {
  int ax, ay, bx, by;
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

      // draw into sdl texture and present
      SDL_UpdateTexture(screenTexture, nullptr, fb.data(), fb.pitch());
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
    }
  }

  void drawModel() {
    for (size_t i = 0; i < outVertices.size(); i += 3) {
      const Vertex &v0 = outVertices[i];
      const Vertex &v1 = outVertices[i + 1];
      const Vertex &v2 = outVertices[i + 2];
      auto [ax, ay] = project(v0.position);
      auto [bx, by] = project(v1.position);
      auto [cx, cy] = project(v2.position);
      drawLine(Point(ax, ay, bx, by), fb, Color::Red());
      drawLine(Point(bx, by, cx, cy), fb, Color::Red());
      drawLine(Point(cx, cy, ax, ay), fb, Color::Red());
    }
  }

  void loadObjModel() {

    isObjLoaded = model.loadObjModel(OBJ_DIR "/african_head/african_head.obj",
                                     outVertices);
    if (!isObjLoaded) {
      std::cerr << "failed to load the obj model" << std::endl;
      throw std::runtime_error("failed to load the model from disc");
    }
  }

  std::tuple<int, int>
  project(glm::vec3 v) { // First of all, (x,y) is an orthogonal
                         // projection of the vector (x,y,z).
    return {
        (v.x + 1.) * WIDTH / 2, // Second, since the input models are scaled to
                                // have fit in the [-1,1]^3 world coordinates,
        (v.y + 1.) * HEIGHT / 2}; // we want to shift the vector (x,y) and then
                                  // scale it to span the entire screen.
  }

  void drawLines() {
    int ax = 7, ay = 3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;
    std::vector<Point> points = {
        {ax, ay, bx, by}, {cx, cy, bx, by}, {cx, cy, ax, ay}, {ax, ay, cx, cy}};
    std::vector<Color> colors = {Color::Blue(), Color::Green(), Color::Red(),
                                 Color::Yellow()};

    for (int i = 0; i < points.size(); i++) {
      drawLine(points[i], fb, colors[i]);
    }

    fb.setPixel(ax, ay, Color::White());
    fb.setPixel(bx, by, Color::White());
    fb.setPixel(cx, cy, Color::White());
  }

  void drawLine(Point point, FrameBuffer &frame, Color color) {
    bool steep = abs(point.ax - point.bx) < abs(point.ay - point.by);
    if (steep) {
      std::swap(point.ax, point.ay);
      std::swap(point.bx, point.by);
    }
    if (point.ax > point.bx) { // make it left−to−right
      std::swap(point.ax, point.bx);
      std::swap(point.ay, point.by);
    }
    int y = point.ay;
    int ierror = 0;
    for (int x = point.ax; x <= point.bx; x++) {
      // int y = std::round(point.ay + (point.by - point.ay) * t);
      if (steep) {
        frame.setPixel(y, x, color);
      } else {
        frame.setPixel(x, y, color);
      }
      ierror += 2 * std::abs(point.by - point.ay);
      y += (point.by > point.ay ? 1 : -1) * (ierror > point.bx - point.ax);
      ierror -= 2 * (point.bx - point.ax) * (ierror > point.bx - point.ax);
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
