# Submission Verification and Demonstration Checklist

## 1. Screenshot evidence checklist

Capture these images from the real running game. The repository currently contains no captured game screenshots, so the entries below are requirements, not completed evidence. Do not substitute mockups or source-code screenshots for gameplay evidence.

- [ ] **Start Screen:** title, instructions, asteroid warning, and click-to-start prompt.
- [ ] **Gameplay overview:** spaceship, all currently visible object types, score/lives HUD, and control reminder.
- [ ] **Spaceship and objects:** a clear frame showing the ship, blue diamond, ruby heart, golden star, and asteroid; use more than one frame if their spawn timing prevents a single clear composition.
- [ ] **Collection effects:** before/after evidence for a blue diamond (+1) and golden star (+5).
- [ ] **Life effects:** heart collection and asteroid hit; show life count before/after where possible.
- [ ] **Paused state:** PAUSED message and resume instruction.
- [ ] **Game Over:** final score and restart prompt after lives reach zero.
- [ ] **Dynamic background:** at least two actual gameplay frames from different colour stages. Record approximate active-play times if practical.
- [ ] **Graphics techniques:** close, readable evidence of the manually plotted ship detail and the heart/asteroid circular details, plus transformed object geometry.

Suggested filenames after capture: `docs/screenshots/start-screen.png`, `gameplay.png`, `paused.png`, `game-over.png`, and `background-stage-*.png`. Add only real screenshots. The screenshot folder is intentionally not created until image files exist.

## 2. Ten-minute demonstration plan

| Time | Section and on-screen action | Technical points |
| --- | --- | --- |
| 0:00–0:45 | Introduce the title screen and project objective. | C++, OpenGL, FreeGLUT, and the course-project scope. |
| 0:45–2:00 | Start play; move left/right with A/D and arrow keys. | `Game` callbacks, target-based movement, and the spaceship drawing primitive. |
| 2:00–3:00 | Point out the blue diamond, heart, star, asteroid, score, and lives. | Reusable `Renderer` functions and the game rules. |
| 3:00–4:00 | Show a collision or collection if one occurs naturally; otherwise use the code view to explain the response. | AABB overlap in `Collision2D::overlaps()`, active flags, one-time processing, and score/life updates in `Game::processCollisions()`. Do not claim a live response unless it is observed. |
| 4:00–5:00 | Show ship detail and object circular details, then inspect the algorithm source. | Bresenham error stepping and midpoint-circle symmetry; both plot calculated coordinates using `GL_POINTS`. |
| 5:00–6:00 | Show the diamond and one OpenGL-transformed object; use the source view if the manual matrix is not visually distinguishable. | `glTranslatef`, `glRotatef`, `glScalef`, matrix stack isolation, and `Transform2D::applyMatrix()`. |
| 6:00–7:00 | Let objects fall and show smoothed ship movement. | 16 ms GLUT timer, bounded delta, active-time speed increase, redisplay, double buffer, and swap. |
| 7:00–7:45 | Pause and resume using P or a left click. | State transitions and freeze of gameplay/color time while paused. |
| 7:45–8:30 | Show the HUD and identify state-specific text; use code to point out `glutBitmapCharacter()`. | Bitmap font selection, centered text width, bolding pass, and screen-state messaging. |
| 8:30–9:15 | Compare background stages captured from the game or wait for a later stage. | Active-game elapsed time, stage intervals, smoothstep easing, and RGB interpolation. Do not imply the cycle has been visually observed if it has not. |
| 9:15–10:00 | Summarize architecture, report verification limits, and list future work. | Separation across Game, Renderer, algorithms, Transform2D, Collision2D, and ColorSystem; disclose remaining live verification. |

The falling objects may not align to show every technique within ten minutes. Prepare screenshots only after capturing them from the application, and use source code for an explanation rather than simulating a result.

## 3. Requirement verification matrix

| Requirement | Exact implementation locations | Evidence currently available | Remaining demonstration/evidence |
| --- | --- | --- | --- |
| R1 – Drawing Primitives | `src/Renderer.cpp`: `drawBackground()`, `drawSpaceship()`, `drawGem()`, `drawRubyHeart()`, `drawGoldenStar()`, `drawAsteroid()`; `src/algorithms/DrawingAlgorithms.cpp`: both algorithms use `GL_POINTS`. | Source inspected and full game build succeeded. | Capture gameplay showing the actual rendered primitives. |
| R2 – Manual Drawing Algorithms | `src/algorithms/DrawingAlgorithms.cpp`: `DrawingAlgorithms::drawBresenhamLine()`, `DrawingAlgorithms::drawMidpointCircle()`; calls from `src/Renderer.cpp`: `drawSpaceship()`, `drawRubyHeart()`, `drawAsteroid()`. | Source inspected and full game build succeeded; the algorithm output was not independently runtime-tested. No persistent automated test target exists. | Capture visible algorithm details and demonstrate them from a live window. |
| R3 – Geometric Transformations | `src/Renderer.cpp`: `drawSpaceship()`, `drawGem()`, `drawRubyHeart()`, `drawGoldenStar()`, `drawAsteroid()`, and internal `drawTransformedVertex()`; `src/Transform2D.cpp`: `Transform2D::applyMatrix()`. | Source inspected and full game build succeeded. | Capture transformed objects; explain the CPU-applied matrix with source if visually subtle. |
| R4 – Keyboard Interaction | `src/Game.cpp`: `Game::initialize()`, `keyboardCallback()`, `specialKeyCallback()`, `handleKeyboard()`, `handleSpecialKey()`, and `update()`. | Callback registration and branches inspected. | Exercise A/D, arrows, P, R, and ESC in a live window. |
| R5 – Mouse Interaction | `src/Game.cpp`: `Game::initialize()`, `mouseCallback()`, `handleMouse()`. | Callback registration and branches inspected; click coordinates are ignored. | Exercise start, pause-resume, and restart clicks in a live window. |
| R6 – Animation | `src/main.cpp`: `main()` requests `GLUT_DOUBLE`; `src/Game.cpp`: `initialize()`, `timerCallback()`, `update()`, `display()`. | Source inspected and full game build succeeded; live animation was not visually verified. | Confirm falling, easing, pause freeze, and flicker-free presentation visually. |
| R7 – Text Rendering | `src/Game.cpp`: `drawScene()`, `drawCenteredText()`; calls `glutBitmapLength()` and `glutBitmapCharacter()`. | Source inspected and full game build succeeded. | Capture all screen states and verify text legibility/placement. |
| Dynamic Colour System | `src/systems/ColorSystem.cpp`: `ColorSystem::backgroundAt()`; `src/Game.cpp`: `initialize()`, `display()`, and `update()`. | Stage values and interpolation logic inspected; focused interpolation/wrap checks were performed during development. | Capture at least two distinct runtime stages and verify pause freezes the transition. |

**Current overall status:** source-level requirement paths are present, and the game compiles. The application window was not targetable during the recent live test attempt, so visual screenshots and end-to-end keyboard/mouse verification remain outstanding. A successful build is not a substitute for live verification.

**Life-cap specification discrepancy:** the supplied requirement says maximum 5, while `src/Game.cpp` sets `MAX_LIVES = 10` (also shown in the HUD/start-screen text). The report and README describe the implementation's current value. Confirm whether to change the source to 5 before submission; no gameplay code was changed.

## 4. Packaging and repository checks

- [x] Code::Blocks project file is present at `Space_Gems/Space_Gems.cbp`.
- [x] The project registers the six C++ translation units needed by the current build: `main.cpp`, `Game.cpp`, `Renderer.cpp`, `Transform2D.cpp`, `DrawingAlgorithms.cpp`, and `ColorSystem.cpp`.
- [x] A fresh MSYS2 UCRT64 GCC build succeeded; it produced `Space_Gems/bin/Debug/Space_Gems.exe` with unused-parameter warnings and no errors.
- [x] `.gitignore` ignores executables, object files, temporary files, and common Code::Blocks generated files.
- [x] Project documentation links use repository-relative paths.
- [x] The ZIP archive is prepared from README, documentation, source, `.gitignore`, and Code::Blocks configuration; generated binaries and local `.vscode` files are excluded.
- [ ] Capture actual screenshots and add them to the archive only after verification.
- [ ] Run the executable on the final demonstration machine and complete the live interaction checklist.

The zero-byte files under `src/objects/` and `src/systems/Animation.*` and `Input.*` are unregistered placeholders. They are not required by the active Code::Blocks build and are excluded from the curated archive.

The local `.vscode/launch.json` change and untracked `.vscode/tasks.json` are unrelated workspace files and are intentionally excluded. They have been left untouched.
