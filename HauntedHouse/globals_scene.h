#pragma once
// globals_scene.h - PART A (camera / player globals) and PART B (scene data, buildScenes).
// Lab 4 (Lab4Camera.cpp globals, Template Model loading); the outside-lab scene structs (item 1).
// Moved out of main.cpp (commit ec84ced); Part B was later rewritten for the imported models.
// Only valid when included from main.cpp.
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
const glm::vec3 LAMP_COLOR = glm::vec3(1.0f, 0.62f, 0.28f);   // warm flame colour

const float MOON_ASPECT = 680.0f / 560.0f;   // height / width of textures/moon_window.png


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
//               written as short tables (8 furniture models per scene, all different, plus an imported
//               floor tile, wall segment and window frame per scene).
// All models come from models/<name>/<name>.gltf, already in metres, Y up, origin at the bottom centre,
// so every scale is 1. "rotY" turns each model so its front faces the way it should in the room.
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
    Model* model = nullptr;
    glm::vec3 pos = glm::vec3(0.0f);
    float rotY = 0.0f;
    Anim horror;                             // moves by itself while the horror effect is on
    Anim interact;                           // ANIM_NONE = not interactive
    float range = 0.0f;                      // interaction distance (m)
    float maxAngle = 0.0f;                   // interaction viewing angle (degrees)
    glm::vec3 camPos = glm::vec3(0.0f);      // predefined camera position for the interaction
    glm::vec3 camTarget = glm::vec3(0.0f);   // the point the camera looks at (object centre)
};

struct Scene {
    float halfX, halfZ, height;              // room size -> boundaries
    unsigned int ceilingTex;                 // the ceiling stays a textured cube (Lab 5)
    Model* floorModel;  glm::vec3 floorSize; // imported floor tile (size in m), repeated over the floor
    Model* wallModel;   glm::vec3 wallSize;  // imported wall segment (size in m), repeated along the walls
    int floorNX, floorNZ, wallNX, wallNZ;    // floor tiles across x / along z; wall segments on back+front / left+right
    Model* windowModel; float windowDepth;   // imported window frame and its thickness (m)
    glm::vec3 lampPos;                       // the point light = the flame of the room's light model
    int lampObject;                          // which imported model is that light (it glows with L)
    glm::vec3 windowPos;                     // bottom centre of the window, on the inside face of a wall
    float windowRotY;                        // -90 = window in the right wall, 90 = in the left wall
    glm::vec3 windowIn;                      // direction from the window into the room
    glm::vec3 orthoEye[3]; float orthoHalfH[3];   // Top / Front / Side: camera position + half-height (16:9 window)
    float moonW, moonUp;                     // width of the moon picture and its centre height in the window
    std::vector<SceneObject> objects;
};

std::vector<Scene> g_scenes;
int g_currentScene = 0;

void addObject(Scene& s, const std::string& file, glm::vec3 pos, float rotY, Anim horror = Anim())
{
    SceneObject o;
    o.model = new Model("models/" + file + "/" + file + ".gltf");   // Lab 4: Model ourModel("models/...");
    o.pos = pos;  o.rotY = rotY;  o.horror = horror;
    s.objects.push_back(o);
}

void makeInteractive(Scene& s, Anim anim, float range, float maxAngle,
                     glm::vec3 camPos, glm::vec3 camTarget)
{
    SceneObject& o = s.objects.back();
    o.interact = anim;  o.range = range;  o.maxAngle = maxAngle;
    o.camPos = camPos;  o.camTarget = camTarget;
}
// <<< OUTSIDE LAB #1

void buildScenes()
{
    // ---------------- SCENE 1 : THE HAUNTED PARLOR (12 m x 10 m, 3.5 m high) ----------------------
    // 8 imported furniture models. Interactive (4): candelabra = TRANSLATE, mirror = COLOUR,
    // grandfather clock = SCALE, rocking chair = ROTATE  -> 4 different animation types.
    // Light model: the chandelier (the point light).
    Scene parlor;
    parlor.halfX = 6.0f;  parlor.halfZ = 5.0f;  parlor.height = 3.5f;
    parlor.ceilingTex = TextureFromFile("dark_paneled_wood.jpg", "textures");          // Lab 4 model.h
    parlor.floorModel = new Model("models/parlor_floor/parlor_floor.gltf");    parlor.floorSize = glm::vec3(6.00f, 0.06f, 6.00f);
    parlor.wallModel = new Model("models/parlor_wall/parlor_wall.gltf");      parlor.wallSize = glm::vec3(1.75f, 3.50f, 0.26f);
    parlor.floorNX = 2;  parlor.floorNZ = 2;  parlor.wallNX = 7;  parlor.wallNZ = 6;   // pieces that fit the 12 m x 10 m room
    parlor.windowModel = new Model("models/parlor_window/parlor_window.gltf");  parlor.windowDepth = 0.05f;
    //                         position                         rotY   horror animation (H key)
    addObject(parlor, "parlor_console",    glm::vec3( 0.00f, 0.00f, -4.72f),    0.0f);   // back wall
    addObject(parlor, "parlor_candelabra", glm::vec3( 0.00f, 0.80f, -4.72f),    0.0f);   // on the console
    makeInteractive(parlor, Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.45f, 3.0f },   // Candelabra (levitates)
                    2.4f, 35.0f, glm::vec3(0.00f, 1.35f, -3.75f), glm::vec3(0.00f, 1.20f, -4.72f));
    addObject(parlor, "parlor_mirror",     glm::vec3(-3.00f, 0.85f, -4.94f),    0.0f);   // hangs on the back wall
    makeInteractive(parlor, Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.05f, 0.05f), 1.0f, 6.0f },   // Mirror (bleeds red)
                    2.6f, 35.0f, glm::vec3(-3.00f, 1.50f, -3.55f), glm::vec3(-3.00f, 1.50f, -4.94f));
    addObject(parlor, "parlor_clock",      glm::vec3( 4.40f, 0.00f, -4.76f),    0.0f);
    makeInteractive(parlor, Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.15f, 5.0f },   // Grandfather Clock (breathes)
                    2.8f, 35.0f, glm::vec3(4.40f, 1.20f, -2.45f), glm::vec3(4.40f, 1.10f, -4.76f));
    addObject(parlor, "parlor_rocking_chair", glm::vec3(3.90f, 0.00f, -0.60f),  0.0f,    // faces the window
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 10.0f, 2.5f });      // rocks on its own
    makeInteractive(parlor, Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 14.0f, 4.0f },   // Rocking Chair (rocks)
                    2.6f, 35.0f, glm::vec3(3.90f, 0.95f, 0.85f), glm::vec3(3.90f, 0.50f, -0.60f));
    addObject(parlor, "parlor_desk",       glm::vec3(-5.74f, 0.00f, -1.80f),   90.0f);   // left wall
    addObject(parlor, "parlor_armchair",   glm::vec3(-4.90f, 0.00f,  0.60f),  100.0f,
              Anim{ ANIM_TRANSLATE, glm::vec3(1.0f, 0.0f, 0.0f), 0.6f, 0.8f });    // slides on its own
    // the chandelier hangs from the ceiling (its top at 3.5 m)
    addObject(parlor, "parlor_chandelier", glm::vec3(-1.50f, 1.70f, -1.00f),    0.0f,
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 35.0f, 0.6f });     // turns slowly by itself
    parlor.lampObject = 7;                                                      // object 7 = the chandelier
    parlor.lampPos = glm::vec3(-1.50f, 1.85f, -1.00f);                          // at the ring of candles
    // the moon (directional light) shines in through a window in the right wall, next to the rocking chair
    parlor.windowPos = glm::vec3(6.00f, 0.60f, -1.50f);   parlor.windowRotY = -90.0f;
    parlor.windowIn = glm::vec3(-1.0f, 0.0f, 0.0f);                             // right wall -> into the room = -x
    parlor.moonW = 1.10f;  parlor.moonUp = 1.13f;
    // Top / Front / Side cameras: just under the ceiling / inside the front wall / inside the wall opposite the
    // window, sized so the whole room fits below the 4 buttons in a 16:9 window (Lab 4 glm::ortho half-height)
    parlor.orthoEye[0] = glm::vec3( 0.00f, 3.44f, -0.35f);  parlor.orthoHalfH[0] = 5.65f;   // Top
    parlor.orthoEye[1] = glm::vec3( 0.00f, 1.99f,  4.94f);  parlor.orthoHalfH[1] = 3.81f;   // Front
    parlor.orthoEye[2] = glm::vec3(-5.94f, 1.95f,  0.00f);  parlor.orthoHalfH[2] = 3.21f;   // Side
    g_scenes.push_back(parlor);

    // ---------------- SCENE 2 : THE ABANDONED MASTER BEDROOM (10.7 m x 10.7 m, 3.5 m high) ---------
    // 8 imported furniture models (none of them used in the parlor). Interactive (4): chair = ROTATE,
    // suitcase = TRANSLATE, vase = SCALE, painting = COLOUR. Light model: the oil lamp on the nightstand.
    Scene bedroom;
    bedroom.halfX = 5.35f;  bedroom.halfZ = 5.35f;  bedroom.height = 3.5f;
    bedroom.ceilingTex = TextureFromFile("worn_plaster_wall.jpg", "textures");
    bedroom.floorModel = new Model("models/bedroom_floor/bedroom_floor.gltf");    bedroom.floorSize = glm::vec3(2.00f, 0.09f, 1.42f);
    bedroom.wallModel = new Model("models/bedroom_wall/bedroom_wall.gltf");      bedroom.wallSize = glm::vec3(5.69f, 3.50f, 0.48f);
    bedroom.floorNX = 5;  bedroom.floorNZ = 8;  bedroom.wallNX = 2;  bedroom.wallNZ = 2;   // pieces that fit the 10.7 m room
    bedroom.windowModel = new Model("models/bedroom_window/bedroom_window.gltf");  bedroom.windowDepth = 0.12f;
    addObject(bedroom, "bedroom_bed",        glm::vec3( 0.00f, 0.00f, -4.32f),    0.0f,  // head on the back wall
              Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.35f, 1.0f });  // levitates slowly
    addObject(bedroom, "bedroom_nightstand", glm::vec3(-1.00f, 0.00f, -5.00f),  180.0f);
    addObject(bedroom, "bedroom_lamp",       glm::vec3(-1.00f, 0.60f, -5.08f),    0.0f);  // on the nightstand
    bedroom.lampObject = 2;                                                     // object 2 = the oil lamp
    bedroom.lampPos = glm::vec3(-1.00f, 0.72f, -5.00f);                         // at the lantern's glass
    addObject(bedroom, "bedroom_wardrobe",   glm::vec3( 4.90f, 0.00f, -2.90f),   90.0f,  // doors face the room
              Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 2.5f, 18.0f });     // trembles
    addObject(bedroom, "bedroom_vase",       glm::vec3(-4.85f, 0.00f, -4.85f),    0.0f);  // back left corner
    makeInteractive(bedroom, Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.6f, 4.0f },   // Vase (swells)
                    2.4f, 35.0f, glm::vec3(-4.05f, 0.80f, -4.05f), glm::vec3(-4.85f, 0.25f, -4.85f));
    addObject(bedroom, "bedroom_suitcase",   glm::vec3( 4.95f, 0.00f,  0.60f),  -90.0f);  // right wall
    makeInteractive(bedroom, Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.5f, 8.0f },   // Old Suitcase (jumps)
                    2.5f, 35.0f, glm::vec3(3.55f, 0.95f, 0.60f), glm::vec3(4.95f, 0.30f, 0.60f));
    addObject(bedroom, "bedroom_chair",      glm::vec3( 2.60f, 0.00f,  2.60f),   45.0f);  // faces the bed
    makeInteractive(bedroom, Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 180.0f, 3.0f },   // Wooden Chair (spins)
                    2.8f, 35.0f, glm::vec3(1.60f, 1.05f, 1.60f), glm::vec3(2.60f, 0.50f, 2.60f));
    addObject(bedroom, "bedroom_painting",   glm::vec3( 0.00f, 1.05f, -5.30f),    0.0f);  // above the bed
    makeInteractive(bedroom, Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.0f, 0.0f), 1.0f, 8.0f },   // Portrait (turns blood red)
                    3.2f, 30.0f, glm::vec3(0.00f, 1.50f, -4.10f), glm::vec3(0.00f, 1.50f, -5.30f));
    // the moon shines in through a window in the left wall
    bedroom.windowPos = glm::vec3(-5.35f, 0.70f, 1.30f);  bedroom.windowRotY = 90.0f;
    bedroom.windowIn = glm::vec3(1.0f, 0.0f, 0.0f);                             // left wall -> into the room = +x
    bedroom.moonW = 0.56f;  bedroom.moonUp = 1.08f;
    bedroom.orthoEye[0] = glm::vec3( 0.00f, 3.44f, -0.38f);  bedroom.orthoHalfH[0] = 6.03f;   // Top
    bedroom.orthoEye[1] = glm::vec3( 0.00f, 1.96f,  5.29f);  bedroom.orthoHalfH[1] = 3.42f;   // Front
    bedroom.orthoEye[2] = glm::vec3( 5.29f, 1.96f,  0.00f);  bedroom.orthoHalfH[2] = 3.42f;   // Side
    g_scenes.push_back(bedroom);
}

