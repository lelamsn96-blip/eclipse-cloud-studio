# ECLIPSE — Mobile HUD, Settings, and Localization

## Native gameplay interface

The native `UEclipseMobileHUD` now provides these touch-first gameplay elements:

- Vitality and endurance bars.
- Boss title, health bar, phase display, and attack-warning countdown.
- Dodge, target lock, light attack, heavy attack, parry, guard, and flask controls.
- A live eight-direction compass with heading in degrees.
- A dark translucent touch-control treatment with warm, high-contrast labels.
- Pause/menu panel with inventory, equipment, character status, world map, and settings entries.
- Existing world map with persistent discovered regions, landmarks, rest points, bosses, gates, and shortcuts. The discovered-region counter reports the number of region actors actually placed in the level; it no longer substitutes a placeholder minimum.
- The player marker now rotates through eight directional arrow glyphs to show the character's current facing direction while the map is open.

The action buttons use a dark translucent treatment with warm text. Button dimensions and the fixed map/menu canvas still need responsive safe-area review on several Android aspect ratios.

## Supported runtime languages

The runtime language table currently contains 12 language codes:

| Code | Language |
|---|---|
| en | English |
| ar | Arabic |
| es | Spanish |
| fr | French |
| de | German |
| tr | Turkish |
| pt | Portuguese |
| it | Italian |
| ru | Russian |
| ja | Japanese |
| zh | Simplified Chinese |
| ko | Korean |

The language button in the main menu cycles through these codes. The selected code is saved in `EclipseSaveSlot` and cached in memory to avoid disk reads during HUD updates.

Translated interface areas include combat controls, health/stamina labels, menu entries, world-map headings and marker categories, character status labels, equipment labels, settings labels, and selected status messages.

## Settings

- **Graphics quality:** cycles Low, Medium, High, and Epic through `UGameUserSettings`, applies the new scalability preset, and saves the engine setting.
- **Camera sensitivity:** cycles 75%, 100%, 125%, and 150%; the value is saved in `EclipseSaveSlot`, cached to avoid per-frame save reads, and applied to yaw/pitch look input.
- **Language:** cycles the 12 supported languages and persists the selected code.

The working language, graphics-quality, and camera-sensitivity controls are grouped on a dedicated settings page, with a return control to the pause menu. Audio volume, separate music/effects sliders, remapping, vibration, UI scale, and advanced accessibility options are not implemented yet. They must not be represented as working controls until their runtime systems and settings persistence are added.

## Arabic and font requirements

Arabic strings and right-aligned HUD text are included. Full Arabic shaping, mixed-direction punctuation/numerals, menu mirroring, and line wrapping have not been verified in Unreal. The project still needs an approved Arabic-capable font asset (for example, an appropriately licensed Noto Arabic family), a fallback-font chain for CJK, and packaged font assets. Right justification alone is not a complete RTL implementation.

## Content localization boundary

UI labels are translated in the runtime dictionary. Item display names, item descriptions, lore, quest dialogue, boss titles, attack names, subtitles, and narrative text still need to be moved into localization-ready data and translated per language. Proper nouns may remain unchanged where that is intentional.

## Verification

Static source checks can confirm the language table, UI bindings, saved settings fields, and balanced braces. They do not prove Unreal Header Tool success, C++ compilation, correct font shaping, or Android touch layout. An Unreal Editor compile and device test are still required.
