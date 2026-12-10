# The Abandoned Haunted House — DMET 502 Project 2 (3D World Navigation)

OpenGL 4.3 core project built from the course lab code (Lab 2–5).
Two scenes: **The Haunted Parlor** and **The Abandoned Master Bedroom**.

## Build & run

1. Open `HauntedHouse/HauntedHouse.sln` in Visual Studio 2022.
2. Select **Debug | x64** (Release | x64 also works) and build.
3. Run from Visual Studio (working directory = `HauntedHouse/`, so `models/`, `textures/`, `ui/`,
   `sounds/` and the shader files are found). The post-build step copies `assimp-vc143-mt.dll`
   next to the exe.

Libraries are the same as in the Lab 4 template (GLFW, GLAD, GLM, Assimp, stb_image), plus the
Windows built-in `winmm` for the bonus sounds.

## Controls

| Key | Action |
| --- | --- |
| W / S / A / D | Move (time-based); Left Shift = run |
| Arrow keys | Turn / look up-down; right mouse + drag = mouse look; scroll = zoom |
| E | Interact. Works only when the object is in range **and** you are looking at it |
| 1 / 2 / 3 / 4 or click the buttons | Top / Front / Side / Perspective. Press 4 again to toggle between 1st and 3rd person |
| H | Horror effect on/off |
| F | Flashlight (spot light) on/off |
| L | Lamp brightness: bright, dim, very dim, off (the lamp model glows to match) |
| M or click the 5th button | Mute / unmute all sound |
| F1 / F2 | Haunted Parlor / Master Bedroom (any time, any order) |
| R | Reset the player |
| Esc | Quit |

## Requirement → implementation

| Requirement | Where (file, Part) | Lab code |
| --- | --- | --- |
| 2 scenes, ≥ 8 different textured models each, no repeats, own model matrix | `globals_scene.h` Part B `buildScenes()`: parlor has 12 models, bedroom has 12 | Lab 4 `Model` / `model = translate…scale` |
| Ground + boundaries | `lighting_room.h` Part J `drawRoom()` (floor, walls, ceiling, moonlit window); `views_input.h` Part H boundary checks | Lab 5 cube; Lab 3 Extra boundary check |
| W/S, A/D, arrows, time-based | `views_input.h` Part H `processInput()` | Lab 4 `Lab4Camera.cpp` |
| 1st and 3rd person (upper body visible) | `views_input.h` Part F `getPlayerCamera()` | Lab 4 `lookAt` |
| Top / Front / Side / Perspective buttons | `views_input.h` Part F button quads + hit test (Part G click callback); `main.cpp` render loop ortho cameras | Lab 3 EBO quad, `pointInTriangle`, cursor → NDC; Lab 4 `glm::ortho` |
| 3 light types in shaders, changing | `lighting_room.h` Part I `setLights()` + `model.frag`: moonlight (directional, the main light; it shines in through a window that shows the moon), one point light at the room's imported lamp (brass lantern in the parlor, oil lamp in the bedroom), flashlight (spot). The lamp flickers by itself and turns red in horror; L = lamp brightness, F = flashlight | Lab 5 `6_multiple_lights` |
| 4 interactive objects per scene, range + angle, auto camera, several animation types, reset | `camera_interaction.h` Part E `findInteractable()`, `startInteraction()`, `applyAnim()`; camera fly in `main.cpp` render loop. Animations: ROTATE, TRANSLATE, SCALE, COLOUR | Lab 5 spot-light `dot > cos(angle)` test; Lab 2/4 transforms |
| Player model | `main.cpp` render loop (Part K): imported textured human (CesiumMan). Drawn under the camera with its own model matrix, hidden in 1st person | Lab 4 `Model` |
| Scene switching | `camera_interaction.h` Part D `switchScene()` | Lab 4 `keyCallback` |
| Horror toggle: shake, lights, objects move by themselves | `g_horror` / `g_horrorAmount` (`globals_scene.h` Part A), shake in the `main.cpp` render loop, `setLights()` (`lighting_room.h`), `horror` anims in `buildScenes()` (`globals_scene.h`) | Lab 2 `sin(t)` |
| Bonus: 5 sound effects | `sound.h`. Seven sounds: music, footsteps, wall bump, interaction, view change, horror, scene switch. A 5th on-screen button (or M) mutes them | none (outside lab); the mute button reuses the Lab 3 button code |

Interactive objects:
- **Parlor:** marble bust (translate), ornate mirror (colour), grandfather clock (scale), rocking chair (rotate).
- **Bedroom:** ceramic vase (scale), old suitcases (translate), gothic chair (rotate), painting (colour).

## Lab code vs. outside-lab code

The C++ code now lives in `main.cpp` + 4 section files, moved there unchanged: `globals_scene.h` (Parts A–B),
`camera_interaction.h` (Parts C–E), `views_input.h` (Parts F–H), `lighting_room.h` (Parts I–J); `main.cpp` keeps
`main()` and the render loop (Part K) and includes the 4 files at the place where those Parts used to be.

Every Part has a header with **REQUIREMENT / LAB CODE / EXACT LAB** (the original lab
lines copied as comments) / **OUTSIDE LAB**. Code that is not from a lab is wrapped in
`// >>> OUTSIDE LAB #n` … `// <<< OUTSIDE LAB #n`, or a single line ends in `// [OUTSIDE LAB #n]`.

Outside-lab code, counted as non-blank, non-comment code lines:

| # | What | Where | Lines |
| --- | --- | --- | --- |
| 1 | Scene / SceneObject / Anim structs (+ window position) + `addObject` / `makeInteractive` helpers | `globals_scene.h` (Part B) | 48 |
| 2 | Keep the player on the floor (y fixed) | `views_input.h` (Part H) | 1 |
| 3 | Third-person camera position, kept inside the room | `views_input.h` (Part F) | 6 |
| 4 | Which orthographic camera each view button uses | `views_input.h` (Part F) 3, `main.cpp` render loop 17 | 20 |
| 5 | Interaction system: timer, camera fly in/out, flashlight follows the focus camera | `camera_interaction.h` (Part E) 12, `main.cpp` render loop 17 | 29 |
| 6 | `applyAnim()`: rotate / translate / scale / colour | `camera_interaction.h` (Part E) 13, `main.cpp` Part K 2 | 15 |
| 7 | Horror: fade amount, camera shake, scary light values | `lighting_room.h` (Part I) 5, `main.cpp` render loop 5 | 10 |
| 8 | `uvScale` texture tiling | `model.vert` 2, `lighting_room.h` (Part J) 1, `main.cpp` Part K 1 | 4 |
| 9 | Use the diffuse map as specular when a model has none | `mesh.h` | 2 |
| 10 | `aiProcess_PreTransformVertices` flag | `model.h` | 3 |
| 11 | BONUS sounds (incl. mute) | `sound.h` 33, `views_input.h` 6, `main.cpp` 4, `globals_scene.h` 2, `camera_interaction.h` 1 | 46 |
| 12 | Scene switching | `camera_interaction.h` (Part D) | 8 |
| 13 | Lamp model glows with its light level | `main.cpp` Part K | 1 |

| Scope | Code lines | Outside lab | % |
| --- | --- | --- | --- |
| `main.cpp` + 4 section files (combined) | 781 | 153 | **19.6 %** |
| `main.cpp` + 4 section files, without the bonus sounds (#11) | 768 | 140 | **18.2 %** |
| Whole project (main.cpp + 4 section files, sound.h, mesh.h, model.h, shader.h, 4 shaders) | 1312 | 193 | **14.7 %** |

The split adds only structural lines (4 × `#pragma once`, 4 × `#include`, and a short header comment per
file); they are not counted, so the totals are the same as before the split.

## Assets

- **Furniture models and floor/wall textures:** [Poly Haven](https://polyhaven.com), CC0 (public domain), 1k textures.
- **Player model:** CesiumMan, © 2017 Cesium, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), from the [Khronos glTF Sample Assets](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/CesiumMan). One frame of its own walk animation was baked into a static OBJ, because the lab `Model` class has no skeletal animation (see `models/CesiumMan/LICENSE.txt`).
- **Moon-window picture, UI button images and sounds:** generated for this project (no third-party content).
