#!/usr/bin/env python3
"""Static preflight for the ECLIPSE Unreal project descriptor and source layout.

This does not compile C++, invoke UnrealBuildTool, cook content, or package Android.
Those checks require an installed Unreal Engine 5.8 toolchain.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "game-template" / "EclipseGame.uproject"
SOURCE = ROOT / "game-template" / "Source" / "EclipseGame"
EXPECTED_MODULE = "EclipseGame"


def fail(message: str) -> None:
    print(f"FAIL: {message}", file=sys.stderr)
    raise SystemExit(1)


def main() -> int:
    if not PROJECT.is_file():
        fail(f"Missing Unreal project descriptor: {PROJECT.relative_to(ROOT)}")

    try:
        data = json.loads(PROJECT.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        fail(f"Invalid .uproject JSON: {exc}")

    if data.get("FileVersion") != 3:
        fail("Unexpected .uproject FileVersion (expected 3)")
    if str(data.get("EngineAssociation")) != "5.8":
        fail(f"Expected EngineAssociation 5.8, got {data.get('EngineAssociation')!r}")

    modules = data.get("Modules")
    if not isinstance(modules, list):
        fail(".uproject Modules must be an array")
    module = next((item for item in modules if item.get("Name") == EXPECTED_MODULE), None)
    if module is None:
        fail(f"Missing runtime module {EXPECTED_MODULE}")
    if module.get("Type") != "Runtime":
        fail(f"{EXPECTED_MODULE} must be a Runtime module")

    required = [
        SOURCE / f"{EXPECTED_MODULE}.Build.cs",
        SOURCE / f"{EXPECTED_MODULE}.h",
        SOURCE / f"{EXPECTED_MODULE}.cpp",
        SOURCE / "EclipseGameMode.h",
        SOURCE / "EclipseGameMode.cpp",
        SOURCE / "EclipseCharacter.h",
        SOURCE / "EclipseCharacter.cpp",
    ]
    missing = [str(path.relative_to(ROOT)) for path in required if not path.is_file() or path.stat().st_size == 0]
    if missing:
        fail("Missing or empty module files: " + ", ".join(missing))

    build_rules = (SOURCE / f"{EXPECTED_MODULE}.Build.cs").read_text(encoding="utf-8")
    for dependency in ("Core", "CoreUObject", "Engine", "EnhancedInput", "UMG", "AIModule"):
        if f'"{dependency}"' not in build_rules:
            fail(f"Build.cs is missing declared dependency {dependency}")

    plugin_names = {item.get("Name") for item in data.get("Plugins", []) if isinstance(item, dict)}
    if "EnhancedInput" not in plugin_names:
        fail("EnhancedInput plugin is not enabled in the project descriptor")

    print("PASS: Unreal project descriptor is valid JSON.")
    print("PASS: Engine association is Unreal Engine 5.8.")
    print("PASS: Runtime module and required source/build files are present.")
    print("PASS: Required module dependencies and EnhancedInput plugin are declared.")
    print("NOT RUN: UnrealBuildTool/C++ compile, Editor launch, content cook, Android package, and device test.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
