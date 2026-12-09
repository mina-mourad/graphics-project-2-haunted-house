// =====================================================================================================
//  DMET 502 Computer Graphics - Winter 2026 - Project 2: 3D World Navigation
//  THEME : "The Abandoned Haunted House"
//          Scene 1 = The Haunted Parlor (living room)      Scene 2 = The Abandoned Master Bedroom
// =====================================================================================================
//  HOW THIS FILE IS DOCUMENTED (for grading)
//   Every part starts with a header block:
//     REQUIREMENT : the sentence(s) of the project description that this part satisfies
//     LAB CODE    : which lab file(s) the code is taken from
//     EXACT LAB   : the original lab lines copied as comments, so they can be compared
//     OUTSIDE LAB : what is NOT from any lab (the "missing" logic)
//   Every line that is not from a lab is wrapped between
//        // >>> OUTSIDE LAB #n ...        and        // <<< OUTSIDE LAB #n
//   or, for a single line, ends with   // [OUTSIDE LAB #n]
//
//  LAB FILES USED
//   Lab 2 : Template/main.cpp           -> sin(t) offsets / pulse, u_Tint colour multiply
//   Lab 3 : main.cpp, Lab3ExtraNotes.cpp -> keyCallback, mouseButtonCallback, cursor -> NDC,
//                                          triSign/pointInTriangle, EBO quad, u_Highlight,
//                                          boundary check (posX <= -1 || posX >= 1 ...)
//   Lab 4 : Lab4Camera.cpp              -> yaw/pitch camera, WASD + arrow keys (time based),
//                                          lookAt, perspective/ortho, mouse look, scroll zoom,
//                                          keyCallback switch, resetCamera, window title
//   Lab 4 : Template (3D models)        -> shader.h, mesh.h, model.h (Assimp), Model::Draw,
//                                          "model = translate/scale ... ourModel.Draw(ourShader)"
//   Lab 5 : 6_multiple_lights.cpp       -> dir + 4 point + spot light shader & uniforms,
//                                          cube VBO/VAO with normals+uv,
//                                          texture binding glActiveTexture/glBindTexture
//
//  OUTSIDE-LAB PARTS (short list - line count & percentage are in README.md)
//   #1  Scene / SceneObject / Anim structs + addObject()/makeInteractive() helpers (data tables)
//   #2  keep the player standing on the floor (y fixed)                                  (1 line)
//   #3  third-person camera position (behind + over the shoulder) kept inside the room
//   #4  view buttons: which orthographic camera to use for Top / Front / Side
//   #5  interaction system: range + viewing-angle test, camera fly-in/out, timer,
//       flashlight follows the focus camera while interacting
//   #6  applyAnim(): one function for rotate / translate / scale / colour animations
//   #7  horror effect: fade in/out amount, camera-shake offsets, scary light values
//   #8  uvScale in model.vert (texture tiling on floor/walls)                            (shader)
//   #9  mesh.h: use diffuse map as specular map when a model has none                   (2 lines)
//   #10 model.h: aiProcess_PreTransformVertices flag                                     (1 flag)
//   #11 BONUS sound effects (sound.h + the soundPlay calls + the MUTE button)
//   #12 scene switching (F1 / F2) = load the chosen scene's start position
// =====================================================================================================
//  CONTROLS
//   W/S/A/D move   Arrow keys turn   Left Shift run   Right mouse + drag = look   Scroll = zoom
//   E  interact (only when close enough AND looking at the object)
//   1 TOP  2 FRONT  3 SIDE  4 PERSPECTIVE (press again = toggle 1st / 3rd person)  (or click buttons)
//   H  horror effect on/off      F flashlight on/off      L lamp colour (warm/green/blue/off)
//   M  mute / unmute (or click the 5th button)
//   F1 Haunted Parlor   F2 Master Bedroom   R reset player   Esc quit
// =====================================================================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"   // Lab 4 template (reads model.vert / model.frag from files)
#include "model.h"    // Lab 4 template (Assimp -> Mesh list, TextureFromFile)
#include "sound.h"    // BONUS, OUTSIDE LAB #11

// =====================================================================================================
// PART A - CAMERA / PLAYER GLOBALS
// REQUIREMENT : "We have a character (the player) that navigates the world. This character has a
//               camera attached to it." / "Movement must be time-based"
// LAB CODE    : Lab 4 - Lab4Camera.cpp (globals copied, values changed for a walking person)
// EXACT LAB   :
//   int g_screenWidth = 1280;  int g_screenHeight = 720;
//   const glm::vec3 CAMERA_START_POS(0.0f, 4.0f, 12.0f);
//   const float CAMERA_START_YAW = -90.0f;   const float START_FOV = 45.0f;
//   glm::vec3 g_cameraPos = CAMERA_START_POS;
//   glm::vec3 g_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); ... g_cameraRight ... g_cameraUp
//   const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);
//   float g_yaw = CAMERA_START_YAW;  float g_pitch = CAMERA_START_PITCH;  float g_fov = START_FOV;
//   const float NEAR_PLANE = 0.1f;  const float FAR_PLANE = 100.0f;
//   const float MOVE_SPEED = 5.0f;  const float SPRINT_MULTIPLIER = 3.0f;
//   const float MOUSE_SENSITIVITY = 0.1f;  const float ARROW_TURN_SPEED = 90.0f;
//   bool g_mouseLookActive = false;  bool g_firstMouse = true;  double g_lastMouseX, g_lastMouseY;
// NOTE: g_cameraPos is the PLAYER'S EYES (first-person camera). The player model stands under it.
// =====================================================================================================
int g_screenWidth = 1280;
int g_screenHeight = 720;

const float START_FOV = 60.0f;
const float EYE_HEIGHT = 1.65f;              // a 1.8 m tall person

glm::vec3 g_cameraPos = glm::vec3(0.0f, EYE_HEIGHT, 3.8f);
glm::vec3 g_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 g_cameraRight = glm::vec3(1.0f, 0.0f, 0.0f);
glm::vec3 g_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);

float g_yaw = -90.0f;
float g_pitch = 0.0f;
float g_fov = START_FOV;

const float NEAR_PLANE = 0.1f;
const float FAR_PLANE = 100.0f;

const float MOVE_SPEED = 2.5f;               // walking speed (m/s)
const float SPRINT_MULTIPLIER = 2.0f;
const float MOUSE_SENSITIVITY = 0.1f;
const float ARROW_TURN_SPEED = 90.0f;

bool   g_mouseLookActive = false;
bool   g_firstMouse = true;
double g_lastMouseX = 0.0;
double g_lastMouseY = 0.0;

// ---- views (Part F) ----
enum ViewMode { VIEW_TOP = 0, VIEW_FRONT = 1, VIEW_SIDE = 2, VIEW_PERSPECTIVE = 3 };
int  g_viewMode = VIEW_PERSPECTIVE;
bool g_thirdPerson = false;                  // false = first person, true = third person

// ---- lights / horror (Parts H, I) ----
bool  g_horror = false;                      // H key
float g_horrorAmount = 0.0f;                 // 0..1, fades in/out so the horror starts "slowly"
bool  g_flashlightOn = true;                 // F key
int   g_lampMode = 0;                        // L key
const glm::vec3 LAMP_COLORS[4] = {
    glm::vec3(1.0f, 0.62f, 0.28f),           // warm candle light
    glm::vec3(0.35f, 1.0f, 0.45f),           // ghostly green
    glm::vec3(0.45f, 0.6f, 1.0f),            // cold blue
    glm::vec3(0.0f)                          // off
};
const char* LAMP_NAMES[4] = { "Candle", "Ghost green", "Cold blue", "Off" };

const float WINDOW_W = 1.4f, WINDOW_H = 1.7f; // moonlit window size (m)
unsigned int g_windowFrameTex = 0;           // wood texture of the window frame

// ---- player model (simple human) ----
bool g_playerMoving = false;                 // W/A/S/D held -> arms and legs swing

// ---- sounds (BONUS) ----
bool g_footstepsPlaying = false;             // [OUTSIDE LAB #11]
bool g_wasHittingWall = false;               // [OUTSIDE LAB #11]

// =====================================================================================================
// PART B - SCENE DATA (two rooms, each built from imported models)
// REQUIREMENT : "Build two different rooms (venues or scenes) from the chosen theme."
//               "Each scene must consist of a minimum of 8 imported 3D models ... No repeated models
//               are allowed between scenes or within the same scene." "Place each model using its own
//               model matrix (translation, rotation, and scale)." "Include a ground surface"
//               "Each scene has boundaries"
// LAB CODE    : Lab 4 Template - "Model ourModel("models/backpack/backpack.obj");" for every model,
//               and the per-model translate / rotate / scale values used in Part K.
// OUTSIDE LAB : #1 - the structs below only GROUP the values each model needs so both scenes can be
//               written as short tables (Scene 1 = 11 models, Scene 2 = 12 models, all different).
// =====================================================================================================
// >>> OUTSIDE LAB #1 : data structures + 2 helper functions
enum AnimType { ANIM_NONE, ANIM_ROTATE, ANIM_TRANSLATE, ANIM_SCALE, ANIM_COLOR };

struct Anim {
    int type = ANIM_NONE;
    glm::vec3 axis = glm::vec3(0.0f);        // rotate/translate axis, or target colour for ANIM_COLOR
    float amount = 0.0f;                     // degrees / metres / extra scale
    float speed = 0.0f;                      // used inside sin(t * speed)
};

struct SceneObject {
    std::string file;                        // folder + file name inside models/
    std::string label;                       // shown in the window title when interactive
    Model* model = nullptr;
    glm::vec3 pos = glm::vec3(0.0f);
    float rotY = 0.0f;
    float scale = 1.0f;
    Anim horror;                             // moves by itself while the horror effect is on
    Anim interact;                           // ANIM_NONE = not interactive
    float range = 0.0f;                      // interaction distance (m)
    float maxAngle = 0.0f;                   // interaction viewing angle (degrees)
    glm::vec3 camPos = glm::vec3(0.0f);      // predefined camera position for the interaction
    glm::vec3 camTarget = glm::vec3(0.0f);   // the point the camera looks at (object centre)
};

struct Scene {
    std::string name;
    float halfX, halfZ, height;              // room size -> boundaries
    unsigned int floorTex, wallTex, ceilingTex;
    glm::vec3 lightPos[4];
    glm::vec3 lightColor[4];                 // used by the ghost orbs (lights 2 and 3)
    glm::vec3 windowPos;                     // centre of the moonlit window (inside face of a wall)
    float windowRotY;                        // -90 = window in the right wall, 90 = in the left wall
    std::vector<SceneObject> objects;
};

std::vector<Scene> g_scenes;
int g_currentScene = 0;

void addObject(Scene& s, const std::string& file, glm::vec3 pos, float rotY, float scale, Anim horror = Anim())
{
    SceneObject o;
    o.file = file;
    o.model = new Model("models/" + file + "/" + file + ".gltf");   // Lab 4: Model ourModel("models/...");
    o.pos = pos;  o.rotY = rotY;  o.scale = scale;  o.horror = horror;
    s.objects.push_back(o);
}

void makeInteractive(Scene& s, const std::string& label, Anim anim, float range, float maxAngle,
                     glm::vec3 camPos, glm::vec3 camTarget)
{
    SceneObject& o = s.objects.back();
    o.label = label;  o.interact = anim;  o.range = range;  o.maxAngle = maxAngle;
    o.camPos = camPos;  o.camTarget = camTarget;
}
// <<< OUTSIDE LAB #1

void buildScenes()
{
    // ---------------- SCENE 1 : THE HAUNTED PARLOR (12 m x 10 m, 3.5 m high) ----------------------
    // 11 imported models. Interactive (4): rocking chair = ROTATE, grandfather clock = SCALE,
    // ornate mirror = COLOUR, marble bust = TRANSLATE  -> 4 different animation types.
    Scene parlor;
    parlor.name = "The Haunted Parlor";
    parlor.halfX = 6.0f;  parlor.halfZ = 5.0f;  parlor.height = 3.5f;
    parlor.floorTex = TextureFromFile("wood_floor_worn.jpg", "textures");       // Lab 4 model.h
    parlor.wallTex = TextureFromFile("decrepit_wallpaper.jpg", "textures");
    parlor.ceilingTex = TextureFromFile("dark_paneled_wood.jpg", "textures");
    //                         position                      rotY   scale  horror animation (H key)
    addObject(parlor, "sofa_03",             glm::vec3(-5.40f, 0.00f,  0.00f),  90.0f, 1.00f);
    addObject(parlor, "gothic_coffee_table", glm::vec3(-3.60f, 0.00f,  0.00f),   0.0f, 0.90f);
    addObject(parlor, "brass_candleholders", glm::vec3(-3.60f, 0.50f,  0.00f),  90.0f, 0.80f);
    addObject(parlor, "ArmChair_01",         glm::vec3(-3.60f, 0.00f,  2.00f), 180.0f, 1.00f,
              Anim{ ANIM_TRANSLATE, glm::vec3(1.0f, 0.0f, 0.0f), 0.6f, 0.8f });   // slides on its own
    addObject(parlor, "Chandelier_03",       glm::vec3( 0.00f, 3.50f,  0.00f),   0.0f, 1.20f,
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 12.0f, 1.5f });     // swings
    addObject(parlor, "ClassicConsole_01",   glm::vec3( 0.00f, 0.00f, -4.60f),   0.0f, 1.00f);
    addObject(parlor, "fancy_picture_frame_01", glm::vec3(0.00f, 2.10f, -4.98f), 0.0f, 1.80f);
    addObject(parlor, "marble_bust_01",      glm::vec3( 0.35f, 0.95f, -4.65f),   0.0f, 1.20f);
    makeInteractive(parlor, "Marble Bust (levitates)", Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.45f, 3.0f },
                    2.6f, 35.0f, glm::vec3(0.35f, 1.45f, -3.35f), glm::vec3(0.35f, 1.40f, -4.65f));
    addObject(parlor, "ornate_mirror_01",    glm::vec3(-2.60f, 1.75f, -4.98f),   0.0f, 1.60f);
    makeInteractive(parlor, "Ornate Mirror (bleeds red)", Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.05f, 0.05f), 1.0f, 6.0f },
                    2.6f, 35.0f, glm::vec3(-2.60f, 1.70f, -3.50f), glm::vec3(-2.60f, 1.69f, -4.95f));
    addObject(parlor, "vintage_grandfather_clock_01", glm::vec3(4.60f, 0.00f, -4.76f), 0.0f, 1.00f);
    makeInteractive(parlor, "Grandfather Clock (breathes)", Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.15f, 5.0f },
                    2.8f, 35.0f, glm::vec3(4.40f, 1.25f, -2.30f), glm::vec3(4.60f, 1.10f, -4.70f));
    addObject(parlor, "Rockingchair_01",     glm::vec3( 3.60f, -0.10f, 1.20f), -90.0f, 1.00f,
              Anim{ ANIM_ROTATE, glm::vec3(1.0f, 0.0f, 0.0f), 10.0f, 2.5f });     // rocks on its own
    makeInteractive(parlor, "Rocking Chair (rocks)", Anim{ ANIM_ROTATE, glm::vec3(1.0f, 0.0f, 0.0f), 14.0f, 4.0f },
                    2.6f, 35.0f, glm::vec3(2.40f, 1.15f, 1.45f), glm::vec3(3.60f, 0.55f, 1.20f));
    // lights: 0 = candles on the coffee table, 1 = chandelier, 2 & 3 = floating ghost orbs
    parlor.lightPos[0] = glm::vec3(-3.6f, 1.25f, 0.0f);   parlor.lightColor[0] = glm::vec3(1.0f);
    parlor.lightPos[1] = glm::vec3( 0.0f, 2.65f, 0.0f);   parlor.lightColor[1] = glm::vec3(1.0f);
    parlor.lightPos[2] = glm::vec3( 3.0f, 1.80f, -2.5f);  parlor.lightColor[2] = glm::vec3(0.5f, 0.7f, 1.0f);
    parlor.lightPos[3] = glm::vec3(-1.5f, 1.50f, -3.0f);  parlor.lightColor[3] = glm::vec3(0.4f, 1.0f, 0.5f);
    // the moon (directional light) shines in through a window in the right wall, next to the rocking chair
    parlor.windowPos = glm::vec3(5.99f, 1.85f, -1.50f);   parlor.windowRotY = -90.0f;
    g_scenes.push_back(parlor);

    // ---------------- SCENE 2 : THE ABANDONED MASTER BEDROOM (10 m x 10 m, 3.2 m high) ------------
    // 12 imported models (none of them used in the parlor). Interactive (4): gothic chair = ROTATE,
    // suitcase = TRANSLATE, vase = SCALE, painting = COLOUR.
    Scene bedroom;
    bedroom.name = "The Abandoned Master Bedroom";
    bedroom.halfX = 5.0f;  bedroom.halfZ = 5.0f;  bedroom.height = 3.2f;
    bedroom.floorTex = TextureFromFile("old_planks_02.jpg", "textures");
    bedroom.wallTex = TextureFromFile("worn_cracked_plaster.jpg", "textures");
    bedroom.ceilingTex = TextureFromFile("worn_plaster_wall.jpg", "textures");
    addObject(bedroom, "GothicBed_01",         glm::vec3( 0.00f, 0.00f, -3.90f),   0.0f, 1.00f,
              Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.35f, 1.0f });  // levitates slowly
    addObject(bedroom, "ClassicNightstand_01", glm::vec3(-1.30f, 0.00f, -4.70f),   0.0f, 1.00f);
    addObject(bedroom, "vintage_oil_lamp",     glm::vec3(-1.30f, 0.70f, -4.70f),   0.0f, 0.80f);
    addObject(bedroom, "GothicCommode_01",     glm::vec3(-4.65f, 0.00f, -1.20f),  90.0f, 1.00f);
    addObject(bedroom, "GothicCabinet_01",     glm::vec3( 4.35f, 0.00f, -2.60f), -90.0f, 1.00f,
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 2.5f, 18.0f });     // trembles
    addObject(bedroom, "treasure_chest",       glm::vec3( 0.00f, 0.00f, -2.45f),   0.0f, 0.90f);
    addObject(bedroom, "lantern_chandelier_01", glm::vec3(0.00f, 3.20f, -0.50f),   0.0f, 1.00f,
              Anim{ ANIM_ROTATE, glm::vec3(1.0f, 0.0f, 0.0f), 14.0f, 1.3f });     // swings
    addObject(bedroom, "spinning_wheel_01",    glm::vec3(-3.60f, 0.00f,  3.40f),  45.0f, 1.00f,
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 40.0f, 0.7f });     // turns by itself
    addObject(bedroom, "antique_ceramic_vase_01", glm::vec3(-4.65f, 1.21f, -1.20f), 0.0f, 1.00f);
    makeInteractive(bedroom, "Ceramic Vase (swells)", Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.6f, 4.0f },
                    2.6f, 35.0f, glm::vec3(-3.55f, 1.60f, -1.20f), glm::vec3(-4.65f, 1.45f, -1.20f));
    addObject(bedroom, "vintage_suitcase",     glm::vec3( 3.90f, 0.00f,  0.60f), -90.0f, 0.80f);
    makeInteractive(bedroom, "Old Suitcases (jump)", Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.6f, 8.0f },
                    2.5f, 35.0f, glm::vec3(2.90f, 0.90f, 0.60f), glm::vec3(3.90f, 0.45f, 0.60f));
    addObject(bedroom, "WoodenChair_01",       glm::vec3( 2.60f, 0.00f,  2.60f), -135.0f, 0.75f);
    makeInteractive(bedroom, "Gothic Chair (spins)", Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 180.0f, 3.0f },
                    2.8f, 35.0f, glm::vec3(1.65f, 1.20f, 1.65f), glm::vec3(2.60f, 0.85f, 2.60f));
    addObject(bedroom, "fancy_picture_frame_02", glm::vec3(0.00f, 2.35f, -4.98f),  0.0f, 1.50f);
    makeInteractive(bedroom, "Portrait (turns blood red)", Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.0f, 0.0f), 1.0f, 8.0f },
                    3.6f, 30.0f, glm::vec3(0.00f, 2.30f, -3.40f), glm::vec3(0.00f, 2.35f, -4.95f));
    // lights: 0 = oil lamp on the nightstand, 1 = lantern chandelier, 2 & 3 = ghost orbs
    bedroom.lightPos[0] = glm::vec3(-1.3f, 1.25f, -4.55f); bedroom.lightColor[0] = glm::vec3(1.0f);
    bedroom.lightPos[1] = glm::vec3( 0.0f, 2.55f, -0.50f); bedroom.lightColor[1] = glm::vec3(1.0f);
    bedroom.lightPos[2] = glm::vec3( 3.0f, 1.60f, -0.50f); bedroom.lightColor[2] = glm::vec3(0.8f, 0.4f, 1.0f);
    bedroom.lightPos[3] = glm::vec3(-2.5f, 1.90f,  2.00f); bedroom.lightColor[3] = glm::vec3(0.4f, 0.9f, 1.0f);
    // the moon shines in through a window in the left wall, between the commode and the spinning wheel
    bedroom.windowPos = glm::vec3(-4.99f, 1.70f, 1.30f);  bedroom.windowRotY = 90.0f;
    g_scenes.push_back(bedroom);
}

// =====================================================================================================
// PART C - CAMERA VECTORS / RESET
// LAB CODE  : Lab 4 - Lab4Camera.cpp -> updateCameraVectors(), clampPitch(), resetCamera()  (exact)
// EXACT LAB :
//   front.x = std::cos(yawRad) * std::cos(pitchRad);
//   front.y = std::sin(pitchRad);
//   front.z = std::sin(yawRad) * std::cos(pitchRad);
//   g_cameraFront = glm::normalize(front);
//   g_cameraRight = glm::normalize(glm::cross(g_cameraFront, WORLD_UP));
//   g_cameraUp = glm::normalize(glm::cross(g_cameraRight, g_cameraFront));
//   void resetCamera() { g_cameraPos = CAMERA_START_POS; g_yaw = CAMERA_START_YAW; ... updateCameraVectors(); }
// =====================================================================================================
void updateCameraVectors()
{
    float yawRad = glm::radians(g_yaw);
    float pitchRad = glm::radians(g_pitch);

    glm::vec3 front;
    front.x = std::cos(yawRad) * std::cos(pitchRad);
    front.y = std::sin(pitchRad);
    front.z = std::sin(yawRad) * std::cos(pitchRad);
    g_cameraFront = glm::normalize(front);

    g_cameraRight = glm::normalize(glm::cross(g_cameraFront, WORLD_UP));
    g_cameraUp = glm::normalize(glm::cross(g_cameraRight, g_cameraFront));
}

void clampPitch()
{
    if (g_pitch > 89.0f) g_pitch = 89.0f;
    if (g_pitch < -89.0f) g_pitch = -89.0f;
}

void resetCamera()   // every scene starts at the front door, looking into the room
{
    g_cameraPos = glm::vec3(0.0f, EYE_HEIGHT, g_scenes[g_currentScene].halfZ - 1.2f);
    g_yaw = -90.0f;
    g_pitch = 0.0f;
    g_fov = START_FOV;
    updateCameraVectors();
}

// =====================================================================================================
// PART D - SCENE SWITCHING
// REQUIREMENT : "switching between different scenes is done using a keypress. Switching between scenes
//               is done at any time ... The player should have the freedom to choose which scene to
//               navigate to at any time" -> F1 = Parlor, F2 = Bedroom (any order, any time)
// LAB CODE    : Lab 4 keyCallback switch (Part G) + resetCamera() above
// =====================================================================================================
int g_activeObject = -1;   // forward declaration of the interaction state (Part E)

// >>> OUTSIDE LAB #12
void switchScene(int index)
{
    if (index == g_currentScene) return;
    g_currentScene = index;
    g_activeObject = -1;     // cancel any running interaction
    resetCamera();
    soundPlay("door");       // [OUTSIDE LAB #11] BONUS: switching between scenes
}
// <<< OUTSIDE LAB #12

// =====================================================================================================
// PART E - OBJECT INTERACTIONS
// REQUIREMENT : "Four objects (imported models) must be interactive":
//   - "The player triggers an interaction when it comes close to an object."
//   - "The object must visibly respond ... Using multiple types of animation is mandatory."
//       -> per scene: ROTATE, TRANSLATE, SCALE and COLOUR change (4 different types)
//   - "Each object must have its own interaction range and camera position, defined by a specific
//      distance and viewing angle. The interaction should only be triggered by pressing a designated
//      key (E) when the player is within the object's required distance and viewing angle. Pressing
//      the interaction key while outside this range must not trigger any action."
//   - "Once an interaction is triggered, the camera must automatically move to the predefined position
//      and angle associated with that object, focusing on it so that the object occupies most of the
//      camera's view."
//   - "After the interaction, the camera must return to normal navigation and the object must return
//      to its initial state (reset position, color or size)."
// LAB CODE    :
//   Lab 5 spotlight cone test (in the shader):  "is the fragment inside the cone?"
//       float theta = dot(lightDir, normalize(-light.direction));   inside when theta > cutOff
//       lightingShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
//     -> the SAME test decides "is the player looking at the object?":
//        theta = dot(playerFront, directionToObject)  >  glm::cos(glm::radians(maxAngle))
//   Lab 2 : float pulse = 0.75f + 0.25f * sin(t * 2.0f);   float offsetX = sin(t) * 0.5f;
//     -> the wave used by every animation (applyAnim)
//   Lab 4 : model = glm::translate / glm::rotate / glm::scale (spinning & orbiting cubes)
//   Lab 3 : vec3 finalColor = mix(vColor, vec3(1.0, 1.0, 0.0), u_Highlight);   -> colour change
// OUTSIDE LAB : #5 the timer/state (fly in 1 s -> animate 3.5 s -> fly back 1 s) and the camera
//               fly using glm::mix; #6 applyAnim() choosing the animation type.
// =====================================================================================================
// >>> OUTSIDE LAB #5 : interaction state
float g_interactTime = 0.0f;
int   g_hoverObject = -1;                    // object the player can interact with right now
const float FLY_TIME = 1.0f;
const float ANIM_TIME = 3.5f;
// <<< OUTSIDE LAB #5

// returns the index of the closest interactive object that is in RANGE and inside the VIEWING ANGLE
int findInteractable()
{
    Scene& s = g_scenes[g_currentScene];
    glm::vec3 flatFront = glm::normalize(glm::vec3(g_cameraFront.x, 0.0f, g_cameraFront.z));
    int best = -1;
    float bestDist = 1000.0f;
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        const SceneObject& o = s.objects[i];
        if (o.interact.type == ANIM_NONE) continue;
        glm::vec3 toObject = o.camTarget - g_cameraPos;
        toObject.y = 0.0f;
        float distance = glm::length(toObject);
        float theta = glm::dot(flatFront, glm::normalize(toObject));            // Lab 5 spotlight
        if (distance < o.range && theta > glm::cos(glm::radians(o.maxAngle)) && distance < bestDist)
        {
            best = i;
            bestDist = distance;
        }
    }
    return best;
}

void startInteraction()          // E key
{
    if (g_activeObject >= 0) return;          // already interacting
    int i = findInteractable();
    if (i < 0) return;                        // outside range / angle -> NO action
    g_activeObject = i;                       // [OUTSIDE LAB #5]
    g_interactTime = 0.0f;                    // [OUTSIDE LAB #5]
    soundPlay("creak");                       // [OUTSIDE LAB #11] BONUS: object interaction
}

// >>> OUTSIDE LAB #5 : 0 -> 1 -> 0 while the object animates, so it always ends in its initial state
float interactionEnvelope()
{
    float a = g_interactTime - FLY_TIME;
    if (a <= 0.0f || a >= ANIM_TIME) return 0.0f;
    return std::sin(3.14159f * a / ANIM_TIME);
}
// <<< OUTSIDE LAB #5

// >>> OUTSIDE LAB #6 : one function for the four animation types (uses Lab 2/3/4 operations)
glm::mat4 applyAnim(glm::mat4 model, const Anim& a, float t, float amount, glm::vec3& tint)
{
    float wave = std::sin(t * a.speed);                                        // Lab 2: sin(t)
    if (a.type == ANIM_ROTATE)
        model = glm::rotate(model, glm::radians(a.amount * wave * amount), a.axis);           // Lab 4
    if (a.type == ANIM_TRANSLATE)
        model = glm::translate(model, a.axis * (a.amount * amount * (0.5f + 0.5f * wave)));   // Lab 4
    if (a.type == ANIM_SCALE)
        model = glm::scale(model, glm::vec3(1.0f + a.amount * amount * (0.75f + 0.25f * wave))); // Lab 2 pulse
    if (a.type == ANIM_COLOR)
        tint = glm::mix(glm::vec3(1.0f), a.axis, amount * (0.75f + 0.25f * wave));          // Lab 3 mix
    return model;
}
// <<< OUTSIDE LAB #6

// =====================================================================================================
// PART F - VIEW BUTTONS (Top / Front / Side / Perspective)
// REQUIREMENT : Camera: "First-Person Perspective (the camera is the player's eyes) and Third-Person
//               Perspective (the camera floats behind or over the shoulder of the player - the upper
//               part of the player is visible)."
//               View buttons: "Top - the scene from directly above, Front - from the front, Side - from
//               the side, Perspective - the camera toggles between two perspective views."
//               "The screen must show four separate buttons ... Each view must frame the whole scene.
//               The player must also be able to return to normal navigation, and we must be able to
//               move the player normally in every view."
// LAB CODE    : Lab 4 - Lab4Camera.cpp
//   EXACT LAB : glm::mat4 view = glm::lookAt(g_cameraPos, g_cameraPos + g_cameraFront, g_cameraUp);
//               float orthoHalfH = g_orthoHalfHeight;  float orthoHalfW = g_orthoHalfHeight * aspect;
//               glm::mat4 projection = glm::ortho(-orthoHalfW, orthoHalfW, -orthoHalfH, orthoHalfH, NEAR_PLANE, FAR_PLANE);
//               //glm::mat4 projection = glm::perspective(glm::radians(g_fov), aspect, NEAR_PLANE, FAR_PLANE);
// OUTSIDE LAB : #3 third-person camera placement; #4 which ortho camera each button uses.
//   Top/Front/Side use the Lab 4 ORTHOGRAPHIC projection sized to the room, so the whole scene is
//   framed. The ortho camera sits just inside a wall / under the ceiling, so that wall is behind it.
//   WASD still moves the player in every view (the player model is drawn in those views).
//   A 5th button (same Lab 3 quad + hit test) mutes / unmutes the sound (BONUS, #11).
// =====================================================================================================
void selectView(int view)
{
    // >>> OUTSIDE LAB #4
    if (view == VIEW_PERSPECTIVE && g_viewMode == VIEW_PERSPECTIVE)
        g_thirdPerson = !g_thirdPerson;      // 4 again = toggle first / third person
    g_viewMode = view;                       // 4 from Top/Front/Side = back to normal navigation
    // <<< OUTSIDE LAB #4
    soundPlay("whoosh");                     // [OUTSIDE LAB #11] BONUS: camera views
}

// 5th on-screen button (MUTE) and the M key
// >>> OUTSIDE LAB #11 : BONUS - mute / unmute every sound
void toggleMute()
{
    g_soundMuted = !g_soundMuted;
    if (g_soundMuted) { soundStop("music"); soundStop("steps"); g_footstepsPlaying = false; }
    else soundPlay("music", true);
}
// <<< OUTSIDE LAB #11

// the normal-navigation camera (first or third person) -> eye + target
void getPlayerCamera(glm::vec3& eye, glm::vec3& target)
{
    if (!g_thirdPerson)                      // first person: Lab 4 lookAt(pos, pos + front, up)
    {
        eye = g_cameraPos;
        target = g_cameraPos + g_cameraFront;
        return;
    }
    // >>> OUTSIDE LAB #3 : behind the player, a bit above and to the right (over the shoulder)
    const Scene& s = g_scenes[g_currentScene];
    glm::vec3 flatFront = glm::normalize(glm::vec3(g_cameraFront.x, 0.0f, g_cameraFront.z));
    eye = g_cameraPos - flatFront * 2.2f + g_cameraRight * 0.45f + glm::vec3(0.0f, 0.35f, 0.0f);
    eye.x = glm::clamp(eye.x, -s.halfX + 0.2f, s.halfX - 0.2f);   // stay inside the room
    eye.z = glm::clamp(eye.z, -s.halfZ + 0.2f, s.halfZ - 0.2f);
    target = g_cameraPos + g_cameraFront * 3.0f;
    // <<< OUTSIDE LAB #3
}

// ---- the 2D button quad (used for drawing AND for mouse clicks) ----
// LAB CODE : Lab 3 - circleTransform = glm::translate(...); circleTransform = glm::scale(...);
glm::mat4 buttonTransform(int i)
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(-0.80f + i * 0.31f, 0.92f, 0.0f));
    return glm::scale(transform, glm::vec3(0.29f, 0.09f, 1.0f));
}

// LAB CODE : Lab 3 - main.cpp -> triSign() and pointInTriangle()  (copied exactly)
float triSign(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3)
{
    return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}
bool pointInTriangle(glm::vec2 pt, glm::vec2 a, glm::vec2 b, glm::vec2 c)
{
    float d1 = triSign(pt, a, b);
    float d2 = triSign(pt, b, c);
    float d3 = triSign(pt, c, a);

    bool hasNeg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool hasPos = (d1 > 0) || (d2 > 0) || (d3 > 0);

    return !(hasNeg && hasPos);
}

// =====================================================================================================
// PART G - INPUT CALLBACKS
// REQUIREMENT : keyboard keys for: views (1-4), interaction (E), horror toggle (H), lights (F, L),
//               scenes (F1/F2). Mouse can also press the on-screen buttons.
// LAB CODE    : Lab 4 - Lab4Camera.cpp -> framebufferSizeCallback, mouseButtonCallback (right button
//               = mouse look), cursorPosCallback, scrollCallback, keyCallback (switch on key)
//               Lab 3 - main.cpp -> mouseButtonCallback (left button) + cursor -> NDC + pointInTriangle
// EXACT LAB 3 :
//   glm::vec2 cursorNDC((2.0f * (float)mouseX) / screenW - 1.0f, 1.0f - (2.0f * (float)mouseY) / screenH);
//   glm::vec2 a = glm::vec2(triangleTransform * glm::vec4(cornerA, 0.0f, 1.0f));
//   bool hovering = pointInTriangle(cursorNDC, a, b, c);
// EXACT LAB 4 :
//   void keyCallback(...) { if (action != GLFW_PRESS) return; switch (key) { case GLFW_KEY_ESCAPE: ...
//       case GLFW_KEY_F: g_wireframe = !g_wireframe; ...   case GLFW_KEY_R: resetCamera(); break; } }
// =====================================================================================================
void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height)
{
    g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/)
{
    // Lab 3: LEFT click -> on-screen buttons (two triangles per button quad)
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        glm::vec2 cursorNDC(
            (2.0f * (float)mouseX) / g_screenWidth - 1.0f,
            1.0f - (2.0f * (float)mouseY) / g_screenHeight);
        for (int i = 0; i < 5; i++)          // 4 view buttons + the MUTE button
        {
            glm::mat4 t = buttonTransform(i);
            glm::vec2 a = glm::vec2(t * glm::vec4(-0.5f, -0.5f, 0.0f, 1.0f));
            glm::vec2 b = glm::vec2(t * glm::vec4( 0.5f, -0.5f, 0.0f, 1.0f));
            glm::vec2 c = glm::vec2(t * glm::vec4( 0.5f,  0.5f, 0.0f, 1.0f));
            glm::vec2 d = glm::vec2(t * glm::vec4(-0.5f,  0.5f, 0.0f, 1.0f));
            if (pointInTriangle(cursorNDC, a, b, c) || pointInTriangle(cursorNDC, c, d, a))
            {
                if (i < 4) selectView(i);
                else toggleMute();
            }
        }
    }

    // Lab 4: RIGHT button held -> mouse look
    if (button != GLFW_MOUSE_BUTTON_RIGHT) return;

    if (action == GLFW_PRESS) {
        g_mouseLookActive = true;
        g_firstMouse = true;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else if (action == GLFW_RELEASE) {
        g_mouseLookActive = false;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

void cursorPosCallback(GLFWwindow* /*window*/, double xpos, double ypos)
{
    if (!g_mouseLookActive || g_activeObject >= 0) return;

    if (g_firstMouse) {
        g_lastMouseX = xpos;
        g_lastMouseY = ypos;
        g_firstMouse = false;
        return;
    }

    float xOffset = static_cast<float>(xpos - g_lastMouseX);
    float yOffset = static_cast<float>(g_lastMouseY - ypos);
    g_lastMouseX = xpos;
    g_lastMouseY = ypos;

    g_yaw += xOffset * MOUSE_SENSITIVITY;
    g_pitch += yOffset * MOUSE_SENSITIVITY;
    clampPitch();
    updateCameraVectors();
}

void scrollCallback(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset)
{
    g_fov -= static_cast<float>(yoffset) * 2.0f;
    g_fov = glm::clamp(g_fov, 10.0f, 100.0f);
}

void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action != GLFW_PRESS) return;

    switch (key) {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, true); break;
    case GLFW_KEY_R:      resetCamera(); break;
    // view buttons
    case GLFW_KEY_1:      selectView(VIEW_TOP); break;
    case GLFW_KEY_2:      selectView(VIEW_FRONT); break;
    case GLFW_KEY_3:      selectView(VIEW_SIDE); break;
    case GLFW_KEY_4:      selectView(VIEW_PERSPECTIVE); break;
    // interaction
    case GLFW_KEY_E:      startInteraction(); break;
    // horror effect toggle (any scene, any time)
    case GLFW_KEY_H:
        g_horror = !g_horror;
        if (g_horror) soundPlay("horror");   // [OUTSIDE LAB #11] BONUS: horror toggle
        break;
    // lights change with keys (Lab 4: case GLFW_KEY_F: g_wireframe = !g_wireframe;)
    case GLFW_KEY_F:      g_flashlightOn = !g_flashlightOn; break;
    case GLFW_KEY_L:      g_lampMode = (g_lampMode + 1) % 4; break;
    case GLFW_KEY_M:      toggleMute(); break;      // BONUS: mute button
    // scenes
    case GLFW_KEY_F1:     switchScene(0); break;
    case GLFW_KEY_F2:     switchScene(1); break;
    }
}

// =====================================================================================================
// PART H - KEYBOARD NAVIGATION + BOUNDARIES
// REQUIREMENT : "W/S forward/backward, A/D left/right, Arrow keys turn the view left, right, up, and
//               down." "Movement must be time-based, so speed stays the same at any frame rate."
//               "Each scene has boundaries meaning that the player cannot move outside of these
//               boundaries (left, right, forward and backward)."
// LAB CODE    : Lab 4 - Lab4Camera.cpp -> processInput()  (exact, E/Q fly up/down removed because E
//               is the interaction key and the player walks on the floor)
//               Lab 3 - Lab3ExtraNotes.cpp -> boundary check
// EXACT LAB 4 :
//   float speed = MOVE_SPEED * deltaTime;
//   if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) speed *= SPRINT_MULTIPLIER;
//   if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_cameraPos += g_cameraFront * speed;
//   if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_cameraPos -= g_cameraFront * speed;
//   if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_cameraPos += g_cameraRight * speed;
//   if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_cameraPos -= g_cameraRight * speed;
//   float turn = ARROW_TURN_SPEED * deltaTime;  bool turned = false;
//   if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) { g_yaw -= turn; turned = true; } ...
//   if (turned) { clampPitch(); updateCameraVectors(); }
// EXACT LAB 3 :
//   if (posX <= -1.0f || posX >= 1.0f || posY <= -1.0f || posY >= 1.0f) { ... }
// OUTSIDE LAB : #2 keep the eyes at EYE_HEIGHT (walking, not flying)
// =====================================================================================================
void processInput(GLFWwindow* window, float deltaTime)
{
    if (g_activeObject >= 0) { g_playerMoving = false; return; }   // the camera is busy with an interaction

    float speed = MOVE_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        speed *= SPRINT_MULTIPLIER;

    bool moving = false;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { g_cameraPos += g_cameraFront * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { g_cameraPos -= g_cameraFront * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { g_cameraPos += g_cameraRight * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { g_cameraPos -= g_cameraRight * speed; moving = true; }
    g_cameraPos.y = EYE_HEIGHT;              // [OUTSIDE LAB #2] walk on the floor
    g_playerMoving = moving;                 // the player model swings its arms/legs while walking

    float turn = ARROW_TURN_SPEED * deltaTime;
    bool turned = false;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) { g_yaw -= turn; turned = true; }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) { g_yaw += turn; turned = true; }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) { g_pitch += turn; turned = true; }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) { g_pitch -= turn; turned = true; }
    if (turned) {
        clampPitch();
        updateCameraVectors();
    }

    // boundaries (Lab 3 extra notes style): left, right, forward, backward walls of the room
    const Scene& s = g_scenes[g_currentScene];
    float limitX = s.halfX - 0.35f, limitZ = s.halfZ - 0.35f;
    bool hit = false;
    if (g_cameraPos.x <= -limitX) { g_cameraPos.x = -limitX; hit = true; }
    if (g_cameraPos.x >= limitX)  { g_cameraPos.x = limitX;  hit = true; }
    if (g_cameraPos.z <= -limitZ) { g_cameraPos.z = -limitZ; hit = true; }
    if (g_cameraPos.z >= limitZ)  { g_cameraPos.z = limitZ;  hit = true; }

    // >>> OUTSIDE LAB #11 : BONUS sounds - player movement (footsteps) and hitting boundaries (bump)
    if (moving && !g_footstepsPlaying) { soundPlay("steps", true); g_footstepsPlaying = true; }
    if (!moving && g_footstepsPlaying) { soundStop("steps"); g_footstepsPlaying = false; }
    if (hit && !g_wasHittingWall) soundPlay("bump");
    g_wasHittingWall = hit;
    // <<< OUTSIDE LAB #11
}

// =====================================================================================================
// PART I - LIGHTS (set every frame)
// REQUIREMENT : "at least 3 light sources, each of a different type ... Light sources change their
//               color intensities using keyboard keys, or automatically without pressing any keys"
//   -> AUTOMATIC: candles flicker, ghost orbs float around (and change brightness)
//   -> KEYS     : F = flashlight on/off, L = lamp colour warm / green / blue / off
// REQUIREMENT (Horror Effect): "Light effects & animations (for example: the light dims and moves
//               creepily)" -> moonlight dims, lamps turn blood red and stutter, orbs fly faster and
//               wider, the flashlight flickers.
// LAB CODE    : Lab 5 - 6_multiple_lights.cpp (all the uniform names and values pattern)
// EXACT LAB 5 :
//   lightingShader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
//   lightingShader.setVec3("dirLight.ambient", 0.05f, 0.05f, 0.05f); ... diffuse 0.4 ... specular 0.5
//   lightingShader.setVec3("pointLights[0].position", pointLightPositions[0]);
//   lightingShader.setVec3("pointLights[0].ambient", 0.05f, 0.05f, 0.05f);
//   lightingShader.setVec3("pointLights[0].diffuse", 0.8f, 0.8f, 0.8f);
//   lightingShader.setFloat("pointLights[0].constant", 1.0f);
//   lightingShader.setFloat("pointLights[0].linear", 0.09f);
//   lightingShader.setFloat("pointLights[0].quadratic", 0.032f);     ( ...x4 lights )
//   lightingShader.setVec3("spotLight.position", camera.Position);
//   lightingShader.setVec3("spotLight.direction", camera.Front);
//   lightingShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
//   lightingShader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(15.0f)));
// Lab 5 manual (chapter 3, materials): the light colour is animated with sin(glfwGetTime()) at a
//   different speed per channel  -> same idea for the candle flicker below.
// Lab 4 : orbiting cube  model = glm::rotate(model, t * glm::radians(90.0f), WORLD_UP); translate(...)
//   -> ghost orbs circle around their start point with sin/cos of t.
// Lab 4 mesh.h builds uniform names with strings: shader.setInt(("material." + name + number), i);
//   -> "pointLights[" + std::to_string(i) + "]." so the 4 lights are set in a loop.
// OUTSIDE LAB : #7 the horror numbers (how much the lights dim / redden / flicker).
// =====================================================================================================
// the window's "into the room" direction: the window faces local +Z, turned by windowRotY (Lab 4 rotate)
glm::vec3 windowInward(const Scene& s)
{
    return glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(s.windowRotY), WORLD_UP) * glm::vec4(0.0f, 0.0f, 1.0f, 0.0f));
}

void setLights(Shader& shader, float t, glm::vec3 spotPos, glm::vec3 spotDir)
{
    const Scene& s = g_scenes[g_currentScene];
    float h = g_horrorAmount;                // 0 = normal, 1 = full horror

    // directional light = MOONLIGHT, the main light: it comes in through the window (into the room
    // and downwards) and is the strongest light in the room. It dims during horror.
    float moon = 1.0f - 0.6f * h;            // [OUTSIDE LAB #7]
    shader.setVec3("dirLight.direction", windowInward(s) + glm::vec3(0.0f, -0.75f, 0.15f));
    shader.setVec3("dirLight.ambient", glm::vec3(0.06f, 0.065f, 0.09f) * moon);
    shader.setVec3("dirLight.diffuse", glm::vec3(0.50f, 0.56f, 0.80f) * moon);
    shader.setVec3("dirLight.specular", glm::vec3(0.30f, 0.32f, 0.40f) * moon);

    // 4 point lights: 0,1 = lamps (colour chosen with L), 2,3 = ghost orbs
    for (int i = 0; i < 4; i++)
    {
        glm::vec3 pos = s.lightPos[i];
        glm::vec3 color = (i < 2) ? LAMP_COLORS[g_lampMode] : s.lightColor[i];
        float flicker = 0.85f + 0.15f * std::sin(t * 9.0f + i) * std::sin(t * 23.0f + 2.0f * i);   // automatic
        if (i >= 2)   // ghost orbs float in a circle (Lab 4 orbiting cube idea)
        {
            float orbit = 0.8f + 0.8f * h;                       // wider during horror
            float spin = 0.6f + 1.4f * h;                        // faster during horror
            pos += glm::vec3(std::sin(t * spin + i) * orbit, std::sin(t * 1.1f + i) * 0.25f, std::cos(t * spin + i) * orbit);
        }
        // >>> OUTSIDE LAB #7 : horror -> lights turn blood red and stutter on/off
        color = glm::mix(color, glm::vec3(1.0f, 0.05f, 0.02f), 0.75f * h);
        float stutter = glm::max(0.0f, std::sin(t * 17.0f + i) * std::sin(t * 5.3f)) * 1.6f + 0.05f;
        flicker = glm::mix(flicker, stutter, h);
        // <<< OUTSIDE LAB #7
        std::string n = "pointLights[" + std::to_string(i) + "].";
        shader.setVec3(n + "position", pos);
        shader.setVec3(n + "ambient", color * 0.05f);
        shader.setVec3(n + "diffuse", color * flicker * 1.3f);
        shader.setVec3(n + "specular", color * flicker * 0.5f);
        shader.setFloat(n + "constant", 1.0f);     // Lab 5 manual attenuation table, "range 13" row:
        shader.setFloat(n + "linear", 0.35f);      //   Kc 1.0, Kl 0.35, Kq 0.44  -> small pools of light
        shader.setFloat(n + "quadratic", 0.44f);   //   (the lab's "range 50" row lit the whole room)
    }

    // spot light = the player's flashlight (from the eyes, where the player looks)
    bool on = g_flashlightOn;
    if (h > 0.5f && std::sin(t * 31.0f) * std::sin(t * 7.0f) > 0.45f) on = false;   // [OUTSIDE LAB #7] flickers
    shader.setVec3("spotLight.position", spotPos);     // Lab 5: camera.Position
    shader.setVec3("spotLight.direction", spotDir);    // Lab 5: camera.Front
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", on ? glm::vec3(1.0f, 0.95f, 0.85f) : glm::vec3(0.0f));
    shader.setVec3("spotLight.specular", on ? glm::vec3(0.8f) : glm::vec3(0.0f));
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(15.0f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(22.0f)));
}

// =====================================================================================================
// PART J - ROOM: textured floor (ground surface), 4 walls, ceiling and the moonlit window
// REQUIREMENT : "Include a ground surface so the player has something to move across." / "Apply
//               textures to every model." / Lighting: "Directional - Sunlight or moonlight across the
//               whole scene" -> the moon is seen through a window and its light comes from that side.
// LAB CODE    : Lab 5 - 6_multiple_lights.cpp -> the 36-vertex cube (positions, normals, texture
//               coords), "glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, diffuseMap);",
//               "glBindVertexArray(cubeVAO); ... lightingShader.setMat4("model", model);
//                glDrawArrays(GL_TRIANGLES, 0, 36);"
//               Lab 4 - Lab4Camera.cpp pillars: model = translate(...); model = scale(model, vec3(1,3,1));
//               -> a cube scaled flat = floor / wall slab.
// OUTSIDE LAB : #8 uvScale (texture repeats instead of one stretched image).
// =====================================================================================================
unsigned int cubeVAO = 0;

void drawSlab(Shader& shader, unsigned int texture, glm::vec3 pos, glm::vec3 size, float rotY, glm::vec2 uvRepeat)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, pos);
    model = glm::rotate(model, glm::radians(rotY), WORLD_UP);
    model = glm::scale(model, size);
    shader.setMat4("model", model);
    shader.setVec2("uvScale", uvRepeat);     // [OUTSIDE LAB #8]

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    shader.setInt("material.texture_diffuse1", 0);
    shader.setInt("material.texture_specular1", 0);
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void drawRoom(Shader& shader)
{
    const Scene& s = g_scenes[g_currentScene];
    float w = s.halfX * 2.0f, d = s.halfZ * 2.0f, h = s.height;
    shader.setFloat("material.shininess", 16.0f);
    shader.setVec3("tint", glm::vec3(1.0f));
    // floor + ceiling (1 texture tile = 1.5 m)
    drawSlab(shader, s.floorTex,   glm::vec3(0.0f, -0.05f, 0.0f),    glm::vec3(w, 0.1f, d), 0.0f, glm::vec2(w / 1.5f, d / 1.5f));
    drawSlab(shader, s.ceilingTex, glm::vec3(0.0f, h + 0.05f, 0.0f), glm::vec3(w, 0.1f, d), 0.0f, glm::vec2(w / 2.0f, d / 2.0f));
    // back / front walls, then left / right walls (rotated 90 degrees so the wallpaper stays upright)
    drawSlab(shader, s.wallTex, glm::vec3(0.0f, h / 2.0f, -s.halfZ - 0.05f), glm::vec3(w + 0.2f, h, 0.1f), 0.0f,  glm::vec2(w / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3(0.0f, h / 2.0f,  s.halfZ + 0.05f), glm::vec3(w + 0.2f, h, 0.1f), 0.0f,  glm::vec2(w / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3(-s.halfX - 0.05f, h / 2.0f, 0.0f), glm::vec3(d + 0.2f, h, 0.1f), 90.0f, glm::vec2(d / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3( s.halfX + 0.05f, h / 2.0f, 0.0f), glm::vec3(d + 0.2f, h, 0.1f), 90.0f, glm::vec2(d / 2.0f, h / 2.0f));

    // moonlit window: wooden frame, cross bars and sill = thin cubes (Lab 4 pillars: scaled cubes).
    // The glass (night sky with the moon) is drawn in main() with the Lab 3 shader, unlit.
    glm::vec3 c = s.windowPos, up = WORLD_UP, in = windowInward(s);
    glm::vec3 along = glm::cross(up, in);                           // direction along the wall
    float fw = WINDOW_W, fh = WINDOW_H;
    drawSlab(shader, g_windowFrameTex, c + up * (fh / 2 + 0.05f), glm::vec3(fw + 0.2f, 0.1f, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c - up * (fh / 2 + 0.05f), glm::vec3(fw + 0.2f, 0.1f, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c + along * (fw / 2 + 0.05f), glm::vec3(0.1f, fh, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c - along * (fw / 2 + 0.05f), glm::vec3(0.1f, fh, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c, glm::vec3(0.05f, fh, 0.06f), s.windowRotY, glm::vec2(1.0f));            // vertical bar
    drawSlab(shader, g_windowFrameTex, c + up * 0.25f, glm::vec3(fw, 0.05f, 0.06f), s.windowRotY, glm::vec2(1.0f)); // cross bar
    drawSlab(shader, g_windowFrameTex, c - up * (fh / 2 + 0.12f) + in * 0.08f, glm::vec3(fw + 0.35f, 0.05f, 0.22f), s.windowRotY, glm::vec2(1.0f)); // sill
}

// =====================================================================================================
// MAIN
// =====================================================================================================
int main()
{
    // ---- window + OpenGL context : Lab 4 Lab4Camera.cpp main() (exact) ----
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(g_screenWidth, g_screenHeight, "The Abandoned Haunted House", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);   // v-sync

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        return -1;
    }

    glfwGetFramebufferSize(window, &g_screenWidth, &g_screenHeight);   // Lab 4 Template main.cpp
    glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);

    // ---- shaders : Lab 4 Template -> Shader ourShader("model.vert", "model.frag"); ----
    Shader modelShader("model.vert", "model.frag");   // Lab 5 lighting shader
    Shader uiShader("ui.vert", "ui.frag");            // Lab 3 2D shader (buttons + the window glass)

    // ---- cube (floor / walls / window frame) : Lab 5 6_multiple_lights.cpp (exact vertices) ----
    float vertices[] = {
        // positions          // normals           // texture coords
         -0.5f,  -0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   0.0f,   0.0f,
          0.5f,  -0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   1.0f,   0.0f,
          0.5f,   0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   1.0f,   1.0f,
          0.5f,   0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   1.0f,   1.0f,
         -0.5f,   0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   0.0f,   1.0f,
         -0.5f,  -0.5f,  -0.5f,   0.0f,   0.0f,  -1.0f,   0.0f,   0.0f,

         -0.5f,  -0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   0.0f,   0.0f,
          0.5f,  -0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   1.0f,   0.0f,
          0.5f,   0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   1.0f,   1.0f,
          0.5f,   0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   1.0f,   1.0f,
         -0.5f,   0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   0.0f,   1.0f,
         -0.5f,  -0.5f,   0.5f,   0.0f,   0.0f,   1.0f,   0.0f,   0.0f,

         -0.5f,   0.5f,   0.5f,  -1.0f,   0.0f,   0.0f,   1.0f,   0.0f,
         -0.5f,   0.5f,  -0.5f,  -1.0f,   0.0f,   0.0f,   1.0f,   1.0f,
         -0.5f,  -0.5f,  -0.5f,  -1.0f,   0.0f,   0.0f,   0.0f,   1.0f,
         -0.5f,  -0.5f,  -0.5f,  -1.0f,   0.0f,   0.0f,   0.0f,   1.0f,
         -0.5f,  -0.5f,   0.5f,  -1.0f,   0.0f,   0.0f,   0.0f,   0.0f,
         -0.5f,   0.5f,   0.5f,  -1.0f,   0.0f,   0.0f,   1.0f,   0.0f,

          0.5f,   0.5f,   0.5f,   1.0f,   0.0f,   0.0f,   1.0f,   0.0f,
          0.5f,   0.5f,  -0.5f,   1.0f,   0.0f,   0.0f,   1.0f,   1.0f,
          0.5f,  -0.5f,  -0.5f,   1.0f,   0.0f,   0.0f,   0.0f,   1.0f,
          0.5f,  -0.5f,  -0.5f,   1.0f,   0.0f,   0.0f,   0.0f,   1.0f,
          0.5f,  -0.5f,   0.5f,   1.0f,   0.0f,   0.0f,   0.0f,   0.0f,
          0.5f,   0.5f,   0.5f,   1.0f,   0.0f,   0.0f,   1.0f,   0.0f,

         -0.5f,  -0.5f,  -0.5f,   0.0f,  -1.0f,   0.0f,   0.0f,   1.0f,
          0.5f,  -0.5f,  -0.5f,   0.0f,  -1.0f,   0.0f,   1.0f,   1.0f,
          0.5f,  -0.5f,   0.5f,   0.0f,  -1.0f,   0.0f,   1.0f,   0.0f,
          0.5f,  -0.5f,   0.5f,   0.0f,  -1.0f,   0.0f,   1.0f,   0.0f,
         -0.5f,  -0.5f,   0.5f,   0.0f,  -1.0f,   0.0f,   0.0f,   0.0f,
         -0.5f,  -0.5f,  -0.5f,   0.0f,  -1.0f,   0.0f,   0.0f,   1.0f,

         -0.5f,   0.5f,  -0.5f,   0.0f,   1.0f,   0.0f,   0.0f,   1.0f,
          0.5f,   0.5f,  -0.5f,   0.0f,   1.0f,   0.0f,   1.0f,   1.0f,
          0.5f,   0.5f,   0.5f,   0.0f,   1.0f,   0.0f,   1.0f,   0.0f,
          0.5f,   0.5f,   0.5f,   0.0f,   1.0f,   0.0f,   1.0f,   0.0f,
         -0.5f,   0.5f,   0.5f,   0.0f,   1.0f,   0.0f,   0.0f,   0.0f,
         -0.5f,   0.5f,  -0.5f,   0.0f,   1.0f,   0.0f,   0.0f,   1.0f,
    };
    unsigned int VBO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindVertexArray(cubeVAO);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texture coords attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // ---- 2D button quad : Lab 3 main.cpp (VAO + VBO + EBO, indices) ----
    // Lab 3 vertex = position + colour; here position + texture coordinate (Lab 5 textures recap)
    float quadVertices[] = {
        // positions            // texture coords (image top row = v 0)
        -0.5f, -0.5f, 0.0f,     0.0f, 1.0f,   // 0 bottom left
         0.5f, -0.5f, 0.0f,     1.0f, 1.0f,   // 1 bottom right
         0.5f,  0.5f, 0.0f,     1.0f, 0.0f,   // 2 top right
        -0.5f,  0.5f, 0.0f,     0.0f, 0.0f    // 3 top left
    };
    GLuint quadIndices[] = {
        0, 1, 2,
        2, 3, 0
    };
    GLuint quadVAO, quadVBO, quadEBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glGenBuffers(1, &quadEBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // button label images (Lab 4 model.h TextureFromFile = stbi_load + glTexImage2D + mipmaps)
    unsigned int buttonTex[4] = {
        TextureFromFile("btn_top.png", "ui"),
        TextureFromFile("btn_front.png", "ui"),
        TextureFromFile("btn_side.png", "ui"),
        TextureFromFile("btn_persp.png", "ui")
    };
    unsigned int soundTex = TextureFromFile("btn_sound.png", "ui");    // 5th button: sound on
    unsigned int mutedTex = TextureFromFile("btn_muted.png", "ui");    //             muted
    unsigned int hintTex = TextureFromFile("hint_interact.png", "ui");
    unsigned int moonTex = TextureFromFile("moon_window.png", "textures");          // night sky + moon
    g_windowFrameTex = TextureFromFile("dark_paneled_wood.jpg", "textures");

    // ---- imported models : Lab 4 Template -> Model ourModel("models/backpack/backpack.obj"); ----
    std::cout << "Loading the haunted house (23 models + player)...\n";
    buildScenes();
    // REQUIREMENT: "a model for the player is required" -> a simple textured human in 3 parts
    // (body + arm + leg; the arm and leg are drawn twice, left and right, so they can swing)
    Model humanBody("models/simple_human/human_body.obj");
    Model humanArm("models/simple_human/human_arm.obj");
    Model humanLeg("models/simple_human/human_leg.obj");
    resetCamera();

    // >>> OUTSIDE LAB #11 : BONUS - load the 7 sound effects, start the background music
    soundLoad("sounds/ambience.wav", "music");
    soundLoad("sounds/footsteps.wav", "steps");
    soundLoad("sounds/bump.wav", "bump");
    soundLoad("sounds/creak.wav", "creak");
    soundLoad("sounds/whoosh.wav", "whoosh");
    soundLoad("sounds/horror.wav", "horror");
    soundLoad("sounds/door.wav", "door");
    soundPlay("music", true);
    // <<< OUTSIDE LAB #11

    // Lab 4: print the controls once
    std::cout <<
        "Controls:\n"
        "  W/S forward/back   A/D left/right   Arrow keys turn   Left Shift = run\n"
        "  Hold RIGHT mouse button + move mouse to look around   Scroll = zoom\n"
        "  E interact   H horror effect   F flashlight   L lamp colour   M mute\n"
        "  1 Top  2 Front  3 Side  4 Perspective (again = 1st/3rd person)   or click the buttons\n"
        "  F1 Haunted Parlor   F2 Master Bedroom   R reset   Esc quit\n\n";

    float lastFrame = static_cast<float>(glfwGetTime());
    float lastTitleUpdate = 0.0f;

    // =================================== RENDER LOOP ===================================
    while (!glfwWindowShouldClose(window))
    {
        // Lab 4: per-frame time (time-based movement)
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        float t = currentFrame;

        processInput(window, deltaTime);
        Scene& scene = g_scenes[g_currentScene];

        // >>> OUTSIDE LAB #5 / #7 : advance the interaction timer and the horror fade (0..1)
        g_hoverObject = (g_activeObject < 0) ? findInteractable() : -1;
        if (g_activeObject >= 0)
        {
            g_interactTime += deltaTime;
            if (g_interactTime >= 2.0f * FLY_TIME + ANIM_TIME) {
                g_activeObject = -1;               // done -> object is back in its initial state
                g_viewMode = VIEW_PERSPECTIVE;     // -> camera back to normal navigation
            }
        }
        g_horrorAmount = glm::clamp(g_horrorAmount + (g_horror ? deltaTime : -deltaTime) * 0.7f, 0.0f, 1.0f);
        // <<< OUTSIDE LAB #5 / #7

        // ---------------- camera: view + projection (Part F) ----------------
        float aspect = (g_screenHeight > 0)
            ? static_cast<float>(g_screenWidth) / static_cast<float>(g_screenHeight)
            : 1.0f;
        glm::vec3 eye, target, up = WORLD_UP;
        getPlayerCamera(eye, target);
        glm::mat4 projection = glm::perspective(glm::radians(g_fov), aspect, NEAR_PLANE, FAR_PLANE);

        if (g_activeObject >= 0)
        {
            // >>> OUTSIDE LAB #5 : fly to the object's camera, stay, fly back (glm::mix = lerp)
            const SceneObject& o = scene.objects[g_activeObject];
            float k = 1.0f;
            if (g_interactTime < FLY_TIME) k = g_interactTime / FLY_TIME;
            else if (g_interactTime > FLY_TIME + ANIM_TIME) k = 1.0f - (g_interactTime - FLY_TIME - ANIM_TIME) / FLY_TIME;
            k = glm::clamp(k, 0.0f, 1.0f);
            eye = glm::mix(eye, o.camPos, k);
            target = glm::mix(target, o.camTarget, k);
            // <<< OUTSIDE LAB #5
        }
        else if (g_viewMode != VIEW_PERSPECTIVE)
        {
            // >>> OUTSIDE LAB #4 : orthographic Top / Front / Side cameras that frame the whole room
            float halfH;
            if (g_viewMode == VIEW_TOP) {
                eye = glm::vec3(0.0f, scene.height - 0.06f, 0.0f);
                target = eye + glm::vec3(0.0f, -1.0f, 0.0f);
                up = glm::vec3(0.0f, 0.0f, -1.0f);
                halfH = glm::max(scene.halfZ, scene.halfX / aspect) + 0.3f;
            }
            else if (g_viewMode == VIEW_FRONT) {
                eye = glm::vec3(0.0f, scene.height / 2.0f, scene.halfZ - 0.06f);
                target = eye + glm::vec3(0.0f, 0.0f, -1.0f);
                halfH = glm::max(scene.height / 2.0f, scene.halfX / aspect) + 0.2f;
            }
            else {
                eye = glm::vec3(scene.halfX - 0.06f, scene.height / 2.0f, 0.0f);
                target = eye + glm::vec3(-1.0f, 0.0f, 0.0f);
                halfH = glm::max(scene.height / 2.0f, scene.halfZ / aspect) + 0.2f;
            }
            // <<< OUTSIDE LAB #4
            float orthoHalfH = halfH;                              // Lab 4 (exact)
            float orthoHalfW = halfH * aspect;
            projection = glm::ortho(-orthoHalfW, orthoHalfW, -orthoHalfH, orthoHalfH, NEAR_PLANE, FAR_PLANE);
        }

        // >>> OUTSIDE LAB #7 : HORROR camera movement = the camera shakes (Lab 2 style sin offsets)
        glm::vec3 shake(std::sin(t * 37.0f) * 0.05f, std::sin(t * 51.0f) * 0.04f, std::cos(t * 43.0f) * 0.05f);
        shake *= g_horrorAmount * (0.6f + 0.4f * std::sin(t * 2.7f));
        eye += shake;
        bool orthoView = (g_viewMode != VIEW_PERSPECTIVE && g_activeObject < 0);
        target += shake * (orthoView ? 1.0f : 0.3f);   // ortho: no tilt, or the ceiling/wall behind it shows
        // <<< OUTSIDE LAB #7

        glm::mat4 view = glm::lookAt(eye, target, up);              // Lab 4

        // ---------------- clear (Lab 4), darker red sky during horror ----------------
        glm::vec3 clear = glm::mix(glm::vec3(0.02f, 0.02f, 0.03f), glm::vec3(0.08f, 0.0f, 0.0f), g_horrorAmount);
        glClearColor(clear.r, clear.g, clear.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // ---------------- lit objects (Lab 5 lighting shader) ----------------
        modelShader.use();
        modelShader.setVec3("viewPos", eye);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        // [OUTSIDE LAB #5] during an interaction the flashlight follows the focus camera so the object is lit
        bool flying = (g_activeObject >= 0);
        setLights(modelShader, t, flying ? eye : g_cameraPos,
                  flying ? glm::normalize(target - eye) : g_cameraFront);

        drawRoom(modelShader);

        // ---------------------------------------------------------------------------------------------
        // PART K - DRAW EVERY IMPORTED MODEL WITH ITS OWN MODEL MATRIX
        // REQUIREMENT : "Place each model using its own model matrix (translation, rotation, and scale)."
        //               Horror: "Object animations (for example: objects animate slowly on their own
        //               without interaction)"  -> o.horror (chandeliers swing, chairs rock/slide, the
        //               bed levitates, the wardrobe trembles, the spinning wheel turns)
        // LAB CODE    : Lab 4 Template main.cpp (exact):
        //                 glm::mat4 model = glm::mat4(1.0f);
        //                 model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        //                 model = glm::scale(model, glm::vec3(1.0f));
        //                 ourShader.setMat4("model", model);
        //                 ourModel.Draw(ourShader);
        //               Lab 5: model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
        // ---------------------------------------------------------------------------------------------
        modelShader.setFloat("material.shininess", 32.0f);
        modelShader.setVec2("uvScale", glm::vec2(1.0f));             // [OUTSIDE LAB #8] no tiling
        float env = interactionEnvelope();
        for (int i = 0; i < (int)scene.objects.size(); i++)
        {
            SceneObject& o = scene.objects[i];
            glm::vec3 tint(1.0f);
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, o.pos);
            model = glm::rotate(model, glm::radians(o.rotY), WORLD_UP);
            model = applyAnim(model, o.horror, t, g_horrorAmount, tint);                     // [OUTSIDE LAB #6]
            if (i == g_activeObject) model = applyAnim(model, o.interact, t, env, tint);     // [OUTSIDE LAB #6]
            model = glm::scale(model, glm::vec3(o.scale));
            modelShader.setMat4("model", model);
            modelShader.setVec3("tint", tint);
            o.model->Draw(modelShader);
        }

        // ---- the player model (hidden in first person: the camera IS the player's eyes) ----
        bool firstPersonView = (g_viewMode == VIEW_PERSPECTIVE || g_activeObject >= 0) && !g_thirdPerson;
        // Simple human = body + 2 arms + 2 legs. Each limb hangs from its joint: the joint matrix is the
        // body matrix * translate(joint) * rotate(swing)  (Lab 4 orbiting cube: a matrix built on top of
        // another one). Swing = Lab 2 wave  sin(t * speed) * amount, only while walking.
        if (!firstPersonView)
        {
            glm::mat4 body = glm::mat4(1.0f);
            body = glm::translate(body, glm::vec3(g_cameraPos.x, 0.0f, g_cameraPos.z));
            body = glm::rotate(body, glm::radians(90.0f - g_yaw), WORLD_UP);    // face where we look
            modelShader.setMat4("model", body);
            modelShader.setVec3("tint", glm::vec3(1.0f));
            humanBody.Draw(modelShader);

            float swing = g_playerMoving ? std::sin(t * 9.0f) * 30.0f : 0.0f;  // degrees
            for (int side = -1; side <= 1; side += 2)                           // left (-1) and right (+1)
            {
                glm::mat4 arm = glm::translate(body, glm::vec3(side * 0.255f, 1.42f, 0.0f));   // shoulder
                arm = glm::rotate(arm, glm::radians(side * swing), glm::vec3(1.0f, 0.0f, 0.0f));
                modelShader.setMat4("model", arm);
                humanArm.Draw(modelShader);

                glm::mat4 leg = glm::translate(body, glm::vec3(side * 0.095f, 0.92f, 0.0f));   // hip
                leg = glm::rotate(leg, glm::radians(-side * swing), glm::vec3(1.0f, 0.0f, 0.0f));
                modelShader.setMat4("model", leg);
                humanLeg.Draw(modelShader);
            }
        }

        // ---------------- moonlit window glass ----------------
        // The window is the moon light's source, so like Lab 5's lamp cube it is drawn WITHOUT lighting:
        // the Lab 3 textured-quad shader with u_Transform = projection * view * model (Lab 4 MVP).
        uiShader.use();
        uiShader.setInt("u_Texture", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindVertexArray(quadVAO);
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, scene.windowPos);
            model = glm::rotate(model, glm::radians(scene.windowRotY), WORLD_UP);  // quad faces into the room
            model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.005f));          // just in front of the wall
            model = glm::scale(model, glm::vec3(WINDOW_W, WINDOW_H, 1.0f));
            uiShader.setMat4("u_Transform", projection * view * model);
            uiShader.setFloat("u_Highlight", 0.0f);
            glBindTexture(GL_TEXTURE_2D, moonTex);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }

        // ---------------- 2D buttons + interaction hint : Lab 3 ----------------
        glClear(GL_DEPTH_BUFFER_BIT);               // draw the 2D buttons on top of the 3D scene
        for (int i = 0; i < 5; i++)                 // 4 view buttons + MUTE
        {
            uiShader.setMat4("u_Transform", buttonTransform(i));
            uiShader.setFloat("u_Highlight", (i == g_viewMode) ? 0.35f : 0.0f);   // active button = yellow
            if (i < 4) glBindTexture(GL_TEXTURE_2D, buttonTex[i]);
            else glBindTexture(GL_TEXTURE_2D, g_soundMuted ? mutedTex : soundTex);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (g_hoverObject >= 0)                     // "Press E" only when in range AND looking at it
        {
            glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.85f, 0.0f));
            transform = glm::scale(transform, glm::vec3(0.62f, 0.09f, 1.0f));
            uiShader.setMat4("u_Transform", transform);
            uiShader.setFloat("u_Highlight", 0.15f + 0.15f * std::sin(t * 4.0f));   // Lab 2 pulse
            glBindTexture(GL_TEXTURE_2D, hintTex);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }

        // ---------------- window title = status bar : Lab 4 (exact pattern) ----------------
        if (currentFrame - lastTitleUpdate > 0.25f) {
            const char* viewNames[4] = { "TOP", "FRONT", "SIDE", "" };
            std::string viewName = (g_viewMode == VIEW_PERSPECTIVE) ? (g_thirdPerson ? "THIRD PERSON" : "FIRST PERSON") : viewNames[g_viewMode];
            std::string status = "";
            if (g_activeObject >= 0) status = " | Interacting: " + scene.objects[g_activeObject].label;
            else if (g_hoverObject >= 0) status = " | Press E: " + scene.objects[g_hoverObject].label;
            char title[512];
            std::snprintf(title, sizeof(title),
                "Haunted House | %s (F1/F2) | View: %s | Horror(H): %s | Flashlight(F): %s | Lamps(L): %s | Sound(M): %s%s",
                scene.name.c_str(), viewName.c_str(), g_horror ? "ON" : "OFF",
                g_flashlightOn ? "ON" : "OFF", LAMP_NAMES[g_lampMode], g_soundMuted ? "MUTED" : "ON", status.c_str());
            glfwSetWindowTitle(window, title);
            lastTitleUpdate = currentFrame;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // de-allocate all resources once they've outlived their purpose (Lab 5)
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteBuffers(1, &quadEBO);

    glfwTerminate();
    return 0;
}
