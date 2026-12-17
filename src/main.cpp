#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_video.h"
#include "glm/fwd.hpp"
#include <SDL3/SDL.h>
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
  const uint32_t WIDTH = 800;
  const uint32_t HEIGHT = 600;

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
    }
  }
  void initWindow() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
      std::cerr << "failed to init the sdl: " << SDL_GetError() << std::endl;
      throw std::runtime_error("sdl init failed ");
    }

    window = SDL_CreateWindow("my rasterizer screen", WIDTH, HEIGHT, 0);
    if (!window) {
      std::cerr << "failed to create sdl window " << SDL_GetError()
                << std::endl;
      SDL_Quit();
      throw std::runtime_error("failed to create the sdl window");
    }
  }

  // terminate the application and free the memory
  void terminate() {

    if (window) {
      SDL_DestroyWindow(window);
      window = nullptr;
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
