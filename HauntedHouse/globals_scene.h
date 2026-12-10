#pragma once
// globals_scene.h - PART A (camera / player globals) and PART B (scene data, buildScenes).
// Lab 4 (Lab4Camera.cpp globals, Template Model loading); the outside-lab scene structs (item 1).
// Moved verbatim out of main.cpp - only valid when included from main.cpp.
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
int   g_lampMode = 0;                        // L key = lamp brightness
const float LAMP_LEVELS[4] = { 1.0f, 0.5f, 0.2f, 0.0f };
const char* LAMP_NAMES[4] = { "Bright", "Dim", "Very dim", "Off" };
const glm::vec3 LAMP_COLOR = glm::vec3(1.0f, 0.62f, 0.28f);   // warm flame colour

const float WINDOW_W = 1.4f, WINDOW_H = 1.7f; // moonlit window size (m)
unsigned int g_windowFrameTex = 0;           // wood texture of the window frame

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
//               written as short tables (Scene 1 = 12 models, Scene 2 = 12 models, all different).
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
    glm::vec3 lampPos;                       // the point light = the flame of the room's lamp
    int lampObject;                          // which imported model is that lamp (it glows with L)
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
    // 12 imported models. Interactive (4): rocking chair = ROTATE, grandfather clock = SCALE,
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
    // the point light = an imported brass lantern standing on the console table (L = brightness)
    addObject(parlor, "Lantern_01",          glm::vec3(-0.45f, 0.95f, -4.60f),  20.0f, 1.60f);
    parlor.lampObject = (int)parlor.objects.size() - 1;
    parlor.lampPos = glm::vec3(-0.45f, 1.20f, -4.40f);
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
    // the point light = the imported oil lamp on the nightstand (object 2, L = brightness)
    bedroom.lampObject = 2;
    bedroom.lampPos = glm::vec3(-1.3f, 1.20f, -4.50f);
    // the moon shines in through a window in the left wall, between the commode and the spinning wheel
    bedroom.windowPos = glm::vec3(-4.99f, 1.70f, 1.30f);  bedroom.windowRotY = 90.0f;
    g_scenes.push_back(bedroom);
}

