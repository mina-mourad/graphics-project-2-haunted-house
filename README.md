# The Abandoned Haunted House — DMET 502 Project 2 (3D World Navigation)

OpenGL 4.3 core project built from the course lab code (Lab 2–5).
Two scenes: **The Haunted Parlor** and **The Abandoned Master Bedroom**.

## Build & run

1. Open `HauntedHouse/HauntedHouse.sln` in Visual Studio 2022.
2. Select **Debug | x64** (Release | x64 also works) and build.
3. Run from Visual Studio (working directory = `HauntedHouse/`, so `models/`, `textures/`, `ui/`
   and the shader files are found). The post-build step copies `assimp-vc143-mt.dll`
   next to the exe.

Libraries are the same as in the Lab 4 template (GLFW, GLAD, GLM, Assimp, stb_image). There is no sound
(the optional sound bonus was removed).

## Controls

| Key | Action |
| --- | --- |
| W / S / A / D | Move (time-based); Left Shift = run |
| Arrow keys | Turn / look up-down; right mouse + drag = mouse look; scroll = zoom |
| E | Interact. Works only when the object is in range **and** you are looking at it |
| 1 / 2 / 3 / 4 or click the buttons | Top / Front / Side / Perspective. Press 4 again to toggle between 1st and 3rd person |
| H | Horror effect on/off |
| F | Flashlight (spot light) on/off |
| L | Lamp brightness: bright, dim, very dim, off (the room's light model glows to match) |
| F1 / F2 | Haunted Parlor / Master Bedroom (any time, any order) |
| R | Reset the player |
| Esc | Quit |

## Requirement → implementation

| Requirement | Where (file, Part) | Lab code |
| --- | --- | --- |
| 2 scenes, ≥ 8 different textured models each, no repeats, own model matrix | `globals_scene.h` Part B `buildScenes()`: 8 furniture models per scene, plus an imported floor tile, wall segment and window frame per scene (11 different models per scene, 22 in total, none used twice) | Lab 4 `Model` / `model = translate…scale` |
| Ground + boundaries | `lighting_room.h` Part J `drawRoom()`: imported floor tiles and wall segments (one loaded model each, repeated), imported window frame, ceiling = textured cube; `views_input.h` Part H boundary checks | Lab 4 `Model`; Lab 5 cube; Lab 3 Extra boundary check |
| W/S, A/D, arrows, time-based | `views_input.h` Part H `processInput()` | Lab 4 `Lab4Camera.cpp` |
| 1st and 3rd person (upper body visible) | `views_input.h` Part F `getPlayerCamera()` | Lab 4 `lookAt` |
| Top / Front / Side / Perspective buttons | `views_input.h` Part F button quads + hit test (Part G click callback); `main.cpp` render loop ortho cameras (position and size per room in `buildScenes()`, set for the default 16:9 window) | Lab 3 EBO quad, `pointInTriangle`, cursor → NDC; Lab 4 `glm::ortho` |
| 3 light types in shaders, changing | `lighting_room.h` Part I `setLights()` + `model.frag`: moonlight (directional, the main light; it shines in through a window that shows the moon), one steady point light at the room's imported light model (the chandelier in the parlor, the oil lamp in the bedroom), flashlight (spot). L = lamp brightness (bright / dim / very dim / off), F = flashlight; in horror the moonlight dims and the flashlight flickers | Lab 5 `6_multiple_lights` |
| 4 interactive objects per scene, range + angle, auto camera, several animation types, reset | `camera_interaction.h` Part E `findInteractable()`, `startInteraction()`, `applyAnim()`; camera fly in `main.cpp` render loop. Animations: ROTATE, TRANSLATE, SCALE, COLOUR | Lab 5 spot-light `dot > cos(angle)` test; Lab 2/4 transforms |
| Player model | `main.cpp` render loop (Part K): imported textured man (`models/player`, same model in both scenes). Drawn on the floor under the camera with its own model matrix (it glides as the player moves), hidden in 1st person | Lab 4 `Model` |
| Scene switching | `camera_interaction.h` Part D `switchScene()` | Lab 4 `keyCallback` |
| Horror toggle: shake, lights, objects move by themselves | `g_horror` / `g_horrorAmount` (`globals_scene.h` Part A), shake and darker red sky in the `main.cpp` render loop, `setLights()` (`lighting_room.h`: moonlight dims, flashlight flickers), `horror` anims in `buildScenes()` (`globals_scene.h`) | Lab 2 `sin(t)` |

Interactive objects:
- **Parlor:** candelabra (translate: levitates), mirror (colour: bleeds red), grandfather clock (scale: breathes), rocking chair (rotate: rocks).
- **Bedroom:** vase (scale: swells), suitcase (translate: jumps), wooden chair (rotate: spins), portrait (colour: turns red).

Horror (H) also moves objects on their own: the chandelier turns, the rocking chair rocks, the armchair slides, the bed levitates and the wardrobe trembles.

## Requirement check (project description, line by line)

Checked on the current code by building Debug | x64 (0 errors) and playing both rooms.

| Section | Requirement | Status | Where to see it |
| --- | --- | --- | --- |
| Overview | Two different rooms from one theme | ✓ | Haunted Parlor (F1), Abandoned Master Bedroom (F2) |
| Scenes | Models loaded from external files | ✓ | `models/<name>/<name>.gltf` through the Lab 4 `Model` class (Assimp) |
| Scenes | Textures on every model, not flat colours | ✓ | Every imported model has its own textures; the ceiling is a textured cube |
| Scenes | Each model placed with its own model matrix (translation, rotation, scale) | ✓ | `main.cpp` Part K: `translate` → `rotate` → `scale` per object |
| Scenes | Ground surface | ✓ | Imported floor tiles in both rooms |
| Scenes | Boundaries left / right / forward / backward | ✓ | `processInput()`: the player stops 0.35 m before each wall |
| Navigation | W/S forward/back, A/D left/right, arrows turn left/right/up/down, E interacts | ✓ | `processInput()`, `keyCallback()` |
| Navigation | Time-based movement | ✓ | Speed × `deltaTime` (Lab 4) |
| Interactions | Different models per scene, none repeated, at least 8 per scene | ✓ | 8 furniture models + floor, wall and window per room; 22 different models in total |
| Interactions | Scenes look realistic, not random | ✓ | Furniture stands against walls and on the floor (bed with nightstand and lamp, console with candelabra, …) |
| Interactions | 4 interactive objects per scene | ✓ | Parlor: candelabra, mirror, clock, rocking chair. Bedroom: vase, suitcase, chair, portrait |
| Interactions | Multiple animation types | ✓ | Each room uses all 4: rotate, translate, scale, colour |
| Interactions | Own range and viewing angle per object; E outside them does nothing | ✓ | `range` / `maxAngle` per object, `findInteractable()` |
| Interactions | Camera moves to the object's own position and angle, object fills most of the view | ✓ | `camPos` / `camTarget` per object, camera fly in the render loop |
| Interactions | Camera returns to normal navigation, object returns to its initial state | ✓ | The animation strength goes 0 → 1 → 0, then navigation resumes |
| Player | A model for the player | ✓ | Imported man (`models/player`), drawn under the camera |
| Scenes | Switch scenes with a key, at any time, any order, no restart | ✓ | F1 / F2 (also during an interaction) |
| Camera | First person (camera = eyes) and third person (behind, upper body visible) | ✓ | Press 4 to toggle |
| View buttons | 4 separate on-screen buttons, pressable with keys (and mouse) | ✓ | Buttons at the top; keys 1–4 or click |
| View buttons | Top / Front / Side / Perspective (perspective toggles two views) | ✓ | 1 / 2 / 3 orthographic, 4 = 1st ↔ 3rd person |
| View buttons | Each view frames the whole scene | ✓ | Sizes stored per room for the default 16:9 window; a much narrower window can crop the sides |
| View buttons | Return to normal navigation; player moves normally in every view | ✓ | 4 returns; W/A/S/D move the player in all views |
| Lighting | At least 3 lights of different types | ✓ | Directional moonlight, point light at the room's lamp model, spot flashlight |
| Lighting | Computed in the shaders, clearly visible on textured models | ✓ | `model.frag` (Lab 5 Phong) |
| Lighting | Light intensities change with keys or automatically | ✓ | L = lamp bright / dim / very dim / off; F = flashlight; horror dims the moon automatically |
| Horror | One key toggles it in any scene at any time | ✓ | H |
| Horror | Camera movement | ✓ | The camera shakes |
| Horror | Light effects and animations | ✓ | Moonlight dims, flashlight flickers, sky turns dark red |
| Horror | Objects animate on their own | ✓ | Chandelier turns, rocking chair rocks, armchair slides, bed levitates, wardrobe trembles |
| Bonus | Five sound effects (optional) | – | Not done (optional) |
| Technical | OpenGL 3.3+ core profile, own vertex and fragment shaders | ✓ | OpenGL 4.3 core; `model.vert/.frag`, `ui.vert/.frag` |
| Submission | No compilation errors | ✓ | Debug \| x64 builds with 0 errors (only the linker warning LNK4098) |
| Video | 2–5 min recording with voice-over in the given order | Team task | Not part of the code |
| Submission | `.h` / `.cpp` files in a zip named `[Team name]-[Name of one team member].zip`, drive link with access | Team task | Not part of the code |

Known visual issue: in the bedroom, the Side view (3) shows a patch of scattered specks on the window wall. It was already
there before the latest changes; the cause is not known.

## Lab code vs. outside-lab code

The C++ code now lives in `main.cpp` + 4 section files (moved there unchanged in commit `ec84ced`; Part B and Parts I–J were
later rewritten for the imported models, and the third-person camera in Part F comes from Ahmed's branch): `globals_scene.h` (Parts A–B),
`camera_interaction.h` (Parts C–E), `views_input.h` (Parts F–H), `lighting_room.h` (Parts I–J); `main.cpp` keeps
`main()` and the render loop (Part K) and includes the 4 files at the place where those Parts used to be.

Every Part has a header with **REQUIREMENT / LAB CODE / EXACT LAB** (the original lab
lines copied as comments) / **OUTSIDE LAB**. Code that is not from a lab is wrapped in
`// >>> OUTSIDE LAB #n` … `// <<< OUTSIDE LAB #n`, or a single line ends in `// [OUTSIDE LAB #n]`.

Outside-lab code, counted as non-blank, non-comment code lines:

| # | What | Where | Lines |
| --- | --- | --- | --- |
| 1 | Scene / SceneObject / Anim structs + `addObject` / `makeInteractive` helpers | `globals_scene.h` (Part B) | 50 |
| 2 | Keep the player on the floor (y fixed) | `views_input.h` (Part H) | 1 |
| 3 | Third-person camera: behind and above the player, kept inside the room (floor, ceiling, walls) | `views_input.h` (Part F) | 11 |
| 4 | Which orthographic camera each view button uses (positions and sizes stored per room) | `views_input.h` (Part F) 3, `main.cpp` render loop 4 | 7 |
| 5 | Interaction system: timer, camera fly in/out, flashlight follows the focus camera (incl. the shared #5/#7 timer block) | `camera_interaction.h` (Part E) 11, `main.cpp` render loop 18 | 29 |
| 6 | `applyAnim()`: rotate / translate / scale / colour | `camera_interaction.h` (Part E) 13, `main.cpp` Part K 2 | 15 |
| 7 | Horror: camera shake, moonlight dims, flashlight flickers | `lighting_room.h` (Part I) 2, `main.cpp` render loop 4 | 6 |
| 8 | *(removed: ceiling texture tiling)* | – | 0 |
| 9 | Use the diffuse map as specular when a model has none | `mesh.h` | 2 |
| 10 | `aiProcess_PreTransformVertices` flag | `model.h` | 3 |
| 11 | *(removed: the optional sound bonus)* | – | 0 |
| 12 | Scene switching | `camera_interaction.h` (Part D) | 7 |
| 13 | The light model glows with the lamp level | `main.cpp` Part K | 1 |
| 14 | Repeat one imported floor tile / wall segment over the floor and along the walls (stretch; the piece counts are stored per room) | `lighting_room.h` (Part J) | 8 |
| 15 | Additive blending: the moon picture is added to the imported window's glass | `main.cpp` render loop | 3 |
| 16 | *(removed: the player model's walk bob)* | – | 0 |
| 17 | `discard` for fully see-through texture parts (the clock's glass) | `model.frag` | 1 |

| Scope | Code lines | Outside lab | % |
| --- | --- | --- | --- |
| `main.cpp` + 4 section files (combined) | 736 | 138 | **18.8 %** |
| Whole project (main.cpp + 4 section files, mesh.h, model.h, shader.h, 4 shaders) | 1234 | 144 | **11.7 %** |

The split adds only structural lines (4 × `#pragma once`, 4 × `#include`, and a short header comment per
file); they are not counted.

## Assets

- **Moon-window picture and UI button images:** generated for this project (no third-party content).
- **Ceiling textures** (`textures/dark_paneled_wood.jpg`, `textures/worn_plaster_wall.jpg`): [Poly Haven](https://polyhaven.com), CC0.

### Third-party assets

All 3D models (furniture, floor tiles, wall segments, windows and the player) come from Sketchfab. The same list,
with the notes on how they were prepared, is in `HauntedHouse/models/CREDITS.md`.

| Folder | Title | Author | Licence | Source |
|---|---|---|---|---|
| `bedroom_bed` | Old Bed | donnichols (https://sketchfab.com/donnichols) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-bed-210be84bcb5449f5a9f66a923c8ae307 |
| `bedroom_chair` | Old Wooden Chair | CadmiumCoffee (https://sketchfab.com/bsishir) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-wooden-chair-8c018d38fcdc404ab32a122bc2ede524 |
| `bedroom_floor` | Planches - Planks | gilles.schaeck (https://sketchfab.com/gilles.schaeck) | CC-BY-4.0 | https://sketchfab.com/3d-models/planches-planks-1b31413d89a4485e93f4bdb9eb735d88 |
| `bedroom_lamp` | Old oil lamp | DZs (https://sketchfab.com/DZs) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-oil-lamp-2c90fa126eb64a00b56482f7f4c1e959 |
| `bedroom_nightstand` | Old Bedside Table | justincrazyeyes (https://sketchfab.com/justincrazyeyes) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-bedside-table-62bcb265cfbb4be78107d04cc22b2628 |
| `bedroom_painting` | Old Painting | amapola.r (https://sketchfab.com/amapola.r) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-painting-892c0b75a26944b19cfdc8de3051911d |
| `bedroom_suitcase` | Old Vintage Suitcase \| Game Ready Asset | Andrew Konadu (https://sketchfab.com/AndrewKonadu) | CC-BY-4.0 | https://sketchfab.com/3d-models/old-vintage-suitcase-game-ready-asset-deb3558cd4824c1c9590246a69eb4859 |
| `bedroom_vase` | Vase | Aorie (https://sketchfab.com/Aorie) | CC-BY-4.0 | https://sketchfab.com/3d-models/vase-80221d48dfe64b0782b68ccb33abb49d |
| `bedroom_wall` | Wall low poly | adventurer (https://sketchfab.com/ahmagh2e) | CC-BY-4.0 | https://sketchfab.com/3d-models/wall-low-poly-98ff2cd52fee41e09ca846e5bbd0521d |
| `bedroom_wardrobe` | wardrobe antique | lagesnpiet (https://sketchfab.com/lagesnpiet) | CC-BY-4.0 | https://sketchfab.com/3d-models/wardrobe-antique-b003c56eb67e487d93c7cdc83497a5ba |
| `bedroom_window` | Stylized Medieval Window | fresherator2 (https://sketchfab.com/fresherator2) | CC-BY-4.0 | https://sketchfab.com/3d-models/stylized-medieval-window-d1f123d0f1864c7f8f1a338309d2020a |
| `parlor_armchair` | Victorian Armchair | Graham (https://sketchfab.com/Graham.Jolliffe) | CC-BY-4.0 | https://sketchfab.com/3d-models/victorian-armchair-8ab8caf90a0b4d47ac2dc7911febfa66 |
| `parlor_candelabra` | Candelabra | Paris Mutter (https://sketchfab.com/octrpus) | CC-BY-4.0 | https://sketchfab.com/3d-models/candelabra-e2b61af3c1b34eec9e3ffdc2bc989418 |
| `parlor_chandelier` | Gothic chandelier | KZNYKN (https://sketchfab.com/KZNYKN) | CC-BY-4.0 | https://sketchfab.com/3d-models/gothic-chandelier-692b0d034ccc4322ac41714dca4901df |
| `parlor_clock` | Vintage Grandfather Clock 01 4k | mohamedhussien (https://sketchfab.com/mohamedhussien) | CC-BY-4.0 | https://sketchfab.com/3d-models/vintage-grandfather-clock-01-4k-1f2fb110509646659913251bc0514da4 |
| `parlor_console` | Victorian Console Table | Zerostyle (https://sketchfab.com/hoanganh.trine) | CC-BY-4.0 | https://sketchfab.com/3d-models/victorian-console-table-f94fde3014d748f0b35ca7283dd13866 |
| `parlor_desk` | Victorian Antique Wooden Table – Game Ready | Alex Krush (https://sketchfab.com/Alex_Krush) | CC-BY-4.0 | https://sketchfab.com/3d-models/victorian-antique-wooden-table-game-ready-dd35139802d74846b55f1af0c0f63d84 |
| `parlor_floor` | Wooden Floor | Blaine Frazier (https://sketchfab.com/bncorley) | CC-BY-4.0 | https://sketchfab.com/3d-models/wooden-floor-1296c1bfec1242f79e8fec4dccf8b3cd |
| `parlor_mirror` | Ornate Mirror 01 4k | mohamedhussien (https://sketchfab.com/mohamedhussien) | CC-BY-4.0 | https://sketchfab.com/3d-models/ornate-mirror-01-4k-a3ad19a9186b445b9fae07f9f36f3bce |
| `parlor_rocking_chair` | Rocking Chair | donnichols (https://sketchfab.com/donnichols) | CC-BY-4.0 | https://sketchfab.com/3d-models/rocking-chair-bcd3f4e05ec44902af3b5668b2b831ca |
| `parlor_wall` | Lowpoly Modular Walls | Daily Lowpoly (https://sketchfab.com/dailyfree3d) | CC-BY-4.0 | https://sketchfab.com/3d-models/lowpoly-modular-walls-66ca17796f8c4e7aab497c8c16cee70a |
| `parlor_window` | Gothic Window | abhayexe (https://sketchfab.com/abhayexe) | SKETCHFAB Standard | https://sketchfab.com/3d-models/gothic-window-a6b46a943c5842ddbb8aa5058b0cdee0 |
| `player` | Low Poly Man | elhayel77 (https://sketchfab.com/elhayel77) | CC-BY-4.0 | https://sketchfab.com/3d-models/low-poly-man-97ae222a093549f7b4eb7d301a3dadb8 |

Licence texts: CC-BY-4.0 = https://creativecommons.org/licenses/by/4.0/ (attribution required). "SKETCHFAB Standard" = https://sketchfab.com/licenses.

Note on Gothic Window (`parlor_window`): it is offered under Sketchfab's Standard licence rather than a Creative Commons one. It is used here as a free download inside a coursework project; do not republish it as a standalone asset.
