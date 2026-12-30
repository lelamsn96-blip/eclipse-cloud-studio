"""
ECLIPSE — Cinderwatch Keep encounter-anchor placement.
Run inside Unreal Editor after BuildCinderwatchKeepGreybox.py.

This pass creates editor-visible TargetPoint anchors only. It does not spawn enemies,
assign AI classes, create encounter triggers, or claim that any fight is playable.
All generated anchors carry one owned tag; rerunning removes only those anchors.
"""

import unreal

OWN_TAG = unreal.Name("ECLIPSE_Cinderwatch_EncounterAnchors")
ENCOUNTER_TAG = unreal.Name("ECLIPSE_CW_EncounterAnchor")


ENCOUNTERS = [
    # Exterior approach: teach sightlines and cover before the gatehouse.
    ("CW01 Approach Watch Pair", (10100, 2050, 760), "Pursuer"),
    ("CW02 Approach Ridge Lookout", (10800, 3450, 930), "Ranged"),
    # Gatehouse: crossfire is avoidable by using the side cover and closing distance.
    ("CW03 Gatehouse Guard", (11600, 2700, 1050), "Guardian"),
    ("CW04 Gatehouse Flanker", (11900, 3450, 1040), "Flanker"),
    # Courtyard: separated patrol pockets, not one unavoidable pile-on.
    ("CW05 Courtyard Patrol", (12600, 2200, 1010), "Pursuer"),
    ("CW06 Cistern Guardian", (13200, 2850, 1110), "Guardian"),
    ("CW07 Courtyard Upper Ranged", (13700, 3650, 1120), "Ranged"),
    # Side rooms reward exploration; neither is required for the main route.
    ("CW08 South Side Chamber", (15400, 850, 1060), "Skirmisher"),
    ("CW09 North Side Chamber", (15400, 4550, 1060), "Hunter"),
    # Inner hall has a staggered encounter with space to disengage.
    ("CW10 Inner Hall Front", (14800, 2700, 1060), "Pursuer"),
    ("CW11 Inner Hall Rear Guard", (16100, 2700, 1060), "Guardian"),
    # Approach to boss: one final defender, then a quiet threshold before the arena.
    ("CW12 Oath Hall Sentinel", (16900, 2700, 1090), "Elite Guardian"),
]


def remove_previous():
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if OWN_TAG in actor.tags:
            actor.destroy_actor()


def place_anchor(label, location, behavior):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.TargetPoint,
        unreal.Vector(float(location[0]), float(location[1]), float(location[2])),
        unreal.Rotator(0.0, 0.0, 0.0)
    )
    if not actor:
        raise RuntimeError("Could not place encounter anchor: " + label)
    actor.set_actor_label(label + " [" + behavior + "]")
    actor.tags.append(OWN_TAG)
    actor.tags.append(ENCOUNTER_TAG)
    return actor


def build():
    remove_previous()
    for label, location, behavior in ENCOUNTERS:
        place_anchor(label, location, behavior)

    unreal.log("ECLIPSE: Cinderwatch encounter anchors placed: {}".format(len(ENCOUNTERS)))
    unreal.log_warning(
        "These are TargetPoint planning markers only. Assign actual enemy Blueprint classes, "
        "patrol paths, encounter activation rules, loot and difficulty in the editor or a "
        "dedicated encounter manager. Verify each anchor is on walkable NavMesh and does not "
        "overlap a checkpoint, doorway, or boss arena. No enemy actors were spawned."
    )


build()
