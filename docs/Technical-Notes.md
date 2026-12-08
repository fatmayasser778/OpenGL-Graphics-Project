# 2D transformations

The renderer demonstrates two transformation paths:

- The spaceship and asteroid use the OpenGL model-view matrix. Each object
  saves the matrix with `glPushMatrix`, translates to its scene position, then
  rotates and scales before drawing. `glPopMatrix` restores the previous matrix
  so these changes do not affect later objects.
- The gem uses a manually composed 3x3 homogeneous matrix. Its rows encode
  rotation, non-uniform scaling, and translation; `Transform2D::applyMatrix`
  multiplies each local vertex (with an implicit homogeneous coordinate of 1)
  to produce its rendered position.

The manual matrix uses column-vector ordering: local points are scaled, then
rotated, then translated.

## Rendered game objects

The scene uses OpenGL primitive geometry for the spaceship, blue diamond, ruby
heart, golden star, and asteroid. The heart and star are built from triangle
fans with line-loop outlines; the asteroid uses a polygon and a crater drawn
with the midpoint circle algorithm. The spaceship detail uses Bresenham's line
algorithm. Objects are positioned and transformed independently so their
rendering does not leak matrix changes to other objects.

## Animation and controls

The GLUT timer updates falling positions and eases the spaceship toward its
keyboard-selected horizontal target. Frame delta is capped to avoid large
position jumps after a delayed frame. All collectibles and asteroids respawn
above the scene when they leave the bottom; their falling speed increases with
active play time up to a limit. Animation pauses with the game and resets with
`R`. The display uses `GLUT_DOUBLE` and `glutSwapBuffers` to avoid flicker.

## Collision detection

The game compares axis-aligned bounds for the spaceship and each falling
object; touching edges count as a collision. A hit disables that object until
it falls off-screen and respawns, preventing repeated scoring or life loss.
Blue diamonds add one point, golden stars add five, ruby hearts grant a life,
and asteroids remove a life. Losing the final life ends the game.

The player starts with 3 lives and can hold at most 10. Hearts collected at
the cap are still removed but do not increase the life count.

The supplied project specification states a maximum of 5 lives, but the
current implementation uses `MAX_LIVES = 10` and displays 10. This note
describes the source as written; confirm whether the gameplay cap should be
changed before submission.

## Interface states

The interface uses four explicit states: Start Screen, Playing, Paused, and
Game Over. Clicking or pressing `R` starts/restarts play; `P` or a click
resumes from pause; losing all lives enters Game Over. The start screen lists
movement and game controls, the playing HUD shows score and lives, and the
Game Over screen shows the final score. UI lines are horizontally centered
and use 24-pixel bitmap text with a bolding pass; warnings use a contrasting
color. Text is rendered with `glutBitmapCharacter`.

## Dynamic background colours

The background cycles through midnight blue, purple, blue, and teal colour
stages based on active gameplay time. `ColorSystem::backgroundAt` smoothly
interpolates between stages with eased transitions; the cycle returns to its
starting colour without a sudden jump. Pausing the game also pauses the colour
progression.
