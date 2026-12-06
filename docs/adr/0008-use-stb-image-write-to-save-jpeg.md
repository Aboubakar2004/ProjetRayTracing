# 8. Use stb_image_write to save images as JPEG

## Context

The screening room's preview tool only opens JPEG files, so the ray tracer must also
save its images as JPEG. LodePNG (ADR 5) only writes PNG.

JPEG is lossy: the saved colours are close to the rendered ones, but not exactly the
same. The client asked for the same input to always give the same output. A given
encoder, at a given quality, always writes the same file, so that need is still met.
But PNG stays the exact, lossless copy.

The library must, like LodePNG, build inside the dev container with no system package,
and be small enough for the team to read.

Options considered:

| Option | For | Against |
| --- | --- | --- |
| **stb_image_write** | One header, no dependencies, public domain or MIT. Already compared in ADR 5. Its sister header `stb_image.h` reads JPEG, which lets a test read the file back. | C API. Baseline JPEG only. No release tags, so it must be pinned to a commit. |
| libjpeg-turbo | The reference JPEG library: fast, every option | Large C library, built with its own CMake or installed as a system package. Far more than we need. |
| TooJpeg | One small C++ file, no dependencies | Small community. It cannot read JPEG, so a second library would be needed for the test. |
| Write our own | No dependency | DCT, quantisation and Huffman coding: a project of its own |

## Decision

We use **stb_image_write**, from <https://github.com/nothings/stb>, fetched by CMake
with `FetchContent` and pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`.

- A new `JpegSaver` implements the existing `ImageSaver` interface (Strategy pattern).
  It is the only class that includes `stb_image_write.h`. `PngSaver` and LodePNG
  don't change.
- The quality is 90 (on a scale of 1 to 100): good for a preview, with small files.
- The test suite uses `stb_image.h`, from the same commit, to read the JPEG back.
  Only the tests include it.
- `make run` writes both `image.png` (the exact copy, ADR 4) and `image.jpg` (for the
  screening room).

## Status

Accepted

## Consequences

- Adding JPEG changes no existing class: it is one new saver, as ADR 5 planned.
- The first configure also downloads stb. The repository is larger than the two headers
  we use, but it is downloaded only once.
- JPEG colours are approximate. Tests compare them with a tolerance, never exactly.
- Two third-party image libraries (LodePNG and stb) instead of one. We could later write
  PNG with stb too, and drop LodePNG. That would need a new ADR to supersede ADR 5.
