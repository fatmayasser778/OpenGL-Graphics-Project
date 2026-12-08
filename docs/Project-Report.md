# Space Gems: Catch the Galaxy

## 1. Introduction

### Project overview

Space Gems: Catch the Galaxy is a 2D interactive arcade game developed as a computer graphics course project. The player moves a spaceship horizontally to collect falling gems and avoid asteroids. The implementation demonstrates classic OpenGL primitives, manually coded raster drawing algorithms, geometric transformations, keyboard and mouse interaction, animation, double buffering, and bitmap text. A time-driven colour system gradually changes the background during active play.

### Motivation and objective

The project applies fundamental graphics concepts in an interactive scene rather than presenting them only as isolated examples. The gameplay objective is to collect blue diamonds and golden stars for points, collect ruby hearts to restore lives, and avoid asteroids. The game ends when the player has no lives remaining.

### Technologies

The game is written in C++ and uses the fixed-function OpenGL API with FreeGLUT. FreeGLUT supplies window creation, the event loop, input callbacks, timer callbacks, and bitmap-font rendering. The Code::Blocks project targets GCC and references the MSYS2 UCRT64 include and library directories at `C:/msys64/ucrt64`.

## 2. Game Concept and Design

The scene uses an orthographic 2D coordinate system spanning approximately -1 to 1 on each axis. A static star-and-streak background sits behind the spaceship and falling objects. The player ship moves along the lower part of the screen. The gem and obstacle centers have fixed horizontal positions; the game updates their vertical positions over time.

| Object | Rendered appearance | Gameplay effect |
| --- | --- | --- |
| Blue diamond | Filled cyan quadrilateral with a line-loop outline | Adds 1 point |
| Ruby heart | Red triangle fan with outline and midpoint-circle highlight | Adds 1 life, up to 10 |
| Golden star | Gold triangle fan with a lighter outline | Adds 5 points |
| Asteroid | Brown polygon with a midpoint-circle crater | Removes 1 life |
| Spaceship | Blue triangle with a Bresenham-drawn detail | Player-controlled |

The player starts with 3 lives; the maximum is 10. Hearts collected at the cap are still consumed but do not increase the count. Hitting an asteroid decrements lives; reaching zero sets the game state to Game Over. A collided object is made inactive to prevent repeated effects, then becomes active again when its falling position passes below the scene and is reset to its spawn height.

**Specification discrepancy:** the supplied project specification requires a maximum of 5 lives, while the inspected implementation defines `MAX_LIVES = 10` in `src/Game.cpp` and displays 10 in both the HUD and start-screen instruction. This report records the actual source behavior. Gameplay code has not been changed; approval is needed before changing the cap to 5.

The game has four states:

1. **Start Screen** shows the title, object guidance, warning, controls, and a click-to-start prompt.
2. **Playing** updates movement and falling objects, processes collisions, and displays the score/lives HUD.
3. **Paused** retains the scene and displays a pause message; gameplay time and colour progression stop advancing.
4. **Game Over** displays the final score and restart prompt.

The implemented difficulty progression is falling speed: it begins at 0.22 scene units per second, increases by 0.012 for each active-game second, and is capped at 0.75. This progression depends on elapsed active play time, not score.

## 3. System Architecture and Code Organization

The project separates game control, drawing, algorithms, transformations, and colour calculation. The active runtime architecture is compact; several empty placeholder files are present in the working source tree, but are not registered in the Code::Blocks project and provide no implementation.

| File or module | Responsibility and key interfaces |
| --- | --- |
| `src/main.cpp` | Calls `glutInit`, requests `GLUT_DOUBLE | GLUT_RGB`, creates a 1000x700 window, initializes the singleton `Game`, and enters `glutMainLoop()`. |
| `src/Game.h`, `src/Game.cpp` | The `Game` singleton owns state, score, lives, positions, object-active flags, timer updates, and callbacks. `initialize()` registers callbacks; `update()` advances the model; `display()` renders and swaps; `handleKeyboard()`, `handleSpecialKey()`, and `handleMouse()` implement interaction; `processCollisions()` applies object effects; `drawScene()` selects state-specific presentation. |
| `src/Renderer.h`, `src/Renderer.cpp` | Static `Renderer` methods draw the background, spaceship, diamond, heart, star, and asteroid. This module uses OpenGL primitives and delegates selected details to the drawing algorithms. |
| `src/algorithms/DrawingAlgorithms.h`, `src/algorithms/DrawingAlgorithms.cpp` | `DrawingAlgorithms::drawBresenhamLine()` and `drawMidpointCircle()` calculate discrete point locations and emit them with `GL_POINTS`. |
| `src/Transform2D.h`, `src/Transform2D.cpp` | `Transform2D::Point` represents a 2D point; `applyMatrix()` multiplies it by a supplied 3x3 matrix and performs homogeneous division, reporting a zero homogeneous coordinate with `std::domain_error`. |
| `src/Collision2D.h` | `Collision2D::Bounds` and `Collision2D::overlaps()` provide an inline axis-aligned bounding-box test. Edge contact counts as overlap. |
| `src/systems/ColorSystem.h`, `src/systems/ColorSystem.cpp` | `ColorSystem::backgroundAt()` maps active-play elapsed time to a smoothly interpolated RGB background colour. |
| `Space_Gems/Space_Gems.cbp` | Defines Debug and Release targets, the GCC toolchain, UCRT64 include/library paths, OpenGL/GLU/FreeGLUT link libraries, and the active source units. |

`src/objects/Asteroid.*`, `Gem.*`, and `Spaceship.*`, plus `src/systems/Animation.*` and `Input.*`, are zero-byte files in the local source tree. They do not define classes or functions, are not registered as project units, and are not required to build the current implementation. Animation and input logic currently reside in `Game.cpp`; object drawing resides in `Renderer.cpp`.

### Execution and rendering flow

`main()` initializes FreeGLUT and creates the window, then calls `Game::instance().initialize()`. Initialization sets the initial projection/model-view matrices, sets the initial clear colour, registers display/input callbacks, records the timer baseline, and schedules the first 16 ms timer. FreeGLUT then dispatches events. The timer callback calls `Game::update()`, which computes a bounded frame delta, updates active gameplay, requests a redraw with `glutPostRedisplay()`, and schedules the next timer. The display callback calls `Game::display()`, which selects the background colour, clears the color buffer, resets the model-view matrix, draws the scene, and calls `glutSwapBuffers()`.

Game logic supplies the current positions and active flags to `Renderer`. Rendering functions draw geometry but do not own score or life changes. Collision processing in `Game` uses `Collision2D` and updates the same object state used by rendering, so a collected or hit object is no longer drawn.

## 4. Implementation of Course Requirements (R1–R7)

### R1 – Drawing Primitives

OpenGL primitive types are used to construct the scene:

- `GL_POINTS`: static background stars in `Renderer::drawBackground()` and calculated pixels from both manual algorithms.
- `GL_LINES`: short background streaks.
- `GL_TRIANGLES`: the spaceship body in `Renderer::drawSpaceship()`.
- `GL_QUADS`: the filled diamond body in `Renderer::drawGem()`.
- `GL_LINE_LOOP`: the diamond outline, heart outline, and star outline.
- `GL_TRIANGLE_FAN`: the filled heart and golden star in `Renderer::drawRubyHeart()` and `Renderer::drawGoldenStar()`.
- `GL_POLYGON`: the asteroid body in `Renderer::drawAsteroid()`.

These are immediate-mode OpenGL primitives (`glBegin`/`glEnd`), not imported image assets. Live gameplay verification and screenshots captured from the running game confirm the rendered scene and primitive-built objects.

### R2 – Manual Drawing Algorithms

`DrawingAlgorithms::drawBresenhamLine()` implements the integer Bresenham line algorithm. It computes absolute horizontal and vertical differences, direction signs, and an accumulated error term. Each iteration plots the current integer coordinate and adjusts one or both axes according to the doubled error until the endpoint is reached. Coordinates are scaled into the scene and passed to `glVertex2f()` inside a `GL_POINTS` block. `Renderer::drawSpaceship()` calls it for a short detail line.

`DrawingAlgorithms::drawMidpointCircle()` uses the midpoint decision parameter, initialized as `1 - radius`. Starting at `(0, radius)`, it advances across one octant, updates the decision term to choose the next pixel, and reflects each point into all eight circle octants. It also plots with `GL_POINTS`. `Renderer::drawRubyHeart()` uses it for the heart highlight and `Renderer::drawAsteroid()` for the crater.

These routines explicitly calculate discrete line/circle points; `GL_LINES`, a line loop, or a built-in circle primitive is not used as a substitute for their algorithmic output. Their integration into the rendered ship detail and heart/asteroid circular details was verified during live gameplay. No separate automated algorithm test suite is committed.

### R3 – Geometric Transformations

The fixed-function OpenGL transformation path appears in `Renderer.cpp`. The spaceship, heart, star, and asteroid drawing methods surround their transformations with `glPushMatrix()` and `glPopMatrix()`. They translate to an object location with `glTranslatef()`, rotate around the z-axis with `glRotatef()`, and scale with `glScalef()`. The stack scope prevents an object's transform from affecting subsequently drawn objects. The star's scale is explicitly the identity `(1, 1, 1)`.

The blue diamond demonstrates a separate manual path. `Renderer::drawGem()` constructs a 3x3 matrix from a 20-degree angle, non-uniform scale factors 0.9 and 0.7, and translation `(x, y)`. For each local diamond vertex `(px, py)`, `drawTransformedVertex()` calls `Transform2D::applyMatrix(matrix, Point{px, py})`; that function multiplies the point's homogeneous coordinate `(px, py, 1)` by the matrix and returns the resulting x/y coordinates. `drawTransformedVertex()` then passes those transformed coordinates to `glVertex2f()`, so the manual matrix is part of the actual diamond rendering path. The matrix has the form:

```text
[ cos(a)sx  -sin(a)sy  tx ]
[ sin(a)sx   cos(a)sy  ty ]
[    0          0       1 ]
```

With column-vector convention, local coordinates are scaled, then rotated, then translated. `applyMatrix()` also divides x and y by the resulting homogeneous w, so it supports a general projective matrix; this scene's matrix is affine and has w = 1. The transformed objects, including the manually transformed diamond, were checked in the live rendered scene.

### R4 – Keyboard Interaction

`Game::initialize()` registers `keyboardCallback` with `glutKeyboardFunc()` and `specialKeyCallback` with `glutSpecialFunc()`. The normal-key callback forwards to `handleKeyboard()`; A and D change the horizontal target while Playing. P toggles Playing/Paused, R resets the score, lives, positions, elapsed time, and object-active flags and then starts Playing, and Escape exits. The special-key callback handles left and right arrows with the same movement step as A/D. The ship target is clamped between -0.85 and 0.85.

Movement changes a target rather than teleporting the ship. `Game::update()` eases the current position toward that target. The start screen also describes the keyboard controls. Keyboard interaction was exercised during live gameplay verification.

### R5 – Mouse Interaction

`Game::initialize()` registers `mouseCallback` through `glutMouseFunc()`. `Game::handleMouse()` responds only to a left-button-down event: from Start Screen or Game Over it resets and starts play; from Paused it resumes. Mouse x/y coordinates are accepted by the callback but not used, so clicking anywhere in the window has the same state effect. No mouse-based ship steering is implemented. Mouse interaction and its supported state transitions were exercised live.

### R6 – Animation

`Game::initialize()` schedules `timerCallback` after 16 ms with `glutTimerFunc()`. `Game::update()` obtains elapsed milliseconds from `glutGet(GLUT_ELAPSED_TIME)`, converts them to seconds, clamps negative values to zero and large deltas to 0.05 seconds, and updates gameplay only in Playing. The blue diamond, heart, star, and asteroid fall at the same time-dependent speed. When an object's y coordinate is below -1.25, it is returned to its spawn height and activated again. The ship moves smoothly toward the keyboard-selected x target. Falling speed increases with elapsed active play and stops increasing at 0.75. Each update calls `glutPostRedisplay()` and reschedules the timer, including when paused; the paused state does not advance game positions or active time.

In `main.cpp`, `glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB)` requests a color buffer and double buffering. In a double-buffered window, rendering is directed to a back buffer while the front buffer is displayed. The completed frame becomes visible when `Game::display()` calls `glutSwapBuffers()`. Presenting complete frames avoids exposing intermediate drawing operations and reduces flicker. The timer's `glutPostRedisplay()` requests display work; the display callback renders the next frame and swaps it. Falling objects, smooth ship movement, and animation during gameplay were verified live.

### R7 – Text Rendering

`Game::drawScene()` selects `GLUT_BITMAP_TIMES_ROMAN_24` and sends UI strings to `Game::drawCenteredText()`. The latter calculates text width with `glutBitmapLength()`, positions the raster start at the horizontal center, and draws each character using `glutBitmapCharacter()`. For bold emphasis, it draws a second pass shifted one window pixel to the right. Text positions and colors are configured in normalized scene coordinates.

- **Start Screen:** title, collection guidance, contrasting asteroid warning, heart/life information, controls, and click-to-start prompt.
- **Playing:** centered score/lives HUD and keyboard-control reminder.
- **Paused:** PAUSED message and resume instruction.
- **Game Over:** game-over label, final score, and restart instruction.

These strings are state-specific in `Game::drawScene()`. Font appearance, placement, and state-specific messages were visually verified during gameplay; screenshots were captured from the running game.

### Requirement summary

| Requirement | Implementation | Source files | Verification status |
| --- | --- | --- | --- |
| R1 – Drawing Primitives | Seven immediate-mode primitive types form background, objects, outlines, and detail geometry. | `src/Renderer.cpp`, `src/algorithms/DrawingAlgorithms.cpp` | Source/build and rendered scene verified live; screenshots captured |
| R2 – Manual Drawing Algorithms | Bresenham line and midpoint circle emit calculated point vertices. | `src/algorithms/DrawingAlgorithms.cpp`, `src/Renderer.cpp` | Source/build and visual integration verified live; no separate automated algorithm suite |
| R3 – Geometric Transformations | OpenGL matrix-stack transforms plus manually applied 3x3 homogeneous matrix. | `src/Renderer.cpp`, `src/Transform2D.cpp` | Source/build and transformed scene verified live |
| R4 – Keyboard Interaction | Normal and special callbacks support movement, pause, reset, and exit. | `src/Game.cpp` | Interactive behavior exercised live |
| R5 – Mouse Interaction | Left click starts/restarts or resumes, depending on state. | `src/Game.cpp` | Interactive behavior exercised live |
| R6 – Animation | Timer-driven falling and ship movement; double-buffered rendering. | `src/main.cpp`, `src/Game.cpp` | Animation verified during live gameplay |
| R7 – Text Rendering | GLUT bitmap text shows state-specific messages and HUD. | `src/Game.cpp` | State-specific text visually verified; screenshots captured |

## 5. Advanced Feature: Dynamic Colour System

The dynamic colour system changes the galaxy background during active gameplay, creating a gradual visual progression without external images. `Game::update()` increments `elapsedGameTime` only in Playing. `Game::display()` calls `ColorSystem::backgroundAt(elapsedGameTime)` each frame and passes its RGB result to `glClearColor()` before clearing the color buffer. The same system supplies the initial clear colour during initialization.

`ColorSystem.cpp` defines stages at 0 seconds (midnight blue, `(0.02, 0.02, 0.12)`), 20 seconds (purple, `(0.10, 0.02, 0.18)`), 40 seconds (blue, `(0.01, 0.08, 0.24)`), 60 seconds (teal, `(0.015, 0.16, 0.20)`), and 80 seconds (the initial colour again). The cycle is 80 seconds; `std::fmod()` wraps elapsed time into that cycle. Negative input is clamped to zero.

For two adjacent stages `C1` and `C2`, the code computes a normalized interval factor `u` in `[0, 1]`, then transforms it with smoothstep:

```text
t = u * u * (3 - 2u)
C(t) = C1 + (C2 - C1) * t
```

The final RGB interpolation is linear with respect to the eased factor `t`; the easing makes the rate of change gentle near each stage boundary. The last stage matches the first, so wrapping does not introduce a colour discontinuity. Since only Playing advances `elapsedGameTime`, pause freezes the transition. Verify by observing several points in the cycle during a sufficiently long run and comparing the displayed background with the stage values.

## 6. Implementation Considerations

Several graphics concerns are directly reflected in the code:

- **Coordinate mapping:** OpenGL uses normalized scene coordinates, while the manual raster algorithms step through integer coordinates and scale those coordinates before plotting.
- **Transform isolation:** OpenGL matrix-stack scopes prevent translation, rotation, and scaling from leaking between rendered objects. The diamond's CPU-side transform keeps its manual matrix demonstration distinct.
- **Animation timing:** Delta time is derived from elapsed milliseconds and capped, limiting large motion changes after a delayed callback. Ship input uses a target position and interpolation rather than immediate jumps.
- **Collision response:** Axis-aligned bounds provide a compact overlap test. Active flags ensure one collision does not repeatedly score or reduce lives while the object overlaps the ship; reset-on-fall restores the object.
- **State management:** An enum distinguishes the four screen/game modes, and update/render paths branch on that state.
- **Smooth presentation:** Double buffering and stage interpolation reduce flickering and abrupt background changes.
- **Module scope:** Current drawing and input/animation behavior is in `Renderer.cpp` and `Game.cpp`; empty placeholder modules are not represented as implemented subsystems.

These are implementation characteristics, not claims about undocumented development history.

## 7. Testing and Verification

### Performed

- A fresh build was run from the repository root using MSYS2 UCRT64 GCC, compiling the six source translation units registered in the project configuration and linking `opengl32`, `glu32`, and `freeglut`. The executable was produced successfully. GCC reported unused-parameter warnings in GLUT callbacks and `Game::update()`; there were no build errors.
- Focused logic checks from the development work covered collision overlap boundaries, one-time object processing, score/life effects, the 3/10 life boundaries, reset, and background interpolation and cycle wrap. These checks are not a committed automated test suite.
- Source inspection verified callback registration, object update flow, game-state branches, primitive calls, algorithm integration, transform application, color selection, and buffer swapping.
- The project owner confirmed that live gameplay verification, interactive tests, and screenshot capture from the running game have been completed. The evidence covers the start screen, gameplay and HUD, all object types, pause and Game Over screens, collision/result examples, and multiple dynamic background colour stages.
- Keyboard and mouse interactions, gameplay rendering, animation, and state-specific UI were verified during live play. The manual drawing algorithms and transformations were also checked as integrated features in the rendered scene; the algorithm routines have no separate automated test suite.

There is no committed automated test suite or test target in the Code::Blocks project. The focused logic checks were performed during development and are not maintained as automated repository tests.

## 8. Conclusion

Space Gems combines a playable 2D scene with introductory computer graphics techniques. Its source demonstrates immediate-mode drawing primitives, manual Bresenham and midpoint algorithms, OpenGL and homogeneous-matrix transformations, keyboard and mouse callbacks, timer-driven motion, collision-driven scoring and lives, GLUT bitmap text, and smoothly interpolated background colours. The current build is successful, and live gameplay, interactive behaviour, and screenshot evidence have been verified for the final submission.

Reasonable future work includes automated tests for game rules, collision bounds that more closely match transformed geometry, additional levels and object patterns, and recorded screenshots or demonstration footage captured from an actual run.

## 9. References

The following references are useful for the APIs and algorithms discussed. The source repository does not record that any one reference was used during implementation; these are provided for technical verification and further reading.

1. Khronos Group, *OpenGL 2.1 Reference Pages*. https://registry.khronos.org/OpenGL-Refpages/gl2.1/
2. FreeGLUT Project, *FreeGLUT API Documentation*. https://freeglut.sourceforge.net/docs/api.php
3. Bresenham, J. E. (1965). “Algorithm for Computer Control of a Digital Plotter.” *IBM Systems Journal*, 4(1), 25–30.
4. Bresenham, J. E. (1977). “A Linear Algorithm for Incremental Digital Display of Circular Arcs.” *Communications of the ACM*, 20(2), 100–106.