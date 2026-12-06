// Renders the scene: a red ball and a blue triangle on a grey floor.
// Saves it twice: image.png (exact, ADR 5) and image.jpg (for the
// screening room, ADR 8).
// Usage: ./build/debug/render [name]   (default: image)
#include <iostream>
#include <memory>
#include <string>

#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "io/jpeg_saver.hpp"
#include "io/png_saver.hpp"
#include "material/lambert_shader.hpp"
#include "scene/camera.hpp"
#include "scene/light.hpp"
#include "scene/scene.hpp"

int main(int argc, char** argv) {
  std::string name = argc > 1 ? argv[1] : "image";

  // The sun: a white light very far away in the direction (-1, 1, -1)
  // (up, left, behind the camera), so its rays are almost parallel.
  rt::Light sun(rt::Vector(-1, 1, -1) * 1000, rt::Colour(1, 1, 1));
  rt::Scene scene(sun);

  auto red = std::make_shared<rt::LambertShader>(rt::Colour(1, 0, 0));
  auto grey = std::make_shared<rt::LambertShader>(rt::Colour(0.8, 0.8, 0.8));
  auto blue = std::make_shared<rt::LambertShader>(rt::Colour(0.2, 0.4, 1));

  // A red ball of radius 5, resting on the floor at y = -5.
  scene.add(std::make_unique<rt::Sphere>(rt::Vector(0, 0, 9), 5, red));
  scene.add(std::make_unique<rt::Plane>(rt::Vector(0, -5, 0),
                                        rt::Vector(0, 1, 0), grey));
  // A blue triangle standing on the floor behind the ball, to the left,
  // facing the camera.
  scene.add(std::make_unique<rt::Triangle>(rt::Vector(-14, -5, 14),
                                           rt::Vector(-6, -5, 14),
                                           rt::Vector(-10, 3, 14), blue));

  // Eye at z = -1, so the screen (distance 1 in front) is at z = 0.
  rt::Camera camera(rt::Vector(0, 0, -1));
  rt::Image image = camera.render(scene, 2.0, 400, 300);

  rt::PngSaver pngSaver;
  pngSaver.save(image, name + ".png");
  std::cout << "Saved " << name << ".png\n";

  rt::JpegSaver jpegSaver;
  jpegSaver.save(image, name + ".jpg");
  std::cout << "Saved " << name << ".jpg\n";
  return 0;
}
