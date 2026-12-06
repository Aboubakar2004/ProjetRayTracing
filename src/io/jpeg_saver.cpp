#include "io/jpeg_saver.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// Compile stb_image_write's code here, and only here (ADR 8).
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

namespace rt {

namespace {

// 1 (smallest file) to 100 (best quality).
constexpr int kQuality = 90;

// Convert a colour component in [0, 1] to a byte in [0, 255].
// Values outside [0, 1] are clamped.
unsigned char toByte(double component) {
  double clamped = std::clamp(component, 0.0, 1.0);
  return static_cast<unsigned char>(std::lround(clamped * 255.0));
}

}  // namespace

void JpegSaver::save(Image& image, const std::string& path) {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  // stb expects the pixels row by row from the top-left, 3 bytes each.
  std::vector<unsigned char> bytes;
  bytes.reserve(static_cast<std::size_t>(width) * height * 3);
  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      const Colour& pixel = image.getPixel(x, y);
      bytes.push_back(toByte(pixel.r()));
      bytes.push_back(toByte(pixel.g()));
      bytes.push_back(toByte(pixel.b()));
    }
  }

  int ok = stbi_write_jpg(path.c_str(), static_cast<int>(width),
                          static_cast<int>(height), 3, bytes.data(), kQuality);
  if (ok == 0) {
    throw std::runtime_error("JpegSaver: could not save '" + path + "'");
  }
}

}  // namespace rt
