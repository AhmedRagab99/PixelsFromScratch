

#include <algorithm>
#include <vector>

struct Color {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
  uint8_t a = 255;

  static constexpr Color Black() { return {0, 0, 0, 255}; }
  static constexpr Color White() { return {255, 255, 255, 255}; }
  static constexpr Color Red() { return {255, 0, 0, 255}; }
  static constexpr Color Green() { return {0, 255, 0, 255}; }
  static constexpr Color Yellow() { return {0, 200, 255, 255}; }
  static constexpr Color Blue() { return {255, 128, 64, 255}; }
};

static_assert(sizeof(Color) == 4, "Color must be tightly packed to 4 bytes");

class FrameBuffer {
private:
  int width;
  int height;
  std::vector<Color> pixels;

public:
  FrameBuffer(int w, int h) : width(w), height(h), pixels(w * h) {}

  void clear(Color c = {0, 0, 0, 255}) {
    std::fill(pixels.begin(), pixels.end(), c);
  }

  void resize(int w, int h) {
    if (w <= 0 || h <= 0)
      return;
    width = w;
    height = h;
    pixels.resize(width * height);
  }

  void setPixel(int x, int y, Color c) {
    if (x < 0 || x >= width || y < 0 || y >= height)
      return;
    // pixels[y * width + x] = c;
    pixels[(height - 1 - y) * width + x] = c;
  }

  const void *data() const { return pixels.data(); }
  int pitch() const { return width * sizeof(Color); }
  int getWidth() const { return width; }
  int getHeight() const { return height; }
};
