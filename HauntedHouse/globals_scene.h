#pragma once

int g_screenWidth = 1280;
int g_screenHeight = 720;

const float START_FOV = 60.0f;
const float EYE_HEIGHT = 1.65f;

glm::vec3 g_cameraPos = glm::vec3(0.0f, EYE_HEIGHT, 3.8f);
glm::vec3 g_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 g_cameraRight = glm::vec3(1.0f, 0.0f, 0.0f);

const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);

float g_yaw = -90.0f;
float g_pitch = 0.0f;
float g_fov = START_FOV;

const float NEAR_PLANE = 0.1f;
const float FAR_PLANE = 100.0f;

const float MOVE_SPEED = 2.5f;
const float SPRINT_MULTIPLIER = 2.0f;
const float MOUSE_SENSITIVITY = 0.1f;
const float ARROW_TURN_SPEED = 90.0f;

bool   g_mouseLookActive = false;
bool   g_firstMouse = true;
double g_lastMouseX = 0.0;
double g_lastMouseY = 0.0;

enum ViewMode { VIEW_TOP = 0, VIEW_FRONT = 1, VIEW_SIDE = 2, VIEW_PERSPECTIVE = 3 };
int  g_viewMode = VIEW_PERSPECTIVE;
bool g_thirdPerson = false;

bool  g_horror = false;
float g_horrorAmount = 0.0f;
bool  g_flashlightOn = true;
int   g_lampMode = 0;
const float LAMP_LEVELS[4] = { 1.0f, 0.5f, 0.2f, 0.0f };
const glm::vec3 LAMP_COLOR = glm::vec3(1.0f, 0.62f, 0.28f);

const float MOON_ASPECT = 680.0f / 560.0f;

enum AnimType { ANIM_NONE, ANIM_ROTATE, ANIM_TRANSLATE, ANIM_SCALE, ANIM_COLOR };

struct Anim {
    int type = ANIM_NONE;
    glm::vec3 axis = glm::vec3(0.0f);
    float amount = 0.0f;
    float speed = 0.0f;
};

struct SceneObject {
    Model* model = nullptr;
    glm::vec3 pos = glm::vec3(0.0f);
    float rotY = 0.0f;
    Anim horror;
    Anim interact;
    float range = 0.0f;
    float maxAngle = 0.0f;
    glm::vec3 camPos = glm::vec3(0.0f);
    glm::vec3 camTarget = glm::vec3(0.0f);
};

struct Scene {
    float halfX, halfZ, height;
    unsigned int ceilingTex;
    Model* floorModel;  glm::vec3 floorSize;
    Model* wallModel;   glm::vec3 wallSize;
    int floorNX, floorNZ, wallNX, wallNZ;
    Model* windowModel; float windowDepth;
    glm::vec3 lampPos;
    int lampObject;
    glm::vec3 windowPos;
    float windowRotY;
    glm::vec3 windowIn;
    glm::vec3 orthoEye[3]; float orthoHalfH[3];
    float moonW, moonUp;
    std::vector<SceneObject> objects;
};

std::vector<Scene> g_scenes;
int g_currentScene = 0;

void addObject(Scene& s, const std::string& file, glm::vec3 pos, float rotY, Anim horror = Anim())
{
    SceneObject o;
    o.model = new Model("models/" + file + "/" + file + ".gltf");
    o.pos = pos;
    o.rotY = rotY;
    o.horror = horror;
    s.objects.push_back(o);
}

void makeInteractive(Scene& s, Anim anim, float range, float maxAngle,glm::vec3 camPos, glm::vec3 camTarget)
{
    SceneObject& o = s.objects.back();
    o.interact = anim;
    o.range = range;
    o.maxAngle = maxAngle;
    o.camPos = camPos;
    o.camTarget = camTarget;
}

void buildScenes()
{

    // Scene 1: Haunted Parlor
    Scene parlor;
    parlor.halfX = 6.0f;
    parlor.halfZ = 5.0f;
    parlor.height = 3.5f;
    parlor.ceilingTex = TextureFromFile("dark_paneled_wood.jpg", "textures");
    parlor.floorModel = new Model("models/parlor_floor/parlor_floor.gltf");
    parlor.floorSize = glm::vec3(6.00f, 0.06f, 6.00f);
    parlor.wallModel = new Model("models/parlor_wall/parlor_wall.gltf");
    parlor.wallSize = glm::vec3(1.75f, 3.50f, 0.26f);
    parlor.floorNX = 2;
    parlor.floorNZ = 2;
    parlor.wallNX = 7;
    parlor.wallNZ = 6;
    parlor.windowModel = new Model("models/parlor_window/parlor_window.gltf");
    parlor.windowDepth = 0.05f;

    addObject(parlor, "parlor_console", glm::vec3(0.00f, 0.00f, -4.72f), 0.0f);

    addObject(parlor, "parlor_candelabra", glm::vec3(0.00f, 0.80f, -4.72f), 0.0f);
    makeInteractive(parlor, Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.45f, 3.0f },
        2.4f, 35.0f, glm::vec3(0.00f, 1.35f, -3.75f), glm::vec3(0.00f, 1.20f, -4.72f));

    addObject(parlor, "parlor_mirror", glm::vec3(-3.00f, 0.85f, -4.94f), 0.0f);
    makeInteractive(parlor, Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.05f, 0.05f), 1.0f, 6.0f },
        2.6f, 35.0f, glm::vec3(-3.00f, 1.50f, -3.55f), glm::vec3(-3.00f, 1.50f, -4.94f));

    addObject(parlor, "parlor_clock", glm::vec3(4.40f, 0.00f, -4.76f), 0.0f);
    makeInteractive(parlor, Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.15f, 5.0f },
        2.8f, 35.0f, glm::vec3(4.40f, 1.20f, -2.45f), glm::vec3(4.40f, 1.10f, -4.76f));

    addObject(parlor, "parlor_rocking_chair", glm::vec3(3.90f, 0.00f, -0.60f), 0.0f,
        Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 10.0f, 2.5f });
    makeInteractive(parlor, Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 14.0f, 4.0f },
        2.6f, 35.0f, glm::vec3(3.90f, 0.95f, 0.85f), glm::vec3(3.90f, 0.50f, -0.60f));

    addObject(parlor, "parlor_desk", glm::vec3(-5.74f, 0.00f, -1.80f), 90.0f);

    addObject(parlor, "parlor_armchair", glm::vec3(-4.90f, 0.00f, 0.60f), 100.0f,
        Anim{ ANIM_TRANSLATE, glm::vec3(1.0f, 0.0f, 0.0f), 0.6f, 0.8f });

    addObject(parlor, "parlor_chandelier", glm::vec3(-1.50f, 1.70f, -1.00f), 0.0f,
        Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 35.0f, 0.6f });

    parlor.lampObject = 7;
    parlor.lampPos = glm::vec3(-1.50f, 1.85f, -1.00f);

    parlor.windowPos = glm::vec3(6.00f, 0.60f, -1.50f);
    parlor.windowRotY = -90.0f;
    parlor.windowIn = glm::vec3(-1.0f, 0.0f, 0.0f);
    parlor.moonW = 1.10f;
    parlor.moonUp = 1.13f;

    parlor.orthoEye[0] = glm::vec3(0.00f, 3.44f, -0.35f);
    parlor.orthoHalfH[0] = 5.65f;
    parlor.orthoEye[1] = glm::vec3(0.00f, 1.99f, 4.94f);
    parlor.orthoHalfH[1] = 3.81f;
    parlor.orthoEye[2] = glm::vec3(-5.94f, 1.95f, 0.00f);
    parlor.orthoHalfH[2] = 3.21f;
    g_scenes.push_back(parlor);

    // Scene 2: Master Bedroom
    Scene bedroom;
    bedroom.halfX = 5.35f;
    bedroom.halfZ = 5.35f;
    bedroom.height = 3.5f;
    bedroom.ceilingTex = TextureFromFile("worn_plaster_wall.jpg", "textures");
    bedroom.floorModel = new Model("models/bedroom_floor/bedroom_floor.gltf");
    bedroom.floorSize = glm::vec3(2.00f, 0.09f, 1.42f);
    bedroom.wallModel = new Model("models/bedroom_wall/bedroom_wall.gltf");
    bedroom.wallSize = glm::vec3(5.69f, 3.50f, 0.48f);
    bedroom.floorNX = 5;
    bedroom.floorNZ = 8;
    bedroom.wallNX = 2;
    bedroom.wallNZ = 2;
    bedroom.windowModel = new Model("models/bedroom_window/bedroom_window.gltf");
    bedroom.windowDepth = 0.12f;

    addObject(bedroom, "bedroom_bed", glm::vec3(0.00f, 0.00f, -4.32f), 0.0f,
        Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.35f, 1.0f });

    addObject(bedroom, "bedroom_nightstand", glm::vec3(-1.00f, 0.00f, -5.00f), 180.0f);

    addObject(bedroom, "bedroom_lamp", glm::vec3(-1.00f, 0.60f, -5.08f), 0.0f);

    bedroom.lampObject = 2;
    bedroom.lampPos = glm::vec3(-1.00f, 0.72f, -5.00f);

    addObject(bedroom, "bedroom_wardrobe", glm::vec3(4.90f, 0.00f, -2.90f), 90.0f,
        Anim{ ANIM_ROTATE, glm::vec3(0.0f, 0.0f, 1.0f), 2.5f, 18.0f });

    addObject(bedroom, "bedroom_vase", glm::vec3(-4.85f, 0.00f, -4.85f), 0.0f);
    makeInteractive(bedroom, Anim{ ANIM_SCALE, glm::vec3(0.0f), 0.6f, 4.0f },
        2.4f, 35.0f, glm::vec3(-4.05f, 0.80f, -4.05f), glm::vec3(-4.85f, 0.25f, -4.85f));

    addObject(bedroom, "bedroom_suitcase", glm::vec3(4.95f, 0.00f, 0.60f), -90.0f);
    makeInteractive(bedroom, Anim{ ANIM_TRANSLATE, glm::vec3(0.0f, 1.0f, 0.0f), 0.5f, 8.0f },
        2.5f, 35.0f, glm::vec3(3.55f, 0.95f, 0.60f), glm::vec3(4.95f, 0.30f, 0.60f));

    addObject(bedroom, "bedroom_chair", glm::vec3(2.60f, 0.00f, 2.60f), 45.0f);
    makeInteractive(bedroom, Anim{ ANIM_ROTATE, glm::vec3(0.0f, 1.0f, 0.0f), 180.0f, 3.0f },
        2.8f, 35.0f, glm::vec3(1.60f, 1.05f, 1.60f), glm::vec3(2.60f, 0.50f, 2.60f));

    addObject(bedroom, "bedroom_painting", glm::vec3(0.00f, 1.05f, -5.30f), 0.0f);
    makeInteractive(bedroom, Anim{ ANIM_COLOR, glm::vec3(1.0f, 0.0f, 0.0f), 1.0f, 8.0f },
        3.2f, 30.0f, glm::vec3(0.00f, 1.50f, -4.10f), glm::vec3(0.00f, 1.50f, -5.30f));

    bedroom.windowPos = glm::vec3(-5.35f, 0.70f, 1.30f);
    bedroom.windowRotY = 90.0f;
    bedroom.windowIn = glm::vec3(1.0f, 0.0f, 0.0f);
    bedroom.moonW = 0.56f;
    bedroom.moonUp = 1.08f;
    bedroom.orthoEye[0] = glm::vec3(0.00f, 3.44f, -0.38f);
    bedroom.orthoHalfH[0] = 6.03f;
    bedroom.orthoEye[1] = glm::vec3(0.00f, 1.96f, 5.29f);
    bedroom.orthoHalfH[1] = 3.42f;
    bedroom.orthoEye[2] = glm::vec3(5.29f, 1.96f, 0.00f);
    bedroom.orthoHalfH[2] = 3.42f;
    g_scenes.push_back(bedroom);
}
