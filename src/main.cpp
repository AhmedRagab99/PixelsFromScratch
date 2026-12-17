#include "FrameBuffer.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_video.h"
#include "glm/fwd.hpp"
#include <SDL3/SDL.h>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>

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

  void mainLoop() {
    FrameBuffer fb(WIDTH, HEIGHT);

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
      for (int y = 200; y < 400; ++y) {
        for (int x = 300; x < 500; ++x) {
          fb.setPixel(x, y, {255, 90, 50, 255});
        }
      }

      // draw into sdl texture and present
      SDL_UpdateTexture(screenTexture, nullptr, fb.data(), fb.pitch());
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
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

int main() {

  MainApplication application;
  try {
    application.run();
  } catch (const std::exception &error) {
    std::cerr << error.what() << std::endl;
    return EXIT_FAILURE;
  }
}
