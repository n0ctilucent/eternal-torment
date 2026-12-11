# ass — AArch64 Assembly Practice

ARM assembly exercises and syscalls:
- `hello.s` — AArch64 hello world via `write(2)` / `exit(2)` syscalls
- `funk.s` — AArch64 helper function (`funk(x0, x1) -> x0 + x1`)
- `main.s`, `fileio.s`, `gpiomacros.s`, `gpiomem.s`, `mainmem.s`, `shift.s` — 32-bit ARM Raspberry Pi GPIO exercises

## Build (Native AArch64)

From this directory:

```sh
./setup.sh
```

Or from the repository root:

```sh
./bootstrap.sh && ./configure && make -C src/ass
```

## Cross-Compile & Run on x86_64

Install the AArch64 cross-toolchain and QEMU user-mode emulator:

```sh
sudo apt install gcc-aarch64-linux-gnu binutils-aarch64-linux-gnu qemu-user
```

Configure for AArch64 from the repository root, build, and run with the AArch64 sysroot:

```sh
./configure --host=aarch64-linux-gnu
make -C src/ass
qemu-aarch64 -L /usr/aarch64-linux-gnu ./src/ass/hello
```

⛧ Draft by **n0ctilucent** | [bitsmasher.net/research](https://www.bitsmasher.net/research/)
