# ECLIPSE mobile HUD source milestone

## Added

- A runtime UMG widget assembled in C++ (no editor-authored widget asset required for this prototype).
- A stamina label and progress bar updated from the player character.
- On-screen Dodge and Lock-on buttons calling the existing character actions.
- An on-screen Attack button wired to a deliberately empty attack request hook.
- GameMode creates the HUD and adds it to the viewport.
- UMG, Slate, and SlateCore module dependencies.

## Controls

- The Unreal built-in virtual joystick is enabled in DefaultInput.ini.
- Custom HUD buttons are positioned on the lower-right side of the screen.
- Keyboard test mappings remain available for editor testing.

## Honest limitations

- The attack button is only a hook. No weapon, animation, hit detection, damage, or combo logic exists yet.
- The HUD has not been visually reviewed at phone resolutions and has not been tested for safe areas or simultaneous touch.
- No Unreal compile, Android package, or device test has been run. This source milestone must be compiled and checked in Unreal 5.7 before it can be called working.
- A real level, character mesh, animation set, enemies, and enemy AI are still absent.
