#pragma once
// views_input.h - PART F (view buttons + hit test), PART G (GLFW callbacks), PART H (processInput + boundaries).
// Lab 3 (buttons, cursor -> NDC, pointInTriangle, boundary check); Lab 4 (ortho, keyCallback, mouse look).
// Moved verbatim out of main.cpp - only valid when included from main.cpp.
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
                else soundToggleMute();      // 5th button = MUTE (BONUS, sound.h)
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
    case GLFW_KEY_L:      g_lampMode = (g_lampMode + 1) % 4; break;   // lamp: bright / dim / very dim / off
    case GLFW_KEY_M:      soundToggleMute(); break; // BONUS: mute (sound.h)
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
    if (g_activeObject >= 0) return;         // the camera is busy with an interaction

    float speed = MOVE_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        speed *= SPRINT_MULTIPLIER;

    bool moving = false;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { g_cameraPos += g_cameraFront * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { g_cameraPos -= g_cameraFront * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { g_cameraPos += g_cameraRight * speed; moving = true; }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { g_cameraPos -= g_cameraRight * speed; moving = true; }
    g_cameraPos.y = EYE_HEIGHT;              // [OUTSIDE LAB #2] walk on the floor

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
    if (moving && !g_footstepsPlaying) { soundPlay("footsteps", true); g_footstepsPlaying = true; }
    if (!moving && g_footstepsPlaying) { soundStop("footsteps"); g_footstepsPlaying = false; }
    if (hit && !g_wasHittingWall) soundPlay("bump");
    g_wasHittingWall = hit;
    // <<< OUTSIDE LAB #11
}

