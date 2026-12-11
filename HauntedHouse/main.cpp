#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "model.h"

#include "globals_scene.h"
#include "camera_interaction.h"
#include "views_input.h"
#include "lighting_room.h"

int main()
{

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
    glfwSwapInterval(1);

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        return -1;
    }

    glfwGetFramebufferSize(window, &g_screenWidth, &g_screenHeight);
    glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);

    Shader modelShader("model.vert", "model.frag");
    Shader uiShader("ui.vert", "ui.frag");

    float vertices[] = {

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

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    float quadVertices[] = {

        -0.5f, -0.5f, 0.0f,     0.0f, 1.0f,
         0.5f, -0.5f, 0.0f,     1.0f, 1.0f,
         0.5f,  0.5f, 0.0f,     1.0f, 0.0f,
        -0.5f,  0.5f, 0.0f,     0.0f, 0.0f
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

    unsigned int buttonTex[4] = {
        TextureFromFile("btn_top.png", "ui"),
        TextureFromFile("btn_front.png", "ui"),
        TextureFromFile("btn_side.png", "ui"),
        TextureFromFile("btn_persp.png", "ui")
    };
    unsigned int moonTex = TextureFromFile("moon_window.png", "textures");

    std::cout << "Loading models...\n";
    buildScenes();

    Model playerModel("models/player/player.gltf");
    resetCamera();

    std::cout << "Controls: WASD move, Shift run, Arrows/Right-Mouse look, Scroll zoom\n"
              << "E interact, H horror, F flashlight, L lamp, 1-4 views, F1/F2 rooms, R reset, Esc quit\n\n";

    float lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(window))
    {

        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        float t = currentFrame;

        processInput(window, deltaTime);
        Scene& scene = g_scenes[g_currentScene];

        // update interaction timer and horror fade
        if (g_activeObject >= 0)
        {
            g_interactTime += deltaTime;
            if (g_interactTime >= 2.0f * FLY_TIME + ANIM_TIME)
            {
                g_activeObject = -1;
                g_viewMode = VIEW_PERSPECTIVE;
            }
        }
        if (g_horror){
            g_horrorAmount += deltaTime * 0.7f;
        }
        else {
            g_horrorAmount -= deltaTime * 0.7f;
        }
        g_horrorAmount = glm::clamp(g_horrorAmount, 0.0f, 1.0f);

        float aspect = 1.0f;
        if (g_screenHeight > 0)
        {
            aspect = static_cast<float>(g_screenWidth) / static_cast<float>(g_screenHeight);
        }
        glm::vec3 eye, target, up = WORLD_UP;
        getPlayerCamera(eye, target);
        glm::mat4 projection = glm::perspective(glm::radians(g_fov), aspect, NEAR_PLANE, FAR_PLANE);

        // update interaction timer and horror fade
        if (g_activeObject >= 0)
        {

            const SceneObject& o = scene.objects[g_activeObject];
            float k = 1.0f;
            if (g_interactTime < FLY_TIME)
            {
                k = g_interactTime / FLY_TIME;
            }
            else if (g_interactTime > FLY_TIME + ANIM_TIME)
            {
                k = 1.0f - (g_interactTime - FLY_TIME - ANIM_TIME) / FLY_TIME;
            }
            eye = glm::mix(eye, o.camPos, k);
            target = glm::mix(target, o.camTarget, k);

        }
        else if (g_viewMode != VIEW_PERSPECTIVE)
        {

            eye = scene.orthoEye[g_viewMode];
            if (g_viewMode == VIEW_TOP)
            {
                target = eye + glm::vec3(0.0f, -1.0f, 0.0f); up = glm::vec3(0.0f, 0.0f, -1.0f);
            }
            else if (g_viewMode == VIEW_FRONT)
            {
                target = eye + glm::vec3(0.0f, 0.0f, -1.0f);
            }
            else if (g_viewMode == VIEW_SIDE)
            {
                target = eye - scene.windowIn;
            }

            float orthoHalfH = scene.orthoHalfH[g_viewMode];
            float orthoHalfW = orthoHalfH * aspect;
            projection = glm::ortho(-orthoHalfW, orthoHalfW, -orthoHalfH, orthoHalfH, NEAR_PLANE, FAR_PLANE);
        }

        glm::vec3 shake(std::sin(t * 37.0f) * 0.05f, std::sin(t * 51.0f) * 0.04f, std::cos(t * 43.0f) * 0.05f);
        shake *= g_horrorAmount;
        eye += shake;
        target += shake;

        glm::mat4 view = glm::lookAt(eye, target, up);

        glm::vec3 clear = glm::mix(glm::vec3(0.02f, 0.02f, 0.03f), glm::vec3(0.08f, 0.0f, 0.0f), g_horrorAmount);
        glClearColor(clear.r, clear.g, clear.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        modelShader.use();
        modelShader.setVec3("viewPos", eye);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        glm::vec3 spotPos = g_cameraPos;
        glm::vec3 spotDir = g_cameraFront;

        // update interaction timer and horror fade
        if (g_activeObject >= 0) {
            spotPos = eye; spotDir = glm::normalize(target - eye);
        }
        setLights(modelShader, t, spotPos, spotDir);

        drawRoom(modelShader);

        modelShader.setFloat("material.shininess", 32.0f);
        float env = getAnimStrength();
        for (int i = 0; i < (int)scene.objects.size(); i++)
        {
            SceneObject& o = scene.objects[i];
            glm::vec3 tint(1.0f);
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, o.pos);
            model = glm::rotate(model, glm::radians(o.rotY), WORLD_UP);
            model = animateObject(model, o.horror, t, g_horrorAmount, tint);
            if (i == g_activeObject)
            {
                model = animateObject(model, o.interact, t, env, tint);
            }
            model = glm::scale(model, glm::vec3(1.0f));
            if (i == scene.lampObject){
                tint *= 1.0f + 1.2f * LAMP_LEVELS[g_lampMode];
            }
            modelShader.setMat4("model", model);
            modelShader.setVec3("tint", tint);
            o.model->Draw(modelShader);
        }

        // hide player in 1st person
        bool firstPersonView = (g_viewMode == VIEW_PERSPECTIVE || g_activeObject >= 0) && !g_thirdPerson;
        if (!firstPersonView)
        {

            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(g_cameraPos.x, 0.0f, g_cameraPos.z));
            model = glm::rotate(model, glm::radians(90.0f - g_yaw), WORLD_UP);
            model = glm::scale(model, glm::vec3(1.0f));
            modelShader.setMat4("model", model);
            modelShader.setVec3("tint", glm::vec3(1.0f));
            playerModel.Draw(modelShader);
        }

        // draw moon on window using additive blending
        uiShader.use();
        uiShader.setInt("u_Texture", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindVertexArray(quadVAO);
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, scene.windowPos + WORLD_UP * scene.moonUp
            + scene.windowIn * (scene.windowDepth + 0.015f));
            model = glm::rotate(model, glm::radians(scene.windowRotY), WORLD_UP);
            model = glm::scale(model, glm::vec3(scene.moonW, scene.moonW * MOON_ASPECT, 1.0f));
            uiShader.setMat4("u_Transform", projection * view * model);
            uiShader.setFloat("u_Highlight", 0.0f);
            glBindTexture(GL_TEXTURE_2D, moonTex);
            glEnable(GL_BLEND);
            glBlendFunc(GL_ONE, GL_ONE);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            glDisable(GL_BLEND);
        }

        // draw 2D view buttons on top
        glClear(GL_DEPTH_BUFFER_BIT);
        for (int i = 0; i < 4; i++)
        {
            uiShader.setMat4("u_Transform", buttonTransform(i));
            float highlight = 0.0f;
            if (i == g_viewMode)
            {
                highlight = 0.35f;
            }
            uiShader.setFloat("u_Highlight", highlight);
            glBindTexture(GL_TEXTURE_2D, buttonTex[i]);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteBuffers(1, &quadEBO);

    glfwTerminate();
    return 0;
}
