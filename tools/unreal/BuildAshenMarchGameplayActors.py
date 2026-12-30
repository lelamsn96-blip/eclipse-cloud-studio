"""
ECLIPSE — Ashen March gameplay actor placement.
Run INSIDE Unreal Editor after:
  1) The ECLIPSEGame C++ module has compiled successfully.
  2) BuildAshenMarchGreybox.py has created the greybox.
  3) Python Editor Script Plugin is enabled.

Creates functional checkpoint actors, persistent landmark and region-discovery actors, and a
first-pass shortcut blocker using the native ECLIPSE classes. This is still a
greybox setup: no final art, authored boss encounter, boss arena, level streaming,
or tested navigation is created.

Safe to rerun: this script removes its own previous output and the exact TargetPoint placeholders created by SetupAshenMarchNavigation.py.
"""

import unreal

OWN_TAG = unreal.Name("ECLIPSE_AshenMarch_GameplayActors")
CHECKPOINT_CLASS_PATH = "/Script/EclipseGame.EclipseCheckpoint"
WORLD_STATE_CLASS_PATH = "/Script/EclipseGame.EclipseWorldStateActor"

CHECKPOINTS = [
    ("AM CP01 - Ashfall Rest Point", "AM_CP01", (-7400, -4900, 180)),
    ("AM CP02 - Cinderwatch Rest Point", "AM_CP02", (8200, 1900, 500)),
]

LANDMARKS = [
    ("AM Landmark - Ashfall Verge", "Landmark_AshfallVerge", (-8800, -5800, 250)),
    ("AM Landmark - Hollow Hamlet", "Landmark_HollowHamlet", (-5200, 1200, 260)),
    ("AM Landmark - March Crossroads", "Landmark_MarchCrossroads", (0, 0, 320)),
    ("AM Landmark - Broken Aqueduct", "Landmark_BrokenAqueduct", (1800, 3800, 650)),
    ("AM Landmark - Watchers Ridge", "Landmark_WatchersRidge", (3200, 6200, 1450)),
]

REGIONS = [
    ("AM Region - Ashfall Verge", "Region_AshfallVerge", "Ashfall Verge", (-8800, -5800, 250), (1500, 1350, 520)),
    ("AM Region - Scorched Causeway", "Region_ScorchedCauseway", "Scorched Causeway", (-6100, -2800, 120), (1450, 1150, 420)),
    ("AM Region - Hollow Hamlet", "Region_HollowHamlet", "Hollow Hamlet", (-5200, 1200, 260), (1250, 1450, 480)),
    ("AM Region - March Crossroads", "Region_MarchCrossroads", "March Crossroads", (0, 0, 320), (1450, 1450, 520)),
    ("AM Region - Broken Aqueduct", "Region_BrokenAqueduct", "Broken Aqueduct", (1800, 3800, 650), (1550, 1250, 560)),
    ("AM Region - Watchers Ridge", "Region_WatchersRidge", "Watchers Ridge", (3200, 6200, 1450), (1600, 1300, 620)),
    ("AM Region - Cinderwatch Approach", "Region_CinderwatchApproach", "Cinderwatch Approach", (8200, 1900, 500), (1450, 1350, 500)),
    ("AM Region - Fenward Trail", "Region_FenwardTrail", "Fenward Trail", (-7200, 6500, 80), (1550, 1400, 500)),
    ("AM Region - Old Toll Tunnel", "Region_OldTollTunnel", "Old Toll Tunnel", (-1900, -1800, 100), (950, 850, 360)),
]

# The current native shortcut actor unlocks on player overlap from either side.
# Directional one-way interaction and a two-sided door assembly need a later pass.
SHORTCUTS = [
    ("AM Shortcut - Old Toll Tunnel Door", "Shortcut_OldTollTunnel",
     (-1900, -1800, 100), (1.35, 1.0, 1.5)),
]


def load_native_class(path):
    actor_class = unreal.load_class(None, path)
    if not actor_class:
        raise RuntimeError(
            "Missing native class: {}. Compile the ECLIPSEGame module first.".format(path)
        )
    return actor_class


def remove_previous():
    placeholder_labels = {
        "AM CP01 - Ashfall Verge Anchor",
        "AM CP02 - Cinderwatch Approach Anchor",
        "AM March Crossroads Landmark Anchor",
        "AM Broken Aqueduct Landmark Anchor",
        "AM Watchers Ridge Landmark Anchor",
    }
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags or actor.get_actor_label() in placeholder_labels:
            actor.destroy_actor()


def spawn_native(actor_class, label, location):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class,
        unreal.Vector(float(location[0]), float(location[1]), float(location[2])),
        unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not spawn " + label)
    actor.set_actor_label(label)
    actor.tags.append(OWN_TAG)
    return actor


def set_required(actor, prop_name, value, label):
    try:
        actor.set_editor_property(prop_name, value)
    except Exception as exc:
        raise RuntimeError(
            "Could not set {} on {}: {}".format(prop_name, label, str(exc))
        )


def build_gameplay_actors():
    checkpoint_class = load_native_class(CHECKPOINT_CLASS_PATH)
    world_state_class = load_native_class(WORLD_STATE_CLASS_PATH)

    # Resolve the enum before deleting old output, so a missing reflected enum
    # cannot leave the level half-cleared.
    try:
        landmark_type = unreal.EEclipseWorldStateActorType.LANDMARK
        region_type = unreal.EEclipseWorldStateActorType.REGION
        shortcut_type = unreal.EEclipseWorldStateActorType.SHORTCUT
    except Exception as exc:
        raise RuntimeError(
            "EEclipseWorldStateActorType is not exposed to Python: " + str(exc)
        )

    remove_previous()
    created_checkpoints = 0
    created_landmarks = 0
    created_regions = 0
    created_shortcuts = 0

    for label, checkpoint_id, location in CHECKPOINTS:
        actor = spawn_native(checkpoint_class, label, location)
        set_required(actor, "CheckpointId", unreal.Name(checkpoint_id), label)
        set_required(actor, "CheckpointDisplayName", unreal.Text(label.replace("AM ", "")), label)
        actor.tags.append(unreal.Name("MapCheckpoint"))
        created_checkpoints += 1

    for label, key, location in LANDMARKS:
        actor = spawn_native(world_state_class, label, location)
        set_required(actor, "ActorType", landmark_type, label)
        set_required(actor, "PersistentKey", unreal.Name(key), label)
        display_name = key.replace("Landmark_", "").replace("_", " ")
        set_required(actor, "DiscoveryDisplayName", unreal.Text(display_name), label)
        actor.tags.append(unreal.Name("MapLandmark"))
        created_landmarks += 1

    for label, key, display_name, location, extent in REGIONS:
        actor = spawn_native(world_state_class, label, location)
        set_required(actor, "ActorType", region_type, label)
        set_required(actor, "PersistentKey", unreal.Name(key), label)
        set_required(actor, "DiscoveryDisplayName", unreal.Text(display_name), label)
        set_required(actor, "ActivationExtent", unreal.Vector(float(extent[0]), float(extent[1]), float(extent[2])), label)
        actor.tags.append(unreal.Name("MapRegion"))
        created_regions += 1

    for label, key, location, scale in SHORTCUTS:
        actor = spawn_native(world_state_class, label, location)
        set_required(actor, "ActorType", shortcut_type, label)
        set_required(actor, "PersistentKey", unreal.Name(key), label)
        set_required(actor, "bInitiallyUnlocked", False, label)
        set_required(actor, "bHideVisualWhenOpen", True, label)
        actor.set_actor_scale3d(
            unreal.Vector(float(scale[0]), float(scale[1]), float(scale[2]))
        )
        created_shortcuts += 1

    unreal.log(
        "ECLIPSE Ashen March gameplay actors placed: "
        "{} checkpoints, {} landmarks, {} regions, {} shortcut.".format(
            created_checkpoints, created_landmarks, created_regions, created_shortcuts
        )
    )
    unreal.log_warning(
        "Editor placement only. Compile and test overlap, save/load, checkpoint respawn, "
        "landmark/region discovery persistence, map filtering, and shortcut collision in Unreal. The shortcut currently "
        "activates from either side; boss gate and boss encounter are not placed by this script."
    )


build_gameplay_actors()
