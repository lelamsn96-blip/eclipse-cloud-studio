"""
ECLIPSE — Ashen March navigation and route-anchor setup.
Run after BuildAshenMarchGreybox.py inside Unreal Editor with Python Editor Script Plugin enabled.

Creates one broad NavMeshBoundsVolume and editor-visible TargetPoint placeholders for
the two planned checkpoints and the Cinderwatch boundary. These are not functional
bonfires/checkpoints or boss gates; gameplay interaction and persistence must be implemented
separately. Re-running removes only actors carrying this script's private tag.
"""

import unreal

OWN_TAG = unreal.Name("ECLIPSE_AshenMarch_NavigationSetup")
CHECKPOINT_TAG = unreal.Name("MapCheckpoint")
LANDMARK_TAG = unreal.Name("MapLandmark")
BOSS_GATE_TAG = unreal.Name("MapBossGate")


def remove_previous():
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags:
            actor.destroy_actor()


def spawn_actor(class_path, label, location, scale=(1.0, 1.0, 1.0), map_tag=None):
    actor_class = unreal.load_class(None, class_path)
    if not actor_class:
        raise RuntimeError("Unreal class unavailable: " + class_path)
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class,
        unreal.Vector(float(location[0]), float(location[1]), float(location[2])),
        unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn: " + label)
    actor.set_actor_label(label)
    actor.set_actor_scale3d(unreal.Vector(float(scale[0]), float(scale[1]), float(scale[2])))
    actor.tags.append(OWN_TAG)
    if map_tag:
        actor.tags.append(map_tag)
    return actor


def setup_ashen_march_navigation():
    remove_previous()

    # Approximate coverage: 26 km x 20 km x 5 km, subject to brush dimensions
    # and scale interpretation in the target Unreal version.
    nav = spawn_actor(
        "/Script/NavigationSystem.NavMeshBoundsVolume",
        "AM NavMesh Bounds - REVIEW EXTENTS",
        (700, 300, 700),
        (130.0, 100.0, 25.0)
    )

    # TargetPoint actors are stable editor anchors, not functional checkpoint actors.
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM CP01 - Ashfall Verge Anchor",
        (-7400, -4900, 180),
        map_tag=CHECKPOINT_TAG
    )
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM CP02 - Cinderwatch Approach Anchor",
        (8200, 1900, 500),
        map_tag=CHECKPOINT_TAG
    )
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM Cinderwatch Gate Anchor",
        (10200, 2600, 650),
        map_tag=BOSS_GATE_TAG
    )
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM March Crossroads Landmark Anchor",
        (0, 0, 320),
        map_tag=LANDMARK_TAG
    )
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM Broken Aqueduct Landmark Anchor",
        (1800, 3800, 650),
        map_tag=LANDMARK_TAG
    )
    spawn_actor(
        "/Script/Engine.TargetPoint",
        "AM Watchers Ridge Landmark Anchor",
        (3200, 6200, 1450),
        map_tag=LANDMARK_TAG
    )

    unreal.log("ECLIPSE: Ashen March navigation bounds and route anchors were placed.")
    unreal.log_warning(
        "Review NavMeshBoundsVolume brush extents in the editor, build navigation, "
        "and inspect the green NavMesh. TargetPoints are map anchors only; no checkpoint "
        "interaction, respawn, boss gate, or save persistence is implemented."
    )


setup_ashen_march_navigation()
