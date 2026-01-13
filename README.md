# Cub3D - A 3D Maze Game Engine

A raycasting-based 3D maze game engine written in C using the MiniLibX graphics library. This project implements a Wolfenstein-style first-person 3D renderer capable of drawing textured walls and interactive gameplay elements.

## Overview

Cub3D is a graphics programming project that recreates a 3D first-person perspective using raycasting techniques. The engine reads map configurations from `.cub` files, renders textured walls in real-time, and provides smooth player movement and rotation controls.

## Features

### Core Features
- **Raycasting Engine**: Implements DDA (Digital Differential Analyzer) algorithm for 3D rendering
- **Texture Mapping**: Supports custom wall textures loaded from image files
- **Map Parsing**: Reads custom `.cub` configuration files defining game maps
- **Map Validation**: Validates map integrity (closed boundaries, player placement, textures)
- **Real-time Rendering**: 60+ FPS gameplay on standard hardware
- **Smooth Controls**: WASD movement and arrow key rotation with collision detection

### Bonus Features (Bonus Version)
- **Minimap**: Real-time tactical map display
- **HUD System**: Player health, ammo, and status display
- **Enemy AI**: Interactive enemy sprites with pathfinding
- **Combat System**: Weapons and shooting mechanics
- **Sprite Rendering**: Drawing non-wall game objects
- **Enhanced Graphics**: Additional visual effects and improvements

## Project Structure

```
cub3d/
├── src/                      # Main game source files
│   ├── main.c               # Entry point and game loop
│   ├── map_parser.c         # Parse .cub configuration files
│   ├── map_validate.c       # Validate map integrity
│   ├── raycasting.c         # Core raycasting algorithm
│   ├── player.c             # Player data and state management
│   ├── player_move.c        # Movement and collision detection
│   ├── graphics.c           # Graphics initialization
│   ├── drawing.c            # Wall and frame drawing
│   ├── texture_loader.c     # Texture file loading
│   └── utils.c              # Utility functions
├── src_bonus/               # Bonus feature implementations
│   ├── minimap_bonus.c      # Minimap rendering
│   ├── enemy_bonus.c        # Enemy AI and pathfinding
│   ├── combat_bonus.c       # Combat system
│   ├── hud_bonus.c          # HUD elements
│   ├── sprite_draw_bonus.c  # Sprite rendering
│   └── [additional bonus files]
├── include_bonus/           # Bonus header files
│   └── cub3d_bonus.h       # Bonus data structures
├── maps/                    # Example map files
│   ├── simple.cub          # Basic maze
│   ├── maze.cub            # Complex maze
│   ├── large.cub           # Large map
│   ├── corridors.cub       # Corridor-based level
│   └── [more maps]
├── textures/               # Texture assets
├── cub3d.h                # Main header file
├── Makefile               # Build configuration
└── README.md             # This file
```

## Map File Format (.cub)

Map files define the game environment:

```
# Configuration section
NO ./textures/north.xpm      # North-facing wall texture
SO ./textures/south.xpm      # South-facing wall texture
WE ./textures/west.xpm       # West-facing wall texture
EA ./textures/east.xpm       # East-facing wall texture

F 220,100,0                  # Floor color (RGB)
C 225,30,0                   # Ceiling color (RGB)

# Map section (1-based, surrounded by walls)
1111111111
1001000001
1010010001
100N010001                   # N = player spawn (north facing)
1000000001
1111111111
```

### Map Symbols
- `1` - Wall
- `0` - Empty space
- `N` - Player spawn facing North
- `S` - Player spawn facing South
- `E` - Player spawn facing East
- `W` - Player spawn facing West

## Requirements

### System Requirements
- Linux or WSL (Windows Subsystem for Linux)
- GCC compiler
- X11 display server
- 1GB RAM minimum

### Dependencies
- **MiniLibX**: Graphics library (included in `minilibx-linux/`)
- **libX11**: X Window System library
- **libXext**: X11 extensions library
- **Math library**: `-lm` flag

### Installation on Ubuntu/Debian
```bash
sudo apt-get install libx11-dev libxext-dev libgcc-11-dev
```

## Building and Running

### Build Main Version
```bash
make
```

### Build Bonus Version
```bash
make bonus
```

### Run the Game
```bash
./cub3D maps/simple.cub
```

### Run Bonus Version
```bash
./cub3D_bonus maps/simple.cub
```

### Clean Build Artifacts
```bash
make clean      # Remove object files
make fclean     # Remove all generated files
make re         # Clean and rebuild
```

## Controls

### Standard Version
| Key | Action |
|-----|--------|
| **W** | Move forward |
| **A** | Move left (strafe) |
| **S** | Move backward |
| **D** | Move right (strafe) |
| **← Arrow** | Rotate left |
| **→ Arrow** | Rotate right |
| **ESC** | Exit game |

### Bonus Version (Additional Controls)
| Key | Action |
|-----|--------|
| **E** | Interact/Shoot |
| **Space** | Jump/Action |
| (All standard controls apply) | |

## Technical Details

### Raycasting Algorithm
The engine uses DDA raycasting to convert a 2D map into a 3D perspective:
1. Cast rays from the player's position through each screen column
2. Find intersections with walls
3. Calculate distance to determine wall height
4. Sample and draw textured walls based on distance and orientation

### Graphics Pipeline
1. **Initialization**: Create window and prepare image buffer
2. **Frame Rendering**:
   - Cast rays for each column
   - Determine wall intersections
   - Calculate wall heights (perspective correction)
   - Sample textures
   - Draw pixels to image buffer
3. **Display**: Push image buffer to window

### Performance Optimizations
- Single-pass raycasting per frame
- Efficient texture lookup
- Collision detection via line-wall intersection
- Optimized fixed-point operations where possible

## Game Constants

### Core Settings (Standard)
- **Screen Resolution**: 1280×720 pixels
- **Tile Size**: 64 units
- **Movement Speed**: 0.1 units/frame
- **Rotation Speed**: 0.05 radians/frame
- **Field of View**: 0.66 radians (approximately 66°)

### Bonus Settings
- **Screen Resolution**: 800×600 pixels
- **Minimap Scale**: 30% of tile size
- **Minimap Size**: 200×200 pixels
- **Player Health**: 100 HP
- **Starting Ammo**: 100 rounds

## Included Maps

The `maps/` directory contains several test maps:

- **simple.cub** - Basic single-room maze (good starting point)
- **small.cub** - Compact test map
- **maze.cub** - Complex interconnected maze
- **large.cub** - Large map demonstrating performance
- **corridors.cub** - Corridor-focused level design
- **rooms.cub** - Multiple connected rooms
- **colorful.cub** - Visually diverse map with varied textures
- **bonus.cub** - Bonus feature demonstration map
- **open_space.cub** - Large open area
- **test.cub, test1.cub** - Development test maps

## Creating Custom Maps

1. Create a new `.cub` file in the `maps/` directory
2. Define texture paths and colors in the header
3. Draw your map using `1` for walls and `0` for spaces
4. Place exactly one player spawn position (N/S/E/W)
5. Ensure the map is completely enclosed by walls
6. Run: `./cub3D maps/yourmap.cub`

## Compilation Flags

- `-Wall` - Enable all warnings
- `-Wextra` - Enable extra warnings
- `-Werror` - Treat warnings as errors
- `-g` - Include debug symbols

## Error Handling

The engine validates:
- ✓ File existence and readability
- ✓ Configuration file format
- ✓ Required texture definitions
- ✓ Color value ranges (0-255)
- ✓ Map boundaries and closure
- ✓ Exactly one player spawn point
- ✓ Texture file availability and format

## Known Limitations

- Map size limited by practical rendering performance
- XPM format textures only (no PNG/JPEG support)
- No physics engine (simplified collision)
- No multiplayer support
- Raycasting limited to rectangular walls

## Future Enhancements

- Variable ceiling/floor heights
- Sprite animation
- Advanced lighting effects
- Improved collision detection
- Sound system integration
- Network multiplayer

## Troubleshooting

### "Error: No display found"
- Ensure X11 is running: `echo $DISPLAY`
- For WSL: Install and run X server (VcXsrv, Xming)

### "Segmentation fault"
- Verify map file exists and is readable
- Check all texture paths are valid
- Ensure textures are valid XPM files

### "Cannot find libmlx"
- Run `make` to compile MiniLibX library first
- Check `minilibx-linux/libmlx.a` exists

### Poor Performance
- Reduce screen resolution in header files
- Use simpler maps with fewer walls
- Check for compiler optimization flags

## Project Information

- **Language**: C
- **Compilation Standard**: C89/C99
- **Graphics Library**: MiniLibX (X11 wrapper)
- **Build System**: Makefile
- **Author**: fel-khat (and contributors)
- **License**: Educational (42 School project)

## References

- Raycasting: https://permadi.com/1996/05/ray-casting-using-dda-algorithm/
- MiniLibX Documentation: Included in minilibx-linux/
- Wolfenstein 3D: Classic raycasting reference
- Fixed-Point Math: For optimization techniques

## License

This project is part of the 42 School curriculum. Use and modification are permitted for educational purposes.

---

**Happy Mapping!** 🗺️
