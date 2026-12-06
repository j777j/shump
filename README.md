# ft_shmup

A terminal-based horizontal shoot-'em-up game written in C using the `ncurses` library.

## Requirements & Installation

On Linux (Ubuntu / Debian):
```bash
sudo apt install make gcc libncurses-dev
```

*(On macOS, `make`, `cc`, and `ncurses` are pre-installed via Xcode Command Line Tools.)*

## Compilation & Run

```bash
make
./ft_shmup
```

> **Important:** Ensure your terminal window is at least **90 columns × 30 rows** before launching, and avoid resizing the window while the game is running.

## Controls

* `W` / `A` / `S` / `D` : Move (Up / Left / Down / Right)
* `Space` : Shoot
* `E` : Spawn an enemy manually
* `P` : Pause / Resume
* `R` : Restart (on Game Over screen)
* `Q` : Quit

## Game Rules & Symbols

* `}` (Green) : Player ship (Starts with 10 HP)
* `=` (Yellow) : Player laser (+100 score per enemy destroyed)
* `X` (White) : Enemy ship. If either ship moves onto the other, the game ends on that frame. An enemy that escapes past the left border costs 1 HP.
* `-` (Red) : Enemy laser (Costs 1 HP on hit)
* `o` / `*` / `.` (Dim colors) : Scrolling space background (decorative)
