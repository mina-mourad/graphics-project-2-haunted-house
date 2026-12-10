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

| Requirement | Where (main.cpp) | Lab code |
| --- | --- | --- |
| 2 scenes, ≥ 8 different textured models each, no repeats, own model matrix | Part B `buildScenes()`: parlor has 12 models, bedroom has 12 | Lab 4 `Model` / `model = translate…scale` |
| Ground + boundaries | Part J `drawRoom()` (floor, walls, ceiling, moonlit window); Part H boundary checks | Lab 5 cube; Lab 3 Extra boundary check |
| W/S, A/D, arrows, time-based | Part H `processInput()` | Lab 4 `Lab4Camera.cpp` |
| 1st and 3rd person (upper body visible) | Part F `getPlayerCamera()` | Lab 4 `lookAt` |
| Top / Front / Side / Perspective buttons | Part F button quads + hit test; render loop ortho cameras | Lab 3 EBO quad, `pointInTriangle`, cursor → NDC; Lab 4 `glm::ortho` |
| 3 light types in shaders, changing | Part I `setLights()` + `model.frag`: moonlight (directional, the main light; it shines in through a window that shows the moon), one point light at the room's imported lamp (brass lantern in the parlor, oil lamp in the bedroom), flashlight (spot). The lamp flickers by itself and turns red in horror; L = lamp brightness, F = flashlight | Lab 5 `6_multiple_lights` |
| 4 interactive objects per scene, range + angle, auto camera, several animation types, reset | Part E `findInteractable()`, `startInteraction()`, `applyAnim()`. Animations: ROTATE, TRANSLATE, SCALE, COLOUR | Lab 5 spot-light `dot > cos(angle)` test; Lab 2/4 transforms |
| Player model | Imported textured human (CesiumMan). Drawn under the camera with its own model matrix, hidden in 1st person | Lab 4 `Model` |
| Scene switching | Part D `switchScene()` | Lab 4 `keyCallback` |
| Horror toggle: shake, lights, objects move by themselves | `g_horror` / `g_horrorAmount`, shake in render loop, `setLights()`, `horror` anims in `buildScenes()` | Lab 2 `sin(t)` |
| Bonus: 5 sound effects | `sound.h`. Seven sounds: music, footsteps, wall bump, interaction, view change, horror, scene switch. A 5th on-screen button (or M) mutes them | none (outside lab); the mute button reuses the Lab 3 button code |

Interactive objects:
- **Parlor:** marble bust (translate), ornate mirror (colour), grandfather clock (scale), rocking chair (rotate).
- **Bedroom:** ceramic vase (scale), old suitcases (translate), gothic chair (rotate), painting (colour).

## Lab code vs. outside-lab code

Every part of `main.cpp` has a header with **REQUIREMENT / LAB CODE / EXACT LAB** (the original lab
lines copied as comments) / **OUTSIDE LAB**. Code that is not from a lab is wrapped in
`// >>> OUTSIDE LAB #n` … `// <<< OUTSIDE LAB #n`, or a single line ends in `// [OUTSIDE LAB #n]`.

Outside-lab code, counted as non-blank, non-comment code lines:

| # | What | Lines |
| --- | --- | --- |
| 1 | Scene / SceneObject / Anim structs (+ window position) + `addObject` / `makeInteractive` helpers | 48 |
| 2 | Keep the player on the floor (y fixed) | 1 |
| 3 | Third-person camera position, kept inside the room | 6 |
| 4 | Which orthographic camera each view button uses | 20 |
| 5 | Interaction system: timer, camera fly in/out, flashlight follows the focus camera | 29 |
| 6 | `applyAnim()`: rotate / translate / scale / colour | 15 |
| 7 | Horror: fade amount, camera shake, scary light values | 10 |
| 8 | `uvScale` texture tiling (model.vert + 2 lines in main.cpp) | 4 |
| 9 | mesh.h: use the diffuse map as specular when a model has none | 2 |
| 10 | model.h: `aiProcess_PreTransformVertices` flag | 3 |
| 11 | BONUS sounds (`sound.h` incl. mute + `soundPlay` calls) | 46 |
| 12 | Scene switching | 8 |
| 13 | Lamp model glows with its light level | 1 |

| Scope | Code lines | Outside lab | % |
| --- | --- | --- | --- |
| `main.cpp` | 781 | 153 | **19.6 %** |
| `main.cpp` without the bonus sounds (#11) | 768 | 140 | **18.2 %** |
| Whole project (main.cpp, sound.h, mesh.h, model.h, shader.h, 4 shaders) | 1312 | 193 | **14.7 %** |

## Assets

- **Furniture models and floor/wall textures:** [Poly Haven](https://polyhaven.com), CC0 (public domain), 1k textures.
- **Player model:** CesiumMan, © 2017 Cesium, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), from the [Khronos glTF Sample Assets](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/CesiumMan). One frame of its own walk animation was baked into a static OBJ, because the lab `Model` class has no skeletal animation (see `models/CesiumMan/LICENSE.txt`).
- **Moon-window picture, UI button images and sounds:** generated for this project (no third-party content).
