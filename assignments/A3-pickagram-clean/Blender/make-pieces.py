# make-pieces.py - builds the 6 Pickagram pieces and the table in Blender,
# saves pieces.blend and exports every object to ../assets/<name>.obj
#
# Run it from this folder (Blender does not open a window):
#   "C:\Program Files\Blender Foundation\Blender 5.3\blender.exe" -b -P make-pieces.py
#
# Sizes: see docs/PIECE-SIZES.md (89 = side of the Tangram square).

import bpy
import math
import os

HERE = os.path.dirname(os.path.abspath(__file__))  # the Blender folder
ASSETS = os.path.join(HERE, "..", "assets")

################################################################## SIZES

RIM = 6.5               # half the depth at the rim    (13 deep)
MID = 17.0              # half the depth halfway       (34 deep)
PEAK = 27.5             # half the depth at the centre (55 deep)
L = 89 / math.sqrt(2)   # long side of the medium triangle (62.93)

################################################################## PIECES
#
# Each piece: name, corners (x, y, half-depth) and the faces of its front side.
# Corners go counter-clockwise (seen from +z) and corner 0 is at (0, 0).
# The front side is at z = +half-depth, the back side at z = -half-depth.

PIECES = [
    ["large-triangle",
     [(0, 0, RIM), (89, 0, RIM), (44.5, 44.5, PEAK)],
     [[0, 1, 2]]],
    ["small-triangle-center",
     [(0, 0, MID), (44.5, 0, MID), (22.25, 22.25, PEAK)],
     [[0, 1, 2]]],
    ["small-triangle-corner",
     [(0, 0, RIM), (44.5, 0, RIM), (22.25, 22.25, MID)],
     [[0, 1, 2]]],
    ["medium-triangle",  # corner 1 = middle of the long side; the front folds along 1-3
     [(0, 0, RIM), (L / 2, 0, MID), (L, 0, RIM), (L / 2, L / 2, RIM)],
     [[0, 1, 3], [1, 2, 3]]],
    ["square",  # corner 0 = the peak (centre of the box)
     [(0, 0, PEAK), (22.25, 22.25, MID), (0, 44.5, RIM), (-22.25, 22.25, MID)],
     [[0, 1, 2, 3]]],
    ["parallelogram",
     [(0, 0, RIM), (44.5, 0, RIM), (66.75, 22.25, MID), (22.25, 22.25, MID)],
     [[0, 1, 2, 3]]],
]

################################################################## HELPERS

def make_object(name, vertices, faces):
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(vertices, [], faces)
    mesh.update()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.scene.collection.objects.link(obj)


def make_piece(name, corners, front_faces):
    n = len(corners)

    vertices = []
    for x, y, h in corners:   # back side:  vertices 0 .. n-1
        vertices.append((x, y, -h))
    for x, y, h in corners:   # front side: vertices n .. 2n-1
        vertices.append((x, y, h))

    faces = []
    for face in front_faces:  # front, facing +z
        front = []
        for i in face:
            front.append(n + i)
        faces.append(front)
    for face in front_faces:  # back, reversed so it faces -z
        back = list(face)
        back.reverse()
        faces.append(back)
    for i in range(n):        # side walls, facing outwards
        j = (i + 1) % n
        faces.append([i, j, n + j, n + i])

    make_object(name, vertices, faces)


def make_table():
    # A flat box with its top at y = 0 (the program's "up" is y, so in
    # Blender, where "up" is z, the table looks like a wall).
    x0, x1 = -267.0, 356.0  # 7 squares long
    y0, y1 = -8.9, 0.0      # 0.1 square thick
    z0, z1 = -133.5, 133.5  # 3 squares deep
    vertices = [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
                (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)]
    faces = [[0, 3, 2, 1],  # back   (-z)
             [4, 5, 6, 7],  # front  (+z)
             [0, 1, 5, 4],  # bottom (-y)
             [3, 7, 6, 2],  # top    (+y)
             [0, 4, 7, 3],  # left   (-x)
             [1, 2, 6, 5]]  # right  (+x)
    make_object("table", vertices, faces)


def export_obj(obj):
    # Forward Y + Up Z = no axis change: the numbers go to the file as they are.
    bpy.ops.object.select_all(action='DESELECT')
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.wm.obj_export(filepath=os.path.join(ASSETS, obj.name + ".obj"),
                          export_selected_objects=True,
                          forward_axis='Y', up_axis='Z',
                          export_normals=True, export_triangulated_mesh=True,
                          export_uv=False, export_materials=False)

################################################################## MAIN

bpy.ops.wm.read_factory_settings(use_empty=True)   # start from an empty scene
bpy.context.scene.unit_settings.system = 'NONE'    # plain numbers, no metres

for piece in PIECES:
    make_piece(piece[0], piece[1], piece[2])
make_table()

for obj in bpy.data.objects:
    export_obj(obj)

bpy.ops.wm.save_as_mainfile(filepath=os.path.join(HERE, "pieces.blend"))
