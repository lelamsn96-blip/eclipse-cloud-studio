# Unreal Editor blockout tools

## Build the Ashen March primitive greybox

Script: `BuildAshenMarchGreybox.py`

1. Open the ECLIPSE project in the intended Unreal Editor version (the experimental branch targets UE 5.8).
2. Enable the **Python Editor Script Plugin** in Edit → Plugins, then restart the editor if requested.
3. Create and save an empty level for the Ashen March blockout.
4. Open the Output Log or Python console and execute the script from the repository's `tools/unreal` directory. For example, in the Python console:
   ```python
exec(open(r"FULL_PATH_TO_REPOSITORY/tools/unreal/BuildAshenMarchGreybox.py", encoding="utf-8").read())
```
5. Save the level under the project's intended map folder after reviewing the generated actors.

The script uses built-in Engine BasicShapes and creates labelled primitive actors for the ground envelope, route segments, landmarks, aqueduct, signal tower, and keep silhouette proxy. It is safe to re-run with respect to its own output: it deletes only actors carrying the `ECLIPSE_AshenMarch_Greybox` tag before regenerating them.

## Important limitations

- This script has not been executed in an Unreal Editor in this environment.
- It creates a rough greybox, not a sculpted Landscape or finished environment.
- It does not create NavMeshBoundsVolumes, enemy placements, functional checkpoints, transition volumes, shortcut logic, map discovery, save persistence, or gameplay encounters.
- The generated roads and height changes require editor review. In particular, validate the segment slope, player traversal, camera clearance, collision, and route continuity.
- The script uses Unreal's Editor Python API and Engine BasicShapes. If the target editor version changes an API, update the script and test it in that editor.
- No Android performance or package validation is implied by generating the greybox.


## Route elevation alignment update

Road segments now calculate both yaw and pitch from the 3D direction between consecutive route points. This aligns each primitive segment with the planned elevation change instead of leaving every segment flat. It remains a visual greybox approximation: inspect segment joins, collision, and traversability in Unreal, especially where slopes change sharply. This code update has not been executed in Unreal Editor.
