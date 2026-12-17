
#include "FrameBuffer.h"
#include "SDL3/SDL.h"
#include <iostream>

struct Point {
  int ax, ay, bx, by;
};
class MainApplication {

public:
  void run() {
    initWindow();
    mainLoop();
    terminate();
  }

private:
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *screenTexture;
  const uint32_t WIDTH = 800;
  const uint32_t HEIGHT = 600;

  FrameBuffer fb = FrameBuffer(WIDTH, HEIGHT);
  void mainLoop() {

    bool running = true;

    SDL_Event event;

    while (running) {
      while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
          running = false;
          break;
        default:
          break;
        }
      }

      // clear the screen
      fb.clear();
      // 2. Draw pixels
      // for (int y = 200; y < 400; ++y) {
      //   for (int x = 300; x < 500; ++x) {
      //     fb.setPixel(x, y, {255, 90, 50, 255});
      //   }
      // }

      drawLines();

      // draw into sdl texture and present
      SDL_UpdateTexture(screenTexture, nullptr, fb.data(), fb.pitch());
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
    }
  }

  void drawLines() {
    int ax = 7, ay = 3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;

    std::vector<Point> points = {
        {ax, ay, bx, by}, {cx, cy, bx, by}, {cx, cy, ax, ay}, {ax, ay, cx, cy}};
    std::vector<Color> colors = {Color::Blue(), Color::Green(), Color::Red(),
                                 Color::Yellow()};
    for (int i = 0; i <= points.size(); i++) {
      drawLine(points[i], fb, colors[i]);
    }

    fb.setPixel(ax, ay, Color::White());
    fb.setPixel(bx, by, Color::White());
    fb.setPixel(cx, cy, Color::White());
  }

  void drawLine(Point point, FrameBuffer &frame, Color color) {
    for (float t = 0; t < 1; t += 0.2) {
      float xt = point.ax + t * (point.bx - point.ax);
      float yt = point.ay + t * (point.by - point.ay);
      frame.setPixel(xt, yt, color);
    }
  }
  void initWindow() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
      std::cerr << "failed to init the sdl: " << SDL_GetError() << std::endl;
      throw std::runtime_error("sdl init failed ");
    }

    window = SDL_CreateWindow("my rasterizer screen", WIDTH, HEIGHT, 0);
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

    if (window) {
      SDL_DestroyWindow(window);
      SDL_DestroyTexture(screenTexture);
      SDL_DestroyRenderer(renderer);

      window = nullptr;
      renderer = nullptr;
    }
    SDL_Quit();
  }
};
