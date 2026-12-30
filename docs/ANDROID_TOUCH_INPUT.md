# Android touch input status

The Unreal project config now enables the engine's built-in mobile virtual joystick interface:

- `bAlwaysShowTouchInterface=True`
- `DefaultTouchInterface=/Engine/MobileResources/HUD/DefaultVirtualJoysticks.DefaultVirtualJoysticks`

The existing character movement axes are still bound in C++. Dodge and lock-on currently have keyboard test bindings (Space and Q). This config does **not** yet create custom on-screen Dodge, Lock-on, or Attack buttons, and it does not prove touch input works until the project is opened and tested on an Android build.

Next required UI milestone:
1. Create a UMG HUD with a visible stamina bar.
2. Add custom Dodge, Lock-on, and Attack buttons.
3. Connect those buttons to character actions.
4. Test layout, safe areas, multi-touch, and performance on an actual Android device.
