# chip-8-emulator

A CHIP-8 emulator written in C++20. It uses raylib for the window, drawing and input.

![Tetris running in the emulator](docs/tetris.gif)

| Pong | IBM logo |
|---|---|
| ![Pong running in the emulator](docs/pong.gif) | ![The IBM logo ROM](docs/ibm-logo.png) |

## Build and run

You need CMake 3.24 or newer and a C++20 compiler. CMake downloads raylib by itself the first time you configure.

```sh
cmake -B build
cmake --build build
./build/chip8
```

Run it from the project root, because the ROM path is relative to the current directory.

## Changing the game

The ROM path is set in `main()` in `src/main.cpp`:

```cpp
chip8.LoadRom("roms/tetris.ch8");
```

Change the path and rebuild.

## Controls

```
CHIP-8 keypad      Keyboard
1 2 3 C            1 2 3 4
4 5 6 D            Q W E R
7 8 9 E            A S D F
A 0 B F            Z X C V
```

Esc closes the window.

## How it works

Each cycle fetches a two-byte opcode from memory at the program counter and moves the counter forward by two. It then decodes the opcode with a switch and executes the matching `OP_` function. The main loop runs at 60 frames per second. Each frame it reads the keys, runs 12 cycles, ticks the timers once and draws the 64x32 display.

- `src/chip8.hpp`: the `Chip8` class declaration
- `src/chip8.cpp`: the emulator itself: the font, ROM loading, opcodes and timers
- `src/main.cpp`: the window, key mapping, drawing and main loop

## Known gaps

- There is no sound yet. The sound timer counts down but nothing plays.
- `Fx0A` (wait for a key) doesn't wait for the key to be released.
