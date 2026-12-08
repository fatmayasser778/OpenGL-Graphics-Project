# Submission Verification and Demonstration Checklist

## 1. Screenshot evidence checklist

Screenshots and a gameplay screen recording were captured from the running game. The owner confirmed that the final live gameplay and interactive checks are complete.

**Shared evidence:** [Space Gems gameplay video and start-screen photo (Google Drive)](https://drive.google.com/drive/folders/1ByX7XLNO4MQqPtx9bPZhcnSJqWaKVVht?usp=drive_link)

- [x] **Start Screen:** title, instructions, asteroid warning, and click-to-start prompt.
- [x] **Gameplay overview:** spaceship, all currently visible object types, score/lives HUD, and control reminder.
- [x] **Spaceship and objects:** a clear frame showing the ship, blue diamond, ruby heart, golden star, and asteroid; use more than one frame if their spawn timing prevents a single clear composition.
- [x] **Collection effects:** before/after evidence for a blue diamond (+1) and golden star (+5).
- [x] **Life effects:** heart collection and asteroid hit; show life count before/after where possible.
- [x] **Paused state:** PAUSED message and resume instruction.
- [x] **Game Over:** final score and restart prompt after lives reach zero.
- [x] **Dynamic background:** at least two actual gameplay frames from different colour stages. Record approximate active-play times if practical.
- [x] **Graphics techniques:** close, readable evidence of the manually plotted ship detail and the heart/asteroid circular details, plus transformed object geometry.

The linked media is hosted externally and is not embedded in the repository or source-only ZIP archive.

## 2. Ten-minute demonstration plan

| Time | Section and on-screen action | Technical points |
| --- | --- | --- |
| 0:00–0:45 | Introduce the title screen and project objective. | C++, OpenGL, FreeGLUT, and the course-project scope. |
| 0:45–2:00 | Start play; move left/right with A/D and arrow keys. | `Game` callbacks, target-based movement, and the spaceship drawing primitive. |
| 2:00–3:00 | Point out the blue diamond, heart, star, asteroid, score, and lives. | Reusable `Renderer` functions and the game rules. |
| 3:00–4:00 | Show a collision or collection from gameplay or the captured evidence. | AABB overlap in `Collision2D::overlaps()`, active flags, one-time processing, and score/life updates in `Game::processCollisions()`. |
| 4:00–5:00 | Show ship detail and object circular details, then inspect the algorithm source. | Bresenham error stepping and midpoint-circle symmetry; both plot calculated coordinates using `GL_POINTS`. |
| 5:00–6:00 | Show the diamond and one OpenGL-transformed object; use the source view if the manual matrix is not visually distinguishable. | `glTranslatef`, `glRotatef`, `glScalef`, matrix stack isolation, and `Transform2D::applyMatrix()`. |
| 6:00–7:00 | Let objects fall and show smoothed ship movement. | 16 ms GLUT timer, bounded delta, active-time speed increase, redisplay, double buffer, and swap. |
| 7:00–7:45 | Pause and resume using P or a left click. | State transitions and freeze of gameplay/colour time while paused. |
| 7:45–8:30 | Show the HUD and identify state-specific text; use code to point out `glutBitmapCharacter()`. | Bitmap font selection, centered text width, bolding pass, and screen-state messaging. |
| 8:30–9:15 | Compare the captured background stages. | Active-game elapsed time, stage intervals, smoothstep easing, and RGB interpolation. |
| 9:15–10:00 | Summarize architecture, report verification status, and list future work. | Separation across Game, Renderer, algorithms, Transform2D, Collision2D, and ColorSystem; note the unresolved life-cap specification discrepancy. |

The falling objects may not align to show every technique in a single frame. Use the captured evidence and source code to support the demonstration; do not substitute mockups for game footage.

## 3. Requirement verification matrix

| Requirement | Exact implementation locations | Verification status |
| --- | --- | --- |
| R1 – Drawing Primitives | `src/Renderer.cpp`: `drawBackground()`, `drawSpaceship()`, `drawGem()`, `drawRubyHeart()`, `drawGoldenStar()`, `drawAsteroid()`; `src/algorithms/DrawingAlgorithms.cpp`: both algorithms use `GL_POINTS`. | Source/build and rendered scene verified live; evidence captured. |
| R2 – Manual Drawing Algorithms | `src/algorithms/DrawingAlgorithms.cpp`: `DrawingAlgorithms::drawBresenhamLine()`, `DrawingAlgorithms::drawMidpointCircle()`; calls from `src/Renderer.cpp`: `drawSpaceship()`, `drawRubyHeart()`, `drawAsteroid()`. | Visual integration verified during live gameplay; no separate automated algorithm test suite. |
| R3 – Geometric Transformations | `src/Renderer.cpp`: `drawSpaceship()`, `drawGem()`, `drawRubyHeart()`, `drawGoldenStar()`, `drawAsteroid()`, and internal `drawTransformedVertex()`; `src/Transform2D.cpp`: `Transform2D::applyMatrix()`. | OpenGL and manual matrix transformations verified in the rendered scene. |
| R4 – Keyboard Interaction | `src/Game.cpp`: `Game::initialize()`, `keyboardCallback()`, `specialKeyCallback()`, `handleKeyboard()`, `handleSpecialKey()`, and `update()`. | Interactive keyboard testing completed. |
| R5 – Mouse Interaction | `src/Game.cpp`: `Game::initialize()`, `mouseCallback()`, `handleMouse()`. | Interactive mouse/state-transition testing completed; click coordinates are ignored by design. |
| R6 – Animation | `src/main.cpp`: `main()` requests `GLUT_DOUBLE`; `src/Game.cpp`: `initialize()`, `timerCallback()`, `update()`, `display()`. | Falling animation, ship movement, and pause behaviour verified live. |
| R7 – Text Rendering | `src/Game.cpp`: `drawScene()`, `drawCenteredText()`; calls `glutBitmapLength()` and `glutBitmapCharacter()`. | State-specific text visually verified in the captured game screens. |
| Dynamic Colour System | `src/systems/ColorSystem.cpp`: `ColorSystem::backgroundAt()`; `src/Game.cpp`: `initialize()`, `display()`, and `update()`. | Multiple runtime colour stages captured; pause behaviour verified. |

**Current overall status:** source inspection, a fresh build, live gameplay verification, interactive testing, and screenshot capture are complete. The shared Drive folder above contains the gameplay video and start-screen photo.

**Life-cap specification discrepancy:** the supplied requirement says maximum 5, while `src/Game.cpp` sets `MAX_LIVES = 10` (also shown in the HUD/start-screen text). This mismatch remains unresolved and is documented as implemented; no gameplay code was changed.

## 4. Packaging and repository checks

- [x] Code::Blocks project file is present at `Space_Gems/Space_Gems.cbp`.
- [x] The project registers the six C++ translation units needed by the current build: `main.cpp`, `Game.cpp`, `Renderer.cpp`, `Transform2D.cpp`, `DrawingAlgorithms.cpp`, and `ColorSystem.cpp`.
- [x] A fresh MSYS2 UCRT64 GCC build succeeded; it produced `Space_Gems/bin/Debug/Space_Gems.exe` with unused-parameter warnings and no errors.
- [x] `.gitignore` ignores executables, object files, temporary files, and common Code::Blocks generated files.
- [x] Project documentation links use repository-relative paths.
- [x] The ZIP archive is prepared from README, documentation, source, `.gitignore`, and Code::Blocks configuration; generated binaries and local `.vscode` files are excluded.
- [x] Capture actual screenshots and gameplay video from the running game; share the evidence folder above. The ZIP remains source-only.
- [x] Run the executable on the final demonstration machine and complete the live interaction checklist.

The zero-byte files under `src/objects/` and `src/systems/Animation.*` and `Input.*` are unregistered placeholders. They are not required by the active Code::Blocks build and are excluded from the curated archive.

The local `.vscode/launch.json` change and untracked `.vscode/tasks.json` are unrelated workspace files and are intentionally excluded. They have been left untouched.
