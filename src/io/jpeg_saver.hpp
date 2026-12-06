#pragma once

#include <string>

#include "io/image_saver.hpp"

namespace rt {

// Saves an image to disk as a JPEG file (quality 90), using stb_image_write.
// JPEG is lossy: the saved colours are close to the image's, not exact.
class JpegSaver : public ImageSaver {
 public:
  // Throws std::runtime_error if the file cannot be written.
  void save(Image& image, const std::string& path) override;
};

}  // namespace rt
