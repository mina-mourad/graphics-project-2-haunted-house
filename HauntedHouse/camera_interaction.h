#pragma once
// camera_interaction.h - PART C (camera vectors / reset), PART D (scene switching), PART E (interactions).
// Lab 4 camera; Lab 2 / Lab 4 transforms; Lab 5 spot-light angle test.
// Moved out of main.cpp (commit ec84ced); later only the unused hover variable was removed.
// Only valid when included from main.cpp.
// =====================================================================================================
// PART C - CAMERA VECTORS / RESET
// LAB CODE  : Lab 4 - Lab4Camera.cpp -> updateCameraVectors(), clampPitch(), resetCamera()  (exact, except
//             that g_cameraUp is not kept: every lookAt here uses WORLD_UP)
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
        if (o.interact.type == ANIM_NONE)
        {
            continue;
        }
        glm::vec3 toObject = o.camTarget - g_cameraPos;
        toObject.y = 0.0f;
        float distance = glm::length(toObject);
        float theta = glm::dot(flatFront, glm::normalize(toObject));            // Lab 5 spotlight
        if (distance < o.range)
        {
            if (theta > glm::cos(glm::radians(o.maxAngle)))
            {
                if (distance < bestDist)
                {
                    best = i;
                    bestDist = distance;
                }
            }
        }
    }
    return best;
}

void startInteraction()          // E key
{
    if (g_activeObject >= 0)
    {
        return;          // already interacting
    }
    int i = findInteractable();
    if (i < 0)
    {
        return;                        // outside range / angle -> NO action
    }
    g_activeObject = i;                       // [OUTSIDE LAB #5]
    g_interactTime = 0.0f;                    // [OUTSIDE LAB #5]
}

// >>> OUTSIDE LAB #5 : 0 -> 1 -> 0 while the object animates, so it always ends in its initial state
float interactionEnvelope()
{
    float a = g_interactTime - FLY_TIME;
    if (a <= 0.0f || a >= ANIM_TIME)
    {
        return 0.0f;
    }
    return std::sin(3.14159f * a / ANIM_TIME);
}
// <<< OUTSIDE LAB #5

// >>> OUTSIDE LAB #6 : one function for the four animation types (uses Lab 2/3/4 operations)
glm::mat4 applyAnim(glm::mat4 model, const Anim& a, float t, float amount, glm::vec3& tint)
{
    float wave = std::sin(t * a.speed);                                        // Lab 2: sin(t)
    if (a.type == ANIM_ROTATE)
    {
        model = glm::rotate(model, glm::radians(a.amount * wave * amount), a.axis);           // Lab 4
    }
    if (a.type == ANIM_TRANSLATE)
    {
        model = glm::translate(model, a.axis * (a.amount * amount * (0.5f + 0.5f * wave)));   // Lab 4
    }
    if (a.type == ANIM_SCALE)
    {
        model = glm::scale(model, glm::vec3(1.0f + a.amount * amount * (0.75f + 0.25f * wave))); // Lab 2 pulse
    }
    if (a.type == ANIM_COLOR)
    {
        tint = glm::mix(glm::vec3(1.0f), a.axis, amount * (0.75f + 0.25f * wave));          // Lab 3 mix
    }
    return model;
}
// <<< OUTSIDE LAB #6

