#pragma once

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

void resetCamera()
{
    g_cameraPos = glm::vec3(0.0f, EYE_HEIGHT, g_scenes[g_currentScene].halfZ - 1.2f);
    g_yaw = -90.0f;
    g_pitch = 0.0f;
    g_fov = START_FOV;
    updateCameraVectors();
}

int g_activeObject = -1;

void switchScene(int index)
{
    if (index == g_currentScene) return;
    g_currentScene = index;
    g_activeObject = -1;
    resetCamera();
}

float g_interactTime = 0.0f;
const float FLY_TIME = 1.0f;
const float ANIM_TIME = 3.5f;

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
        float theta = glm::dot(flatFront, glm::normalize(toObject));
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

void startInteraction()
{
    if (g_activeObject >= 0)
    {
        return;
    }
    int i = findInteractable();
    if (i < 0)
    {
        return;
    }
    g_activeObject = i;
    g_interactTime = 0.0f;
}

// smooth 0 -> 1 -> 0 envelope while animating
float getAnimStrength()
{
    float a = g_interactTime - FLY_TIME;
    if (a <= 0.0f || a >= ANIM_TIME)
    {
        return 0.0f;
    }
    return std::sin(3.14159f * a / ANIM_TIME);
}

glm::mat4 animateObject(glm::mat4 model, const Anim& a, float t, float amount, glm::vec3& tint)
{
    float wave = std::sin(t * a.speed);
    if (a.type == ANIM_ROTATE)
    {
        model = glm::rotate(model, glm::radians(a.amount * wave * amount), a.axis);
    }
    if (a.type == ANIM_TRANSLATE)
    {
        model = glm::translate(model, a.axis * (a.amount * amount * (0.5f + 0.5f * wave)));
    }
    if (a.type == ANIM_SCALE)
    {
        model = glm::scale(model, glm::vec3(1.0f + a.amount * amount * (0.75f + 0.25f * wave)));
    }
    if (a.type == ANIM_COLOR)
    {
        tint = glm::mix(glm::vec3(1.0f), a.axis, amount * (0.75f + 0.25f * wave));
    }
    return model;
}
