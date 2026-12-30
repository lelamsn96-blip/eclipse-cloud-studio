"""
ECLIPSE — Ashen March greybox generator
Run inside the Unreal Editor Python environment after enabling the Python Editor Script Plugin.

This creates a primitive, editable blockout only. It does not create final art, a Landscape,
NavMesh, gameplay logic, save data, or a packaged game. It only removes actors previously
created by this script (identified by the ECLIPSE_AshenMarch_Greybox tag).
"""

import math
import unreal

TAG = unreal.Name("ECLIPSE_AshenMarch_Greybox")
ORIGIN = unreal.Vector(0.0, 0.0, 0.0)

# All coordinates are local to AshenMarchOrigin and measured in Unreal centimetres.
ANCHORS = [
    ("AM-START Ashfall Verge", -8800, -5800, 250, 420),
    ("AM-CP01 First Checkpoint", -7400, -4900, 180, 150),
    ("AM-CAUSEWAY Scorched Causeway", -4500, -3200, 120, 260),
    ("AM-HAMLET Hollow Hamlet", -5200, 1200, 260, 520),
    ("AM-CROSS March Crossroads", 0, 0, 320, 360),
    ("AM-AQUEDUCT Broken Aqueduct", 1800, 3800, 650, 340),
    ("AM-TUNNEL Old Toll Tunnel", -1900, -1800, 100, 210),
    ("AM-RIDGE Watcher's Ridge", 3200, 6200, 1450, 500),
    ("AM-APPROACH Cinderwatch Approach", 7000, 1000, 420, 360),
    ("AM-CP02 Second Checkpoint", 8200, 1900, 500, 150),
    ("AM-FEN Fenward Trail", -1800, 5400, 80, 300),
    ("AM-KEEP Cinderwatch Transition", 10200, 2600, 650, 600),
]

# Road centreline points. Segments are generated as rotated cube meshes.
MAIN_ROAD = [
    (-8800, -5800, 250),
    (-4500, -3200, 120),
    (-1800, -1000, 240),
    (0, 0, 320),
    (3600, -500, 350),
    (7000, 1000, 420),
    (10200, 2600, 650),
]
HAMLET_LOOP = [
    (-4500, -3200, 120),
    (-5600, -900, 220),
    (-5200, 1200, 260),
    (-2400, 1800, 300),
    (0, 0, 320),
]
RIDGE_ROUTE = [
    (0, 0, 320),
    (1200, 2200, 520),
    (3200, 6200, 1450),
    (5200, 3500, 850),
    (7000, 1000, 420),
]
FEN_ROUTE = [
    (0, 0, 320),
    (-900, 2400, 220),
    (-1800, 5400, 80),
]


def _tagged(actor):
    try:
        return TAG in actor.tags
    except Exception:
        return False


def _mark(actor, label):
    actor.set_actor_label(label)
    if TAG not in actor.tags:
        actor.tags.append(TAG)
    return actor


def _spawn_mesh(mesh, label, location, scale, rotation=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(float(location[0]), float(location[1]), float(location[2])),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn actor: " + label)
    component = actor.static_mesh_component
    component.set_static_mesh(mesh)
    actor.set_actor_scale3d(unreal.Vector(float(scale[0]), float(scale[1]), float(scale[2])))
    return _mark(actor, label)


def _road_segment(cube, a, b, label, width=7.0, thickness=0.22):
    dx = float(b[0] - a[0])
    dy = float(b[1] - a[1])
    dz = float(b[2] - a[2])
    length = math.sqrt(dx * dx + dy * dy + dz * dz)
    horizontal_length = math.sqrt(dx * dx + dy * dy)
    yaw = math.degrees(math.atan2(dy, dx))
    # Unreal's X-forward rotator uses negative pitch to aim the X axis upward.
    pitch = -math.degrees(math.atan2(dz, max(horizontal_length, 0.001)))
    midpoint = ((a[0] + b[0]) * 0.5, (a[1] + b[1]) * 0.5, (a[2] + b[2]) * 0.5)
    # Basic cube is 100 cm on each side; X is the long axis.
    return _spawn_mesh(
        cube,
        label,
        midpoint,
        (length / 100.0, width, thickness),
        unreal.Rotator(pitch, yaw, 0.0)
    )


def _route(cube, points, prefix, width):
    for index in range(len(points) - 1):
        _road_segment(cube, points[index], points[index + 1],
                      "{} Segment {:02d}".format(prefix, index + 1), width)


def build_ashen_march():
    cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube.Cube")
    cylinder = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cylinder.Cylinder")
    if not cube or not cylinder:
        raise RuntimeError("Engine BasicShapes assets were not found. Check Engine content availability.")

    # Remove only this generator's previous output; leave all other level actors untouched.
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if _tagged(actor):
            actor.destroy_actor()

    # Broad ground pads provide a simple greybox floor; terrain sculpting comes later.
    _spawn_mesh(cube, "AM Greybox Ground Basin", (0, 0, -180), (240, 180, 1.8))
    _spawn_mesh(cube, "AM Greybox Lowland Shelf", (-3600, -2800, -20), (48, 38, 1.2))
    _spawn_mesh(cube, "AM Greybox Crossroads Shelf", (1200, 900, 180), (48, 42, 1.2))
    _spawn_mesh(cube, "AM Greybox Ridge Shelf", (3500, 5200, 1050), (35, 30, 1.2))

    _route(cube, MAIN_ROAD, "AM Main Road", 6.0)
    _route(cube, HAMLET_LOOP, "AM Hamlet Loop", 4.8)
    _route(cube, RIDGE_ROUTE, "AM Ridge Route", 4.4)
    _route(cube, FEN_ROUTE, "AM Fenward Branch", 4.0)

    # Aqueduct deck and supports: deliberately simple primitives for the first blockout.
    _spawn_mesh(cube, "AM Aqueduct Deck", (1800, 3800, 650), (19, 5, 0.55))
    for index, point in enumerate([(500, 2300, 250), (1500, 3400, 420), (2500, 4600, 760)]):
        _spawn_mesh(cylinder, "AM Aqueduct Pier {:02d}".format(index + 1),
                    point, (1.8, 1.8, 4.0))

    # Landmark pillars make route anchors visible in the editor viewport.
    for label, x, y, z, radius in ANCHORS:
        marker = _spawn_mesh(cylinder, "ANCHOR " + label, (x, y, z + 140),
                             (max(0.65, radius / 250.0), max(0.65, radius / 250.0), 2.8))
        marker.set_actor_hidden_in_game(True)

    # A simple keep silhouette proxy at the transition boundary.
    _spawn_mesh(cube, "AM Cinderwatch Keep Silhouette Proxy",
                (11200, 3400, 1800), (13, 9, 18))
    _spawn_mesh(cube, "AM Signal Tower Proxy",
                (3200, 6200, 1900), (2.5, 2.5, 13))

    unreal.log("ECLIPSE Ashen March greybox generated. Review route continuity, slopes, and scale in the editor.")
    unreal.log_warning("This is a primitive blockout only; no NavMesh, checkpoints, transitions, map discovery, or gameplay systems were created.")


build_ashen_march()
