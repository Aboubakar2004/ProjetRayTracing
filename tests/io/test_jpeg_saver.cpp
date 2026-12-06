#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>

#include "image/image.hpp"
#include "io/jpeg_saver.hpp"

// Only the tests read JPEG files back (ADR 8).
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace {

// JPEG is lossy: a byte read back may differ a little from the one written.
constexpr int kTolerance = 8;

bool near(int actual, int expected) {
  return std::abs(actual - expected) <= kTolerance;
}

// A 32 x 16 image: red on the left half, blue on the right half.
// The halves are 16 pixels wide, the size of a JPEG block with colour
// subsampling, so the two colours don't bleed into each other.
rt::Image redAndBlue() {
  rt::Image image(32, 16);
  for (unsigned int y = 0; y < 16; ++y) {
    for (unsigned int x = 0; x < 32; ++x) {
      image.setPixel(x, y, x < 16 ? rt::Colour(1, 0, 0) : rt::Colour(0, 0, 1));
    }
  }
  return image;
}

}  // namespace

TEST_CASE("a saved JPEG can be read back with its size and colours", "[jpeg]") {
  std::string path =
      (std::filesystem::temp_directory_path() / "rt_test_jpeg_saver.jpg")
          .string();
  rt::Image image = redAndBlue();

  rt::JpegSaver saver;
  saver.save(image, path);

  int width = 0;
  int height = 0;
  int channels = 0;
  unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 3);
  REQUIRE(pixels != nullptr);  // it is a valid JPEG file
  REQUIRE(width == 32);
  REQUIRE(height == 16);

  // Pixel (x, y) starts at byte (y * width + x) * 3.
  const unsigned char* red = pixels + (8 * width + 4) * 3;
  const unsigned char* blue = pixels + (8 * width + 27) * 3;
  bool redOk = near(red[0], 255) && near(red[1], 0) && near(red[2], 0);
  bool blueOk = near(blue[0], 0) && near(blue[1], 0) && near(blue[2], 255);

  stbi_image_free(pixels);
  std::filesystem::remove(path);

  REQUIRE(redOk);
  REQUIRE(blueOk);
}

TEST_CASE("saving a JPEG where it cannot be written throws", "[jpeg]") {
  rt::Image image = redAndBlue();
  rt::JpegSaver saver;

  REQUIRE_THROWS_AS(saver.save(image, "/no/such/folder/image.jpg"),
                    std::runtime_error);
}
