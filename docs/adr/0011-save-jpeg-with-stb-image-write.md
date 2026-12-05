# 0011: Save JPEG Images with stb_image_write

## Context

The client needs the rendered scene saved as a JPEG for the screening-room
preview tool. PNG remains useful for exact pixel checks, so JPEG output should
be a separate implementation of the existing `ImageSaver` interface.

We compared:

- **stb_image_write:** a single-header C library that writes JPEG and other
  image formats, has no external dependencies, and is public-domain or MIT
  licensed. Its API takes an interleaved byte buffer and a quality value.
- **libjpeg-turbo:** a mature, highly optimized JPEG codec with the
  libjpeg-compatible and TurboJPEG C APIs. It is substantially faster, but
  adds a larger build dependency and a more involved API and setup for this
  renderer's small output workload.
- **LodePNG:** already used for PNG output, but does not support JPEG.

## Decision

Use `stb_image_write` from <https://github.com/nothings/stb>, pinned to commit
`6b5799bae8a1fe3792691ef4b72ae26434c3e799`. Only code in `src/output/` may use
it, behind `ImageSaver`, so the renderer remains independent of the file
format. Write interleaved RGB bytes at JPEG quality 90.

## Status

Proposed

## Consequences

The initial CMake configure needs network access to fetch stb. Pinning a
specific commit makes the dependency reproducible; upgrades require an
intentional pin change. JPEG is lossy, and quality 90 is a fixed tradeoff
between file size and image detail for the preview output. Existing PNG
support and its exact-pixel tests remain unchanged.

## Alternatives Considered

- **libjpeg-turbo:** prefer it if encoding throughput becomes important enough
  to justify its API and build complexity.
- **Write JPEG by hand:** rejected because implementing a compressed image
  format correctly is unnecessary when maintained encoders are available.

## References

- [stb repository and license](https://github.com/nothings/stb/tree/6b5799bae8a1fe3792691ef4b72ae26434c3e799)
- [stb_image_write API](https://github.com/nothings/stb/blob/6b5799bae8a1fe3792691ef4b72ae26434c3e799/stb_image_write.h)
- [libjpeg-turbo README](https://github.com/libjpeg-turbo/libjpeg-turbo/blob/3.1.3/README.md)
