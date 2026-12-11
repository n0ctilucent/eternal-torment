# spinning-cube — WebAssembly & OpenGL Spinning Cube Demo

Emscripten / OpenGL spinning cube demo based on [callahad/spinning-cube](https://github.com/callahad/spinning-cube) (original OpenGL code by Julien Guertault).

## Current Status / Missing Pieces

- **`Cube.c` is missing** from this directory (the same upstream source is available at `../SpinningCube/main.c`).
- **Build tooling:** `Makefile.am` is a standalone GNU `Makefile` (not wired into the top-level `configure.ac` / `Makefile.am` Autotools build) and requires:
  - `/usr/bin/clang` (plus `freeglut3-dev`, `libgl-dev`, `libglu1-mesa-dev` on Linux) for the `native` target.
  - `emcc` (Emscripten SDK) for the `asm`, `wasm`, and `hybrid` targets.

## Build

Once `Cube.c` and the required compilers (`clang` / `emcc`) are present:

```sh
# Native binary only
make -f Makefile.am native

# All targets (native + asm.js + wasm + hybrid)
make -f Makefile.am all
```

⛧ Draft by **n0ctilucent** | [bitsmasher.net/research](https://www.bitsmasher.net/research/)
