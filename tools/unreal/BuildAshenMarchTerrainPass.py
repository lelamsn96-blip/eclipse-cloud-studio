"""
ECLIPSE — Ashen March terrain shaping pass (modular greybox).
Run inside Unreal Editor after BuildAshenMarchGreybox.py.

Creates broad height-separated ground shelves, sloped connectors, cliff/berm
silhouettes, and rock masses from Engine BasicShapes. It is intentionally a
collision-bearing greybox terrain pass, not a sculpted Landscape or final art.

The script deletes only actors carrying ECLIPSE_AshenMarch_TerrainPass, so it
does not remove the road, original greybox, gameplay actors, or user content.
Review every seam and route in the editor; coordinates are approximate design
anchors and are not a validated traversal surface.
"""

import math
import unreal

OWN_TAG = unreal.Name("ECLIPSE_AshenMarch_TerrainPass")


def mark(actor, label):
    actor.set_actor_label(label)
    if OWN_TAG not in actor.tags:
        actor.tags.append(OWN_TAG)
    return actor


def spawn_box(cube, label, center, dimensions, rotation=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(float(center[0]), float(center[1]), float(center[2])),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn terrain piece: " + label)
    actor.static_mesh_component.set_static_mesh(cube)
    actor.set_actor_scale3d(unreal.Vector(
        float(dimensions[0]) / 100.0,
        float(dimensions[1]) / 100.0,
        float(dimensions[2]) / 100.0
    ))
    return mark(actor, label)


def spawn_sphere(sphere, label, center, scale, rotation=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(float(center[0]), float(center[1]), float(center[2])),
        rotation or unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn rock mass: " + label)
    actor.static_mesh_component.set_static_mesh(sphere)
    actor.set_actor_scale3d(unreal.Vector(float(scale[0]), float(scale[1]), float(scale[2])))
    return mark(actor, label)


def spawn_slope(cube, label, start, end, width, thickness):
    dx = float(end[0] - start[0])
    dy = float(end[1] - start[1])
    dz = float(end[2] - start[2])
    horizontal = math.sqrt(dx * dx + dy * dy)
    length = math.sqrt(horizontal * horizontal + dz * dz)
    yaw = math.degrees(math.atan2(dy, dx))
    pitch = -math.degrees(math.atan2(dz, max(horizontal, 0.001)))
    center = (
        (start[0] + end[0]) * 0.5,
        (start[1] + end[1]) * 0.5,
        (start[2] + end[2]) * 0.5 - float(thickness) * 0.5
    )
    return spawn_box(
        cube, label, center,
        (length, width, thickness),
        unreal.Rotator(pitch, yaw, 0.0)
    )


def remove_previous():
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags:
            actor.destroy_actor()


def build_terrain():
    cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube.Cube")
    sphere = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Sphere.Sphere")
    if not cube or not sphere:
        raise RuntimeError("Engine BasicShapes Cube/Sphere assets are unavailable.")

    remove_previous()

    # Broad collision-bearing ground shelves. Dimensions are full X/Y/Z sizes.
    # Their top faces are aligned approximately to the route elevation in each zone.
    shelves = [
        ("AM Terrain Shelf - Ashfall Verge", (-8200, -5200, 135), (5200, 3900, 230)),
        ("AM Terrain Shelf - Scorched Causeway", (-4700, -2600, -45), (6000, 4200, 330)),
        ("AM Terrain Shelf - Hollow Hamlet", (-5200, 1100, 125), (4300, 3900, 270)),
        ("AM Terrain Shelf - March Crossroads", (500, 100, 165), (5600, 4800, 310)),
        ("AM Terrain Shelf - Aqueduct Approach", (2200, 3900, 170), (4200, 3300, 960)),
        ("AM Terrain Shelf - Watchers Ridge", (3400, 6000, 270), (4200, 3600, 2360)),
        ("AM Terrain Shelf - Cinderwatch Approach", (7600, 1700, 135), (4400, 3800, 570)),
        ("AM Terrain Shelf - Fenward Trail", (-1800, 5400, 20), (3600, 3300, 160)),
    ]
    for label, center, size in shelves:
        spawn_box(cube, label, center, size)

    # Sloped connectors between the broad height bands. These need manual
    # adjustment after testing capsule movement and collision in the editor.
    slopes = [
        ("AM Slope - Verge to Causeway", (-6900, -4500, 110), (-4500, -3200, 120), 1500, 220),
        ("AM Slope - Causeway to Crossroads", (-1800, -1000, 240), (0, 0, 320), 1700, 240),
        ("AM Slope - Crossroads to Aqueduct", (600, 1200, 350), (1800, 3800, 650), 1300, 240),
        ("AM Slope - Crossroads to Ridge", (1200, 2200, 520), (3200, 6200, 1450), 1400, 280),
        ("AM Slope - Ridge to Keep Approach", (5200, 3500, 850), (7000, 1000, 420), 1600, 260),
        ("AM Slope - Crossroads to Fenward", (-900, 2400, 220), (-1800, 5400, 80), 1500, 220),
    ]
    for label, start, end, width, thickness in slopes:
        spawn_slope(cube, label, start, end, width, thickness)

    # Low cliff/berm silhouettes: placed beside routes, not across their centreline.
    berms = [
        ("AM Berm - Verge West", (-10300, -4300, 520), (900, 2100, 1050), 0),
        ("AM Berm - Causeway South", (-5000, -5100, 420), (2700, 700, 840), -8),
        ("AM Berm - Hamlet North", (-5300, 3400, 540), (2900, 650, 1080), 5),
        ("AM Berm - Crossroads East", (3300, 800, 600), (700, 2500, 1200), 0),
        ("AM Berm - Ridge North", (3600, 8000, 900), (3300, 700, 1800), 0),
        ("AM Berm - Fenward Edge", (-3500, 6500, 360), (600, 1900, 720), 0),
        ("AM Berm - Keep Outer Wall", (11100, 2200, 1050), (600, 3600, 2100), -12),
    ]
    for label, center, size, yaw in berms:
        spawn_box(cube, label, center, size, unreal.Rotator(0.0, float(yaw), 0.0))

    # Rock masses add scale cues and cover silhouettes. They are greybox primitives.
    rock_groups = [
        ("Verge", [(-10100, -6200, 300), (-9800, -5900, 360), (-10400, -5600, 280)]),
        ("Causeway", [(-6200, -2100, 220), (-5900, -1800, 260), (-6500, -1500, 190)]),
        ("Hamlet", [(-6900, 2200, 400), (-6500, 2500, 330), (-7000, 2800, 350)]),
        ("Crossroads", [(2400, -1200, 460), (2700, -900, 520), (2200, -600, 410)]),
        ("Ridge", [(4800, 6500, 1700), (5200, 6800, 1850), (4500, 7100, 1650)]),
        ("Fenward", [(-2900, 5000, 170), (-3200, 5300, 210), (-2600, 5600, 150)]),
    ]
    for group, points in rock_groups:
        for index, point in enumerate(points):
            sx = 2.2 + (index % 2) * 0.7
            sy = 1.7 + (index % 3) * 0.45
            sz = 1.4 + (index % 2) * 0.6
            spawn_sphere(
                sphere,
                "AM Rock Mass - {} {:02d}".format(group, index + 1),
                point,
                (sx, sy, sz),
                unreal.Rotator(0.0, float(index * 31), float(index * 7))
            )

    unreal.log("ECLIPSE: Ashen March modular terrain pass created.")
    unreal.log_warning(
        "Review shelf seams, overlaps, slopes, and road alignment. This is not a Landscape. "
        "Rebuild NavMesh and test player traversal after editing collision and geometry."
    )


build_terrain()
