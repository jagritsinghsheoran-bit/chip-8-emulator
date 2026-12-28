# chip-8-emulator

A small CHIP-8 emulator in C++20, with raylib for the window and input.

![Tetris running in the emulator](docs/tetris.gif)

| Pong | IBM logo |
|---|---|
| ![Pong running in the emulator](docs/pong.gif) | ![The IBM logo ROM](docs/ibm-logo.png) |

## Run it

```sh
cmake -B build
cmake --build build
./build/chip8
```

CMake downloads raylib for you. To play another game, change the ROM path in `src/main.cpp` and rebuild.

## Controls

```
CHIP-8        Keyboard
1 2 3 C       1 2 3 4
4 5 6 D       Q W E R
7 8 9 E       A S D F
A 0 B F       Z X C V
```

## Not done yet

- Sound
- `Fx0A` doesn't wait for the key to be released
