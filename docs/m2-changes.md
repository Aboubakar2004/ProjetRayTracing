# m2: what changed since m1

The client asked for two things: render **triangles** (the partner studios build their
sets from them), and save images as **JPEG** (the only format the screening room's
preview tool opens). The rule was: change only what you must.

Obtained with `git diff --name-status m1 m2`.

## Files that existed at m1 and changed

| File | Why it changed | Expected? |
| --- | --- | --- |
| `src/math/vector.hpp`, `src/math/vector.cpp` | New operation `cross` (cross product), needed by the triangle's intersection (Möller-Trumbore) and its normal. Nothing existing was changed. | Yes: a new Vector operation |
| `tests/math/test_vector.cpp` | Tests for `cross`, added at the end | Yes: comes with the operation |
| `CMakeLists.txt` | `triangle.cpp` and `jpeg_saver.cpp` added to the list of sources. stb fetched and pinned (ADR 8). | Yes: a list of files |
| `tests/CMakeLists.txt` | `test_triangle.cpp` and `test_jpeg_saver.cpp` added to the list. The tests link to stb, to read the JPEG back. | Yes: a list of files |
| `app/render.cpp` | `main`: the scene gets a triangle, and the image is also saved as `image.jpg` | Yes: `main` |
| `.gitignore` | Ignore the generated `*.jpg`, as for `*.png` | Generated files only |
| `docs/domain/domain-model.md` | Triangle and JpegSaver added to the domain model | Documentation |
| `README.md` | `render` now writes `image.png` and `image.jpg` | Documentation |

## New files

| File | What it is |
| --- | --- |
| `src/geometry/triangle.hpp`, `.cpp` | `Triangle`: a new `Shape` (three corners and a material) |
| `tests/geometry/test_triangle.cpp` | A hit (t, point, normal), a miss, a triangle behind the ray, a parallel ray, and the corner order. Values worked out by hand. |
| `src/io/jpeg_saver.hpp`, `.cpp` | `JpegSaver`: a new `ImageSaver`, using stb_image_write |
| `tests/io/test_jpeg_saver.cpp` | Saves a JPEG, reads it back with stb_image, and checks its size and colours. Also checks that an impossible path throws. |
| `docs/adr/0008-use-stb-image-write-to-save-jpeg.md` | The choice of JPEG library |
| `docs/m2-changes.md` | This file |

## Unchanged classes

`Shape`, `Sphere`, `Plane`, `Scene`, `Camera`, `HitInfo`, `Material`, `FlatShader`,
`LambertShader`, `Light`, `Ray`, `Colour`, `Image`, `ImageSaver` and `PngSaver`.

## Did the design hold?

At m1, our review asked: *which existing files does a new shape change?* The answer was:
none of the classes, only the lists of files and `main` (ADR 7). That held for the
triangle. The only other change was the new `cross` operation in `Vector`, which
every triangle algorithm needs.

The same held for the new format: JPEG is one new `ImageSaver`, as ADR 5 planned for
other formats. `PngSaver` didn't change.

### One thing worth discussing

`JpegSaver` and `PngSaver` each have a small `toByte` function that converts a colour
from [0, 1] to [0, 255]. Moving it to a shared place would have meant changing
`png_saver.cpp`, an m1 file, for no new behaviour. We kept the duplicate for m2. If a
third format arrives, we will move it into one shared function.
