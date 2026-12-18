
#include "Application.h"
#include <stdexcept>

int main() {

  MainApplication application;
  try {
    application.run();
  } catch (const std::exception &error) {
    std::cerr << error.what() << std::endl;
    return EXIT_FAILURE;
  }
}
