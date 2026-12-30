"""
ECLIPSE — Cinderwatch Keep architectural and encounter-route greybox.
Run inside Unreal Editor after the Ashen March terrain, structures, and navigation
passes, preferably in a dedicated Cinderwatch sublevel.

This script creates primitive collision greybox only. It does not place the Hollow
Marshal, implement boss logic, create doors/interactions, or validate traversal.
All generated actors carry one owned tag; rerunning removes only those actors.
"""

import unreal

OWN_TAG = unreal.Name("ECLIPSE_Cinderwatch_Keep_Greybox")
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"
CYLINDER_PATH = "/Engine/BasicShapes/Cylinder.Cylinder"


def mark(actor, label):
    actor.set_actor_label(label)
    if OWN_TAG not in actor.tags:
        actor.tags.append(OWN_TAG)
    return actor


def piece(mesh, label, center, size, yaw=0.0):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(float(center[0]), float(center[1]), float(center[2])),
        unreal.Rotator(0.0, float(yaw), 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn Cinderwatch piece: " + label)
    actor.static_mesh_component.set_static_mesh(mesh)
    actor.set_actor_scale3d(unreal.Vector(
        float(size[0]) / 100.0,
        float(size[1]) / 100.0,
        float(size[2]) / 100.0
    ))
    return mark(actor, label)


def box(cube, label, center, size, yaw=0.0):
    return piece(cube, label, center, size, yaw)


def remove_previous():
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags:
            actor.destroy_actor()


def build_outer_approach(cube, cylinder):
    # Approach terrace and a stepped ascent from the Ashen March transition.
    box(cube, "CW Approach Lower Landing", (10300, 2500, 690), (1900, 1700, 100))
    box(cube, "CW Approach Upper Landing", (11200, 2500, 850), (1500, 1500, 100))
    for i in range(5):
        x = 10500 + i * 150
        z = 735 + i * 35
        box(cube, "CW Approach Step {:02d}".format(i + 1),
            (x, 2500, z), (260, 1250, 70))
    # Broken defensive pylons frame the approach without closing the route.
    for side, y in (("South", 1450), ("North", 3550)):
        piece(cylinder, "CW Approach {} Pylon".format(side),
              (11100, y, 1120), (360, 360, 950))


def build_outer_ramparts(cube, cylinder):
    # Courtyard footprint: x 11,300–14,300; y 900–4,500.
    # West gate opening is deliberately centred on y=2,700.
    box(cube, "CW South Outer Rampart", (12800, 900, 1120), (3600, 220, 900))
    box(cube, "CW North Outer Rampart", (12800, 4500, 1120), (3600, 220, 900))
    box(cube, "CW West Wall South Wing", (11100, 1800, 1120), (220, 1600, 900))
    box(cube, "CW West Wall North Wing", (11100, 3650, 1120), (220, 1700, 900))
    # East wall has a broad central passage into the inner keep.
    box(cube, "CW East Wall South Wing", (14600, 1750, 1120), (220, 1500, 900))
    box(cube, "CW East Wall North Wing", (14600, 3900, 1120), (220, 1200, 900))
    # Four corner towers establish a readable keep silhouette.
    for label, x, y in (
        ("SW", 11100, 900), ("NW", 11100, 4500),
        ("SE", 14600, 900), ("NE", 14600, 4500)
    ):
        piece(cylinder, "CW {} Rampart Tower".format(label),
              (x, y, 1500), (620, 620, 1700))
        box(cube, "CW {} Tower Crown".format(label),
            (x, y, 2380), (760, 760, 140), 45.0)


def build_gatehouse(cube):
    # Two flanking gatehouse masses and an overhead lintel leave a 440 cm opening.
    box(cube, "CW Gatehouse South Pier", (11200, 2150, 1370), (650, 520, 1450))
    box(cube, "CW Gatehouse North Pier", (11200, 3250, 1370), (650, 520, 1450))
    box(cube, "CW Gatehouse Overhead", (11200, 2700, 2110), (900, 1650, 220))
    box(cube, "CW Gatehouse Portcullis Slot Frame", (11400, 2700, 1240), (180, 1550, 1350))
    # Raised side platforms for defenders; avoid placing collision across the centre lane.
    box(cube, "CW Gatehouse South Guard Platform", (11850, 1650, 1010), (900, 650, 160))
    box(cube, "CW Gatehouse North Guard Platform", (11850, 3750, 1010), (900, 650, 160))


def build_courtyard(cube, cylinder):
    box(cube, "CW Outer Courtyard Ground", (12800, 2700, 890), (3300, 3300, 100))
    # Broken cover and a dry cistern create distinct combat lanes.
    box(cube, "CW Courtyard Fallen Wall A", (12400, 1750, 1100), (900, 160, 420), -12.0)
    box(cube, "CW Courtyard Fallen Wall B", (13400, 3650, 1080), (1100, 170, 380), 18.0)
    piece(cylinder, "CW Courtyard Dry Cistern",
          (13250, 2500, 1120), (700, 700, 360))
    # Eastbound central route points to the inner oath hall.
    box(cube, "CW Inner Gate Threshold", (14300, 2700, 980), (650, 1500, 160))


def build_inner_keep(cube):
    # Inner keep hall sits beyond the courtyard; the centre aisle remains open.
    box(cube, "CW Inner Hall Floor", (15400, 2700, 990), (2400, 2400, 100))
    box(cube, "CW Inner Hall South Wall", (15400, 1500, 1540), (2400, 120, 1100))
    box(cube, "CW Inner Hall North Wall", (15400, 3900, 1540), (2400, 120, 1100))
    box(cube, "CW Inner Hall West South Pier", (14250, 2050, 1540), (140, 500, 1100))
    box(cube, "CW Inner Hall West North Pier", (14250, 3350, 1540), (140, 500, 1100))
    box(cube, "CW Inner Hall East Wall South", (16600, 1900, 1540), (140, 900, 1100))
    box(cube, "CW Inner Hall East Wall North", (16600, 3500, 1540), (140, 900, 1100))
    # Side chambers for optional exploration and environmental storytelling.
    for side, y in (("South", 850), ("North", 4550)):
        box(cube, "CW {} Oath Hall Side Room Floor".format(side),
            (15400, y, 990), (1200, 900, 100))
        box(cube, "CW {} Oath Hall Side Room Back".format(side),
            (16000, y, 1450), (100, 900, 920))
        box(cube, "CW {} Oath Hall Side Room Outer".format(side),
            (15400, y + (450 if side == "South" else -450), 1450),
            (1200, 100, 920))


def build_boss_approach_and_arena(cube, cylinder):
    # A narrow, readable approach expands into a bespoke rectangular oath arena.
    box(cube, "CW Oath Hall Approach Floor", (17100, 2700, 1010), (1200, 1050, 100))
    for i in range(4):
        box(cube, "CW Oath Hall Approach Step {:02d}".format(i + 1),
            (16650 + i * 180, 2700, 1030 + i * 35), (260, 1150, 70))
    # Arena is intentionally not a generic circle: long central axis, broken side bays.
    box(cube, "CW Hollow Marshal Arena Floor", (19000, 2700, 1180), (3600, 3000, 120))
    box(cube, "CW Arena South Boundary", (19000, 1200, 1780), (3600, 140, 1100))
    box(cube, "CW Arena North Boundary", (19000, 4200, 1780), (3600, 140, 1100))
    box(cube, "CW Arena West Boundary South", (17200, 1900, 1780), (140, 1250, 1100))
    box(cube, "CW Arena West Boundary North", (17200, 3500, 1780), (140, 1250, 1100))
    box(cube, "CW Arena East Boundary South", (20800, 1900, 1780), (140, 1250, 1100))
    box(cube, "CW Arena East Boundary North", (20800, 3500, 1780), (140, 1250, 1100))
    # Four offset pillars create cover and varied sightlines without blocking the main lane.
    for label, x, y in (
        ("SW", 18100, 1900), ("NW", 18100, 3500),
        ("SE", 19900, 1900), ("NE", 19900, 3500)
    ):
        piece(cylinder, "CW Arena {} Broken Pillar".format(label),
              (x, y, 1580), (230, 230, 800))
    # Rear dais is a visual focal point only; boss actor is placed separately later.
    box(cube, "CW Hollow Marshal Rear Dais", (20400, 2700, 1320), (900, 1100, 160))
    box(cube, "CW Hollow Marshal Rear Backdrop", (20900, 2700, 2050), (140, 1500, 1500))


def build():
    cube = unreal.EditorAssetLibrary.load_asset(CUBE_PATH)
    cylinder = unreal.EditorAssetLibrary.load_asset(CYLINDER_PATH)
    if not cube or not cylinder:
        raise RuntimeError("Cinderwatch greybox requires Engine BasicShapes Cube and Cylinder.")

    remove_previous()
    build_outer_approach(cube, cylinder)
    build_outer_ramparts(cube, cylinder)
    build_gatehouse(cube)
    build_courtyard(cube, cylinder)
    build_inner_keep(cube)
    build_boss_approach_and_arena(cube, cylinder)

    unreal.log("ECLIPSE: Cinderwatch Keep architectural greybox created.")
    unreal.log_warning(
        "Inspect all openings, stairs, wall intersections, arena bounds, and collision. "
        "Rebuild NavMesh and test the full approach with the player capsule and camera. "
        "This is a primitive layout only; no boss, encounter trigger, gate interaction, "
        "lighting, final art, or validated gameplay is included."
    )


build()
