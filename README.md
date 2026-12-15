# ASCII 3D Raycasting in C

A simple 3D raycasting engine built from scratch in C that turns a 2D matrix map into a real-time 3D view directly inside the terminal.

![Gameplay Demo](img/gameplay.gif)

---

## Project Structure

```text
.
├── img/
│   └── gameplay.gif    # Live terminal demo
├── raycasting.c        # Game loop, player movement, raycasting & ASCII rendering
├── scanKey.c           # Non-blocking keyboard input (Windows & Linux)
└── scanKey.h           # Header file for keyboard functions
```

---

## How the Code Works (Simplified)

Instead of explaining all the math here, if you want to learn the theory behind raycasting from scratch, check out [Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html) (the classic guide for this kind of engine).

Here is how my code is organized in `raycasting.c`:

* **The Map (`map[10][10]`):** A simple 2D grid where `1` is a wall and `0` is empty space. The player moves inside it using `float` coordinates (`posX`, `posY`) and a viewing `angle`.
* **Player Movement (`entryProcess`):** Reads `W`, `A`, `S`, `D` without waiting for `Enter`. `A` and `D` rotate the camera angle, while `W` and `S` move forward/backward using `cosf` and `sinf` (checking the map first so you don't walk through walls).
* **Casting Rays (`rayCast`):** For each of the 100 columns on the screen, it shoots a ray step by step (`distance += 0.05f`) until it hits a `1` in the map.
* **Drawing in ASCII (`screen[ALTO][ANCHO]`):** Depending on how far the wall is, it calculates how tall the wall should look on screen and picks a character (`#`, `+`, `:`, `.`) to fake depth and shading, using `_` for the floor.
* **No-Flicker Refresh:** Instead of clearing the terminal every frame, it moves the cursor back to the top-left (`\033[H`) and overwrites the screen buffer.

---

## How to Run

### Windows (MinGW / GCC)
```bash
gcc raycasting.c scanKey.c -o raycasting.exe -lm
./raycasting.exe
```

### Linux / macOS
*(Replace `#include <windows.h>` and `Sleep(30)` with `<unistd.h>` and `usleep(30000)` before compiling.)*
```bash
gcc raycasting.c scanKey.c -o raycasting -lm
./raycasting
```

---

## Controls

* **`W` / `S`**: Move forward / backward
* **`A` / `D`**: Turn left / right

---

## Known Issues / To-Do

* Render the first frame right at startup (currently waits for the first keypress).
* Connect `showMap()` to display the 2D minimap next to the 3D view.
* Hide the terminal cursor (`\033[?25l`) so it doesn't blink on the corner.
