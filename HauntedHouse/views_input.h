#pragma once

void selectView(int view)
{
    // pressing 4 while already in perspective toggles 1st/3rd person
    if (view == VIEW_PERSPECTIVE && g_viewMode == VIEW_PERSPECTIVE)
    {
        g_thirdPerson = !g_thirdPerson;
    }
    g_viewMode = view;
}

void getPlayerCamera(glm::vec3& eye, glm::vec3& target)
{
    if (!g_thirdPerson)
    {
        eye = g_cameraPos;
        target = g_cameraPos + g_cameraFront;
        return;
    }

    // keep third-person camera inside the room
    eye = g_cameraPos - g_cameraFront * 2.0f + glm::vec3(0.0f, 0.4f, 0.0f);
    float maxX = g_scenes[g_currentScene].halfX - 0.2f;
    float maxZ = g_scenes[g_currentScene].halfZ - 0.2f;
    float maxY = g_scenes[g_currentScene].height - 0.2f;
    if (eye.x < -maxX) eye.x = -maxX;
    if (eye.x >  maxX) eye.x =  maxX;
    if (eye.z < -maxZ) eye.z = -maxZ;
    if (eye.z >  maxZ) eye.z =  maxZ;
    if (eye.y < 0.3f) eye.y = 0.3f;
    if (eye.y > maxY) eye.y = maxY;
    target = g_cameraPos + g_cameraFront;

}

glm::mat4 buttonTransform(int i)
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(-0.80f + i * 0.31f, 0.92f, 0.0f));
    return glm::scale(transform, glm::vec3(0.29f, 0.09f, 1.0f));
}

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

void framebufferSizeCallback(GLFWwindow*, int width, int height)
{
    g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int)
{

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        glm::vec2 cursorNDC(
            (2.0f * (float)mouseX) / g_screenWidth - 1.0f,
            1.0f - (2.0f * (float)mouseY) / g_screenHeight);
        for (int i = 0; i < 4; i++)
        {
            glm::mat4 t = buttonTransform(i);
            glm::vec2 a = glm::vec2(t * glm::vec4(-0.5f, -0.5f, 0.0f, 1.0f));
            glm::vec2 b = glm::vec2(t * glm::vec4( 0.5f, -0.5f, 0.0f, 1.0f));
            glm::vec2 c = glm::vec2(t * glm::vec4( 0.5f,  0.5f, 0.0f, 1.0f));
            glm::vec2 d = glm::vec2(t * glm::vec4(-0.5f,  0.5f, 0.0f, 1.0f));
            if (pointInTriangle(cursorNDC, a, b, c) || pointInTriangle(cursorNDC, c, d, a))
            {
                selectView(i);
            }
        }
    }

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

void cursorPosCallback(GLFWwindow*, double xpos, double ypos)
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

void scrollCallback(GLFWwindow*, double, double yoffset)
{
    g_fov -= static_cast<float>(yoffset) * 2.0f;
    g_fov = glm::clamp(g_fov, 10.0f, 100.0f);
}

void keyCallback(GLFWwindow* window, int key, int, int action, int)
{
    if (action != GLFW_PRESS) return;

    switch (key) {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, true); break;
    case GLFW_KEY_R: resetCamera(); break;

    case GLFW_KEY_1:
        selectView(VIEW_TOP);
        break;
    case GLFW_KEY_2:
        selectView(VIEW_FRONT);
        break;
    case GLFW_KEY_3:
        selectView(VIEW_SIDE);
        break;
    case GLFW_KEY_4:
        selectView(VIEW_PERSPECTIVE);
        break;

    case GLFW_KEY_E:
        startInteraction();
        break;

    case GLFW_KEY_H:
        g_horror = !g_horror;
        break;

    case GLFW_KEY_F: g_flashlightOn = !g_flashlightOn; break;
    case GLFW_KEY_L: g_lampMode = (g_lampMode + 1) % 4; break;

    case GLFW_KEY_F1: switchScene(0); break;
    case GLFW_KEY_F2: switchScene(1); break;
    }
}

void processInput(GLFWwindow* window, float deltaTime)
{
    if (g_activeObject >= 0) return;

    float speed = MOVE_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        speed *= SPRINT_MULTIPLIER;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_cameraPos += g_cameraFront * speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_cameraPos -= g_cameraFront * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_cameraPos += g_cameraRight * speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_cameraPos -= g_cameraRight * speed;
    g_cameraPos.y = EYE_HEIGHT;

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

    float limitX = g_scenes[g_currentScene].halfX - 0.35f;
    float limitZ = g_scenes[g_currentScene].halfZ - 0.35f;
    if (g_cameraPos.x <= -limitX) g_cameraPos.x = -limitX;
    if (g_cameraPos.x >= limitX)  g_cameraPos.x = limitX;
    if (g_cameraPos.z <= -limitZ) g_cameraPos.z = -limitZ;
    if (g_cameraPos.z >= limitZ)  g_cameraPos.z = limitZ;
}
