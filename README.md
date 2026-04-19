# csky

A lightweight, terminal-based night sky screensaver written in C. Watch stars twinkle and shooting stars streak across your terminal.

## Features

- 150 procedurally generated background stars with twinkling brightness
- Shooting stars with trailing effects at random intervals
- Colour support via ncurses (white, mid-tone, dark tiers)
- Works in any terminal with ncurses support
- Handles terminal resize gracefully
- Cleans up on Ctrl-C (no broken terminal state)

## Dependencies

- C99 compiler (gcc or clang)
- ncurses (ncursesw for wide character/UTF-8 support)
- make

### Installing ncurses

```bash
# Arch / Manjaro
sudo pacman -S ncurses

# Debian / Ubuntu
sudo apt install libncurses-dev

# Fedora / RHEL
sudo dnf install ncurses-devel
```

## Building from Source

```bash
git clone https://github.com/SherLock707/cskay
cd cskay
make
```

The binary is placed in the project root as `./csky`.

### Install system-wide

```bash
sudo make install
```

Default install prefix is `/usr/local`. To override:

```bash
sudo make install PREFIX=/usr
```

### Uninstall

```bash
sudo make uninstall
```

### Clean build artifacts

```bash
make clean
```

## Usage

```bash
csky
```

Press `q`, `Q`, or `Esc` to exit.

## Project Structure

```
cskay/
├── Makefile
├── README.md
├── LICENSE
└── src/
    ├── main.c
    ├── star.c
    ├── star.h
    ├── shooting_star.c
    └── shooting_star.h
```

## License

MIT. See LICENSE file.

---

Inspired by [askyy](https://github.com/kuisux/askyy) by kuisux — the original Rust implementation this project is ported from.
