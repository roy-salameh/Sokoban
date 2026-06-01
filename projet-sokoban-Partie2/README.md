# Sokoban

A Sokoban game written in C, supporting both terminal and SDL2 graphical modes.

## Author

Salameh Roy

## Dependencies

- GCC
- SDL2: `sudo apt install libsdl2-dev` (Debian/Ubuntu)

## Build

```bash
make
```

## Run

Terminal mode:
```bash
./bin/main --console
```

Graphical mode (SDL2):
```bash
./bin/main --sdl2
```

## Controls

### Terminal mode
| Key | Action |
|-----|--------|
| `h` | Move left |
| `j` | Move down |
| `k` | Move up |
| `l` | Move right |
| `q` | Quit |

### Graphical mode
Arrow keys to move, close window to quit.

## Level format

Levels are loaded from a text file (default: `level1.txt`).

First line: `columns rows goals`

Grid characters:
- `#` — wall
- `$` — box
- `.` — goal
- `@` — player
- ` ` — empty

## Clean

```bash
make clean
```

## Documentation

```bash
make doc
```
