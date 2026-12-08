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
