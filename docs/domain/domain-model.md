# Domain model

The concepts of the ray tracer, what each one holds, and how they are linked.
Methods are left out on purpose. Names use the client's words: scene, camera, light,
shape, material, image.

```mermaid
classDiagram
    direction LR

    class Scene
    class Camera {
        position : Vector
    }
    class Light {
        position : Vector
        colour : Colour
    }
    class Shape {
        <<interface>>
    }
    class Sphere {
        center : Vector
        radius : double
    }
    class Plane {
        point : Vector
        normal : Vector
    }
    class Triangle {
        a, b, c : Vector
    }
    class Material {
        <<interface>>
    }
    class FlatShader {
        colour : Colour
    }
    class LambertShader {
        colour : Colour
    }
    class Ray {
        origin : Vector
        direction : Vector
    }
    class HitInfo {
        t : double
        point : Vector
        normal : Vector
    }
    class Vector {
        x, y, z : double
    }
    class Colour {
        r, g, b : double
    }
    class Image {
        width, height : unsigned int
    }
    class ImageSaver {
        <<interface>>
    }
    class PngSaver
    class JpegSaver

    Scene "1" *-- "1" Light : is lit by
    Scene "1" *-- "*" Shape : contains
    Shape <|-- Sphere
    Shape <|-- Plane
    Shape <|-- Triangle
    Shape "*" o-- "1" Material : is made of
    Material <|-- FlatShader
    Material <|-- LambertShader

    Camera ..> Ray : casts one per pixel
    Camera ..> Scene : traces
    Camera ..> Image : renders
    Shape ..> HitInfo : is hit by a ray at
    HitInfo --> Material : surface to shade
    Material ..> Colour : shades into

    Image "1" *-- "*" Colour : pixels
    ImageSaver <|-- PngSaver
    ImageSaver <|-- JpegSaver
    ImageSaver ..> Image : saves to a file
```

## In words

- A **scene** contains **shapes** and is lit by a **light** (a point light: a position and
  a colour).
- A **shape** is anything a ray can hit: a **sphere**, a **plane** (the floor) or a
  **triangle** (three corners: the partner studios' sets are made of them). The
  triangle was added in m2 as one new kind of shape, without changing the others (ADR 7).
- Every shape **is made of** a **material**, and several shapes can share one. A material
  turns a hit and a light into a **colour**. A **flat** material always returns the same
  colour. A **Lambert** material is brighter where the surface faces the light.
- The **camera** sits at a position and looks along +z. For each pixel of the **image**,
  it casts a **ray** through the screen. The scene finds the **nearest hit** (point,
  normal, distance t, material). The hit's material gives the pixel its colour, and a
  ray that hits nothing gives black. Axes and pixel order are fixed by ADR 6.
- An **image** is a grid of colours, with (0, 0) at the top left. An **image saver**
  writes it to a file: the **PNG saver** writes the exact copy (ADR 5), and the **JPEG
  saver** writes the copy for the screening room (ADR 8).
- A **vector** is a point or a direction in 3D. A **colour** has red, green and blue
  between 0 and 1. We keep them separate types, even though both hold three numbers,
  so that the compiler stops us from adding a colour to a position.

## Lifetimes

- The scene **owns** its shapes (`*--` above): they live as long as the scene.
- Materials are **shared** (`o--`): a material lives as long as the last shape that
  uses it.
- A `HitInfo` only **points** to its material. It is valid while the scene is alive,
  which is the whole render.
