# Pickagram piece sizes (model space)

The sizes of the 6 meshes in `Blender/pieces.blend`. They come from `Docs/Assignments/A3/shark-pickagram-dimensions.md`.

The meshes are built by `Blender/make-pieces.py`, which also exports them to `assets/`. To rebuild them, run it from the `Blender` folder:

```
"C:\Program Files\Blender Foundation\Blender 5.3\blender.exe" -b -P make-pieces.py
```

## Units and rules

- **1 unit = 1 mm of the real Pickagram.** The 7 pieces together form an 89 × 89 square.
- **The outline is in the X-Y plane.** It is the A2 base shape × 89, listed counter-clockwise when seen from +Z.
- **Corner 0 is at (0, 0, 0).** The object's Location stays 0, 0, 0, and the program places each piece with `T * R`.
- **Depth is along Z and centred.** Each outline vertex has a front at +h and a back at −h. h is the half-depth from the doc:
  - **rim:** 6.5 (13 deep)
  - **middle:** 17 (34 deep)
  - **peak:** 27.5 (55 deep)
- **Sloped faces:** the front and back faces slope because h changes from vertex to vertex.
- **Export settings:**
  - Forward Y, Up Z
  - Normals on, UVs off, Materials off
  - Selected Only

## The 6 meshes

`r = √2`. In the coordinate tables, each vertex is (x, y, h), and the front is at z = +h, the back at z = −h.

### `large-triangle` (pieces 1 and 2)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 6.5 |
| 1 | 89 | 0 | 6.5 |
| 2 | 44.5 | 44.5 | 27.5 |

- Legs 62.93, hypotenuse 89.
- Depth 13 to 55.
- The peak is at the right angle (corner 2).

### `medium-triangle` (piece 7)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 6.5 |
| 1 | 31.47 | 0 | 17 |
| 2 | 62.93 | 0 | 6.5 |
| 3 | 31.47 | 31.47 | 6.5 |

- Legs 44.5, hypotenuse 62.93 (89 / r).
- Depth 13 to 34.
- Corner 1 is the middle of the hypotenuse. The front and back faces fold along the crease from corner 1 to corner 3.

### `small-triangle-center` (piece 4)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 17 |
| 1 | 44.5 | 0 | 17 |
| 2 | 22.25 | 22.25 | 27.5 |

- Legs 31.47, hypotenuse 44.5.
- Depth 34 to 55.
- In the box, its right angle touches the centre.

### `small-triangle-corner` (piece 6)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 6.5 |
| 1 | 44.5 | 0 | 6.5 |
| 2 | 22.25 | 22.25 | 17 |

- Legs 31.47, hypotenuse 44.5.
- Depth 13 to 34.
- In the box, its hypotenuse lies on the rim.

### `square` (piece 5)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 27.5 |
| 1 | 22.25 | 22.25 | 17 |
| 2 | 0 | 44.5 | 6.5 |
| 3 | −22.25 | 22.25 | 17 |

- Sides 31.47, diagonal 44.5.
- Depth 13 to 55.
- Corner 0 is the box centre (the peak), and corner 2 touches the rim.
- **The square is not symmetric:** its rotation in the box must put corner 0 at the centre.

### `parallelogram` (piece 3a)

| Corner | x | y | h |
|---|---|---|---|
| 0 | 0 | 0 | 6.5 |
| 1 | 44.5 | 0 | 6.5 |
| 2 | 66.75 | 22.25 | 17 |
| 3 | 22.25 | 22.25 | 17 |

- Long sides 44.5, short sides 31.47, angles 45° and 135°.
- Depth 13 to 34.
- The long edge from corner 0 to corner 1 lies on the rim.

### `table`

- A flat box from x −267 to 356, y −8.9 to 0, and z −133.5 to 133.5. Its top is at y = 0.
- It is not a Pickagram piece, so it is not centred on corner 0.

## Checks

Each mesh was test-exported with the settings above. The signed volume of each file was positive, so every face points outward. Each volume equals the area × the average depth:

| Mesh | Area | Volume |
|---|---|---|
| large-triangle | 1980.25 | 53466.75 |
| medium-triangle | 990.13 | 19802.50 |
| small-triangle-center | 495.06 | 20297.56 |
| small-triangle-corner | 495.06 | 9901.25 |
| square | 990.13 | 33664.25 |
| parallelogram | 990.13 | 23267.94 |
