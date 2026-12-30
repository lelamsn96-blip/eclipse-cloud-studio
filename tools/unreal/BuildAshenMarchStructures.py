"""
ECLIPSE — Ashen March caves, tunnel, hamlet shells, and collapsed crossing.
Run inside Unreal Editor after BuildAshenMarchTerrainPass.py.

Creates a first-pass modular collision greybox from Engine BasicShapes.
It is not final architecture, a Landscape cave boolean, or a validated route.
All generated actors carry one owned tag; rerunning removes only those actors.
"""

import math
import unreal

OWN_TAG = unreal.Name("ECLIPSE_AshenMarch_Structures")
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"
CYLINDER_PATH = "/Engine/BasicShapes/Cylinder.Cylinder"
SPHERE_PATH = "/Engine/BasicShapes/Sphere.Sphere"


def mark(actor, label):
    actor.set_actor_label(label)
    if OWN_TAG not in actor.tags:
        actor.tags.append(OWN_TAG)
    return actor


def spawn_piece(mesh, label, center, size, yaw=0.0, pitch=0.0, roll=0.0):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(float(center[0]), float(center[1]), float(center[2])),
        unreal.Rotator(float(pitch), float(yaw), float(roll))
    )
    if not actor:
        raise RuntimeError("Could not spawn structure piece: " + label)
    actor.static_mesh_component.set_static_mesh(mesh)
    actor.set_actor_scale3d(unreal.Vector(
        float(size[0]) / 100.0,
        float(size[1]) / 100.0,
        float(size[2]) / 100.0
    ))
    return mark(actor, label)


def box(cube, label, center, size, yaw=0.0):
    return spawn_piece(cube, label, center, size, yaw)


def remove_previous():
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags:
            actor.destroy_actor()


def build_hamlet(cube):
    # Five simple ruined house shells around the Hamlet anchor. Door gaps are
    # intentionally left between wall segments; these are not furnished interiors.
    houses = [
        ("Northwest", (-6400, 2050, 300), 0.0),
        ("North", (-5200, 2550, 300), 12.0),
        ("East", (-4100, 1250, 300), -8.0),
        ("South", (-5200, 250, 300), 4.0),
        ("West", (-6500, 850, 300), -14.0),
    ]
    for name, (x, y, z), yaw in houses:
        # 900 x 760 footprint, 420-high walls; front faces roughly south.
        box(cube, "AM Hamlet {} House Floor".format(name), (x, y, z - 205), (1050, 900, 40), yaw)
        box(cube, "AM Hamlet {} Rear Wall".format(name), (x, y + 430, z + 20), (1050, 55, 440), yaw)
        box(cube, "AM Hamlet {} Left Wall".format(name), (x - 500, y, z + 20), (55, 900, 440), yaw)
        box(cube, "AM Hamlet {} Right Wall".format(name), (x + 500, y, z + 20), (55, 900, 440), yaw)
        # Split front wall leaves a 300 cm doorway opening.
        box(cube, "AM Hamlet {} Front Left".format(name), (x - 350, y - 430, z + 20), (350, 55, 440), yaw)
        box(cube, "AM Hamlet {} Front Right".format(name), (x + 350, y - 430, z + 20), (350, 55, 440), yaw)
        # Two roof slabs meet loosely at a ridge; visual blockout only.
        box(cube, "AM Hamlet {} Roof A".format(name), (x - 235, y, z + 285), (600, 1000, 55), yaw - 18.0)
        box(cube, "AM Hamlet {} Roof B".format(name), (x + 235, y, z + 285), (600, 1000, 55), yaw + 18.0)


def build_toll_tunnel(cube, cylinder):
    # Old Toll Tunnel near its documented far-side anchor. The tunnel is a
    # short, open-ended rectangular passage with a side cache alcove.
    cx, cy, floor = -1900, -1800, 100
    length, width, wall_h = 1900, 520, 480
    box(cube, "AM Old Toll Tunnel Floor", (cx, cy, floor - 35), (length, width, 70))
    box(cube, "AM Old Toll Tunnel Roof", (cx, cy, floor + wall_h + 35), (length, width, 70))
    box(cube, "AM Old Toll Tunnel North Wall", (cx, cy + width * 0.5, floor + wall_h * 0.5), (length, 70, wall_h))
    box(cube, "AM Old Toll Tunnel South Wall", (cx, cy - width * 0.5, floor + wall_h * 0.5), (length, 70, wall_h))
    # Broken masonry ribs and support piers, spaced along the interior.
    for index, offset in enumerate((-650, 0, 650)):
        box(cube, "AM Toll Tunnel Rib {} L".format(index + 1),
            (cx + offset, cy - 175, floor + 230), (85, 85, 460))
        box(cube, "AM Toll Tunnel Rib {} R".format(index + 1),
            (cx + offset, cy + 175, floor + 230), (85, 85, 460))
    # Side alcove opening on the north wall; low blockout cache chamber.
    ax, ay = cx + 350, cy + 780
    box(cube, "AM Toll Tunnel Cache Alcove Floor", (ax, ay, floor - 30), (850, 650, 60))
    box(cube, "AM Toll Tunnel Cache Alcove Back", (ax, ay + 325, floor + 170), (850, 55, 340))
    box(cube, "AM Toll Tunnel Cache Alcove Left", (ax - 425, ay, floor + 170), (55, 650, 340))
    box(cube, "AM Toll Tunnel Cache Alcove Right", (ax + 425, ay, floor + 170), (55, 650, 340))
    spawn_piece(cylinder, "AM Toll Tunnel Broken Column", (cx - 720, cy + 70, floor + 115),
                (135, 135, 230), yaw=17.0, roll=8.0)


def build_cave(cube, sphere):
    # A side cave at the Fenward edge. Entrance, chamber and rear exit are
    # represented with modular pieces; it is not a carved continuous rock mesh.
    x, y, z = -2900, 5600, 90
    box(cube, "AM Fenward Cave Floor", (x, y, z - 35), (1900, 1450, 70))
    box(cube, "AM Fenward Cave Back Wall", (x, y + 700, z + 360), (1900, 80, 720))
    box(cube, "AM Fenward Cave Left Wall", (x - 950, y, z + 360), (80, 1450, 720))
    box(cube, "AM Fenward Cave Right Wall", (x + 950, y, z + 360), (80, 1450, 720))
    box(cube, "AM Fenward Cave Ceiling", (x, y, z + 760), (1900, 1450, 80))
    # Narrow exit gap at the far wall is kept open between the two wall wings.
    box(cube, "AM Fenward Cave Exit Left Wing", (x - 600, y + 680, z + 330), (700, 90, 660))
    box(cube, "AM Fenward Cave Exit Right Wing", (x + 600, y + 680, z + 330), (700, 90, 660))
    # Rock silhouettes around the mouth.
    spawn_piece(sphere, "AM Fenward Cave Mouth Rock L", (x - 900, y - 300, z + 250), (7.0, 5.0, 5.5))
    spawn_piece(sphere, "AM Fenward Cave Mouth Rock R", (x + 900, y - 250, z + 300), (6.0, 5.5, 6.0))


def build_collapsed_bridge(cube, cylinder):
    # Broken crossing in the Scorched Causeway. Two separated deck fragments
    # create a visible gap; piers and a lower bypass hint at an alternate route.
    x, y, z = -4700, -3000, 310
    box(cube, "AM Broken Causeway Bridge West Deck", (x - 1050, y, z), (1250, 1050, 110), -4.0)
    box(cube, "AM Broken Causeway Bridge East Deck", (x + 1050, y + 120, z + 35), (1250, 1050, 110), 5.0)
    # Jagged-looking broken ends are stepped blocks, not procedural rubble.
    for i in range(3):
        box(cube, "AM Bridge West Broken Edge {}".format(i + 1),
            (x - 410 + i * 90, y - 360 + i * 260, z + 65),
            (220, 180, 65), -8.0 + i * 5.0)
        box(cube, "AM Bridge East Broken Edge {}".format(i + 1),
            (x + 410 - i * 90, y - 250 + i * 260, z + 100),
            (220, 180, 65), 7.0 - i * 4.0)
    for index, offset in enumerate((-1200, 0, 1200)):
        spawn_piece(cylinder, "AM Bridge Support Pier {}".format(index + 1),
                    (x + offset, y + 120, z - 420), (260, 260, 850))
    # Lower bypass shelf under the broken span; connect it manually to terrain.
    box(cube, "AM Bridge Lower Bypass Shelf", (x, y - 850, z - 760), (2600, 900, 100), 0.0)
    box(cube, "AM Bridge Bypass Ramp West", (x - 1450, y - 700, z - 390), (950, 700, 100), -12.0)
    box(cube, "AM Bridge Bypass Ramp East", (x + 1450, y - 700, z - 390), (950, 700, 100), 12.0)


def build():
    cube = unreal.EditorAssetLibrary.load_asset(CUBE_PATH)
    cylinder = unreal.EditorAssetLibrary.load_asset(CYLINDER_PATH)
    sphere = unreal.EditorAssetLibrary.load_asset(SPHERE_PATH)
    if not cube or not cylinder or not sphere:
        raise RuntimeError("One or more Engine BasicShapes assets are unavailable.")

    remove_previous()
    build_hamlet(cube)
    build_toll_tunnel(cube, cylinder)
    build_cave(cube, sphere)
    build_collapsed_bridge(cube, cylinder)

    unreal.log("ECLIPSE: Ashen March structure and traversal greybox created.")
    unreal.log_warning(
        "Inspect door gaps, wall rotations, cave exits, bridge bypass elevations, and collision. "
        "Rebuild NavMesh and test every route with the player capsule. These are primitive shells, "
        "not finished buildings, a carved cave, or a validated shortcut."
    )


build()
