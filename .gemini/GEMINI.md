# GEMINI.md — Eternal Torment

Polyglot coding sandbox for low-level systems, graphics, algorithms, cryptography, and ML experiments.

## Repository Layout

- `src/` — Self-contained experiments and practice projects:
  - **C & OpenGL/GLUT:** `cube1/`, `freeglut/`, `SpinningCube/`, `spinning-cube/`, `mandelbrot/`, `main.c`
  - **Assembly:** `ass/` (AArch64), `ass-intel-x86/` (x86)
  - **Challenges & Algorithms:** `FIZZBUZZ/` (10+ languages), `hackerrank/`, `projecteuler.net/`, `calc-pi/`, `vectors/`, `linked_list1.py`
  - **Ciphers & Misc:** `trithemius/`, `railfence/`, `vigenère/`, `noise/`, `betty-lab/`, `maze1/`, `palm-api/`, `tensorflow/`
- `models/` — ML subprojects (`ml-gnn/`, `model-html/`), each managing its own Python/Docker/conda dependencies and DVC-tracked data.
- `container/` — Podman/Docker setups (Kali base image, networking, `puzzle1` CTF container).
- `docs/` — Repository taxonomy (`docs/README.md`), LaTeX notes, `graphers/`, and `drawio-nn-templates/`.
- `static/images/` & `images/` — Media assets (tracked as regular Git objects; Git LFS is disabled).
- `bin/` — Bootstrap and maintenance scripts.

## Build System (C / Assembly)

Top-level GNU Autotools (`bootstrap.sh`, `configure.ac`, `Makefile.am`) wires up `src/ass`, `src/ass-intel-x86`, `src/cube1`, `src/freeglut`, and `src/SpinningCube`:

```sh
./bootstrap.sh && ./configure && make
```

Individual language subdirectories (e.g., `src/FIZZBUZZ/*`, `models/*`) have their own build/run instructions in local READMEs.

## Agent Guidelines

- Respect `.gemini/.geminiignore`—avoid scanning Autotools outputs, compiled binaries, `static/images/`, `images/`, or `.dvc/` directories unless specifically asked.
- Keep edits scoped to the target subproject; experiments under `src/` and `models/` are intentionally independent.
- Do not re-enable Git LFS or add `filter=lfs` rules to `.gitattributes`.
