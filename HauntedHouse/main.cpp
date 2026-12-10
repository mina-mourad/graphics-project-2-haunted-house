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
//   #13 the lamp model glows brighter / darker with its light level (L key)                (1 line)
// =====================================================================================================
//  CONTROLS
//   W/S/A/D move   Arrow keys turn   Left Shift run   Right mouse + drag = look   Scroll = zoom
//   E  interact (only when close enough AND looking at the object)
//   1 TOP  2 FRONT  3 SIDE  4 PERSPECTIVE (press again = toggle 1st / 3rd person)  (or click buttons)
//   H  horror effect on/off      F flashlight on/off      L lamp brightness (bright/dim/very dim/off)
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

#include "globals_scene.h"
#include "camera_interaction.h"
#include "views_input.h"
#include "lighting_room.h"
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
    std::cout << "Loading the haunted house (24 models + player)...\n";
    buildScenes();
    // REQUIREMENT: "a model for the player is required" -> an imported textured human
    // (CesiumMan, Khronos glTF sample assets, CC BY 4.0 - see models/CesiumMan/LICENSE.txt)
    Model playerModel("models/CesiumMan/CesiumMan.obj");
    resetCamera();

    // >>> OUTSIDE LAB #11 : BONUS - load the 7 sound effects, start the background music
    const char* SOUNDS[7] = { "ambience", "footsteps", "bump", "creak", "whoosh", "horror", "door" };
    for (int i = 0; i < 7; i++) soundLoad(std::string("sounds/") + SOUNDS[i] + ".wav", SOUNDS[i]);
    soundPlay("ambience", true);
    // <<< OUTSIDE LAB #11

    // Lab 4: print the controls once
    std::cout <<
        "Controls:\n"
        "  W/S forward/back   A/D left/right   Arrow keys turn   Left Shift = run\n"
        "  Hold RIGHT mouse button + move mouse to look around   Scroll = zoom\n"
        "  E interact   H horror effect   F flashlight   L lamp brightness   M mute\n"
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
            if (i == scene.lampObject) tint *= 1.0f + 1.2f * LAMP_LEVELS[g_lampMode];        // [OUTSIDE LAB #13] lamp glows (L)
            modelShader.setMat4("model", model);
            modelShader.setVec3("tint", tint);
            o.model->Draw(modelShader);
        }

        // ---- the player model (hidden in first person: the camera IS the player's eyes) ----
        bool firstPersonView = (g_viewMode == VIEW_PERSPECTIVE || g_activeObject >= 0) && !g_thirdPerson;
        if (!firstPersonView)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(g_cameraPos.x, 0.0f, g_cameraPos.z));
            model = glm::rotate(model, glm::radians(90.0f - g_yaw), WORLD_UP);   // face where we look
            model = glm::scale(model, glm::vec3(1.16f));                          // 1.51 m -> 1.75 m
            modelShader.setMat4("model", model);
            modelShader.setVec3("tint", glm::vec3(1.0f));
            playerModel.Draw(modelShader);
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
                "Haunted House | %s (F1/F2) | View: %s | Horror(H): %s | Flashlight(F): %s | Lamp(L): %s | Sound(M): %s%s",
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
