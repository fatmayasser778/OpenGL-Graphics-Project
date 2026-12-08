# Space Gems: Catch the Galaxy

Space Gems is a small 2D arcade game and Computer Graphics course project written in C++ with OpenGL and FreeGLUT. Steer a spaceship horizontally to collect gems, avoid asteroids, and keep your lives above zero.

## Objective and rules

| Object | Effect |
| --- | --- |
| Blue diamond | +1 point |
| Golden star | +5 points |
| Ruby heart | +1 life, up to 10 |
| Asteroid | -1 life |

The player begins with 3 lives. Losing the last life enters the Game Over screen. Objects fall from the top of the scene; a collected or hit object is disabled until it leaves the bottom and respawns.

**Specification discrepancy:** the supplied project specification says the maximum should be 5 lives, but the current implementation defines `MAX_LIVES = 10` and displays 10 in the HUD and start-screen instructions. The gameplay code has not been changed; confirm whether the cap should be reduced before final submission. This README documents the current source behavior.

## Features

- Four interface states: Start Screen, Playing, Paused, and Game Over.
- Keyboard and mouse input, collision detection, score and lives.
- OpenGL primitives and reusable object drawing functions.
- Bresenham line and midpoint circle algorithms plotted with `GL_POINTS`.
- OpenGL model-view transformations and a manually applied 3x3 homogeneous matrix.
- Timer-driven animation, double buffering, and a time-based dynamic background colour cycle.
- Bitmap interface text rendered with FreeGLUT.

## Technologies

- C++ and the fixed-function OpenGL API.
- FreeGLUT for the window, input callbacks, timer, and bitmap text.
- MSYS2 UCRT64 GCC and FreeGLUT; the Code::Blocks project is configured for the `C:\msys64\ucrt64` include and library directories.

## Architecture

| Path | Responsibility |
| --- | --- |
| `src/main.cpp` | Initializes FreeGLUT, requests a double-buffered RGB window, and enters the event loop. |
| `src/Game.h`, `src/Game.cpp` | Owns game state, callbacks, input, timer updates, collision responses, score/lives, and the interface. |
| `src/Renderer.h`, `src/Renderer.cpp` | Draws the background, ship, gems, heart, star, and asteroid using OpenGL primitives. |
| `src/Collision2D.h` | Inline axis-aligned bounding-box overlap helper. |
| `src/Transform2D.h`, `src/Transform2D.cpp` | Applies a 3x3 homogeneous transform to 2D points. |
| `src/algorithms/DrawingAlgorithms.h`, `src/algorithms/DrawingAlgorithms.cpp` | Bresenham line and midpoint circle routines. |
| `src/systems/ColorSystem.h`, `src/systems/ColorSystem.cpp` | Returns the interpolated background colour at active play time. |
| `Space_Gems/Space_Gems.cbp` | Code::Blocks project, targets, source registrations, and OpenGL/FreeGLUT link settings. |

`Game::initialize()` registers the display, keyboard, special-key, mouse, and timer callbacks. The timer updates the model and requests redraws. `Game::display()` clears the screen, draws the scene, and swaps the completed frame to the display.

There are empty, unregistered placeholder files under `src/objects/` and `src/systems/` (`Animation.*` and `Input.*`). They contain no implementation; the active drawing, animation, and input code is in `Renderer.cpp` and `Game.cpp`.

## Computer Graphics requirements

| Requirement | Implementation | Main source locations |
| --- | --- | --- |
| R1 – Drawing Primitives | `GL_POINTS`, `GL_LINES`, `GL_TRIANGLES`, `GL_QUADS`, `GL_LINE_LOOP`, `GL_TRIANGLE_FAN`, and `GL_POLYGON` draw stars, streaks, objects, outlines, and algorithm pixels. | `src/Renderer.cpp`, `src/algorithms/DrawingAlgorithms.cpp` |
| R2 – Manual Drawing Algorithms | Integer Bresenham line and midpoint circle routines emit point vertices; used for ship detail, heart highlight, and asteroid crater. | `src/algorithms/DrawingAlgorithms.cpp`; called from `Renderer.cpp` |
| R3 – Geometric Transformations | OpenGL translate/rotate/scale with matrix stack for selected objects; CPU-applied 3x3 homogeneous matrix for every diamond vertex. | `src/Renderer.cpp`, `src/Transform2D.cpp` |
| R4 – Keyboard Interaction | A/D and arrow keys move; P pauses/resumes; R restarts; ESC exits. | `Game::initialize`, `Game::handleKeyboard`, `Game::handleSpecialKey` in `src/Game.cpp` |
| R5 – Mouse Interaction | Left click starts/restarts or resumes; click position is not used. | `Game::initialize`, `Game::handleMouse` in `src/Game.cpp` |
| R6 – Animation | A 16 ms GLUT timer updates falling objects and eases ship movement; `GLUT_DOUBLE` and `glutSwapBuffers()` present complete frames. | `src/Game.cpp`, `src/main.cpp` |
| R7 – Text Rendering | `glutBitmapCharacter` draws centered Times Roman 24 UI text for instructions, warning, HUD, pause, and Game Over. | `Game::drawCenteredText`, `Game::drawScene` in `src/Game.cpp` |

The source implementation is present for all seven requirements. See the [Project Report](docs/Project-Report.md) for technical detail and the [submission verification and demo checklist](docs/Submission-Checklist.md) for evidence status. Source inspection and a fresh build are complete; live visual verification still needs to be performed from the running game.

## Dynamic Colour System

`ColorSystem::backgroundAt()` cycles through midnight blue, purple, blue, teal, and back to the initial colour at 0, 20, 40, 60, and 80 active-game seconds. It computes a normalized interval factor, eases it with smoothstep, then linearly interpolates RGB channels. `Game::update()` advances the elapsed time only while Playing, so pausing also freezes the colour progression.

## Animation and double buffering

`glutTimerFunc(16, ...)` schedules repeated updates. The elapsed frame time is clamped to 0–0.05 seconds to limit large movement jumps; object falling speed rises from 0.22 to a cap of 0.75 scene units per second. The window requests `GLUT_DOUBLE`; drawing is completed in the back buffer and `glutSwapBuffers()` presents the completed frame, avoiding exposure of partially drawn frames.

## Controls

| Input | Action |
| --- | --- |
| A / D or Left / Right | Move the spaceship while Playing |
| P | Pause or resume |
| R | Reset score/lives and start a new game |
| Left mouse button | Start/restart from the title/Game Over screen; resume from pause |
| ESC | Exit |

## Prerequisites and build

The Code::Blocks project expects GCC, FreeGLUT headers/libraries, and OpenGL/GLU libraries in the MSYS2 UCRT64 environment. From an MSYS2 UCRT64 shell, install the compiler and FreeGLUT if needed:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
```

In Code::Blocks, open `Space_Gems/Space_Gems.cbp`, select the Debug or Release target, and build. The project configuration points to `C:/msys64/ucrt64/include` and `C:/msys64/ucrt64/lib`, and links `opengl32`, `glu32`, and `freeglut`.

Alternatively, from the repository root in PowerShell with MSYS2 UCRT64 installed:

```powershell
New-Item -ItemType Directory -Force Space_Gems\bin\Debug | Out-Null
& 'C:\msys64\ucrt64\bin\g++.exe' -Wall -Wextra -I src `
  src\main.cpp src\Game.cpp src\Renderer.cpp src\Transform2D.cpp `
  src\algorithms\DrawingAlgorithms.cpp src\systems\ColorSystem.cpp `
  -o Space_Gems\bin\Debug\Space_Gems.exe `
  -lopengl32 -lglu32 -lfreeglut
```

Run the resulting executable with:

```powershell
.\Space_Gems\bin\Debug\Space_Gems.exe
```

The build command was verified in the project environment. GCC reports unused callback parameter warnings; it produced the executable without errors.

## Screenshots and demonstration

No screenshots are included because no live game images have been captured for this submission. Capture the start screen, gameplay with all object types and HUD, pause screen, Game Over screen, collision/result examples, and at least two background colour stages from an actual run. The [checklist](docs/Submission-Checklist.md) describes the evidence and a 10-minute demonstration sequence.

## Documentation

- [Project Report](docs/Project-Report.md)
- [Submission Checklist, Verification, and Demonstration Plan](docs/Submission-Checklist.md)
- [Technical Notes](docs/Technical-Notes.md)

## Future improvements

- Add persistent automated tests for collision boundaries and scoring/lives rules.
- Improve collision bounds to follow transformed object geometry more closely.
- Add audio, additional levels, and more varied object patterns.
- Capture and document actual runtime screenshots after visual verification.
