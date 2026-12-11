#pragma once

void setLights(Shader& shader, float t, glm::vec3 spotPos, glm::vec3 spotDir)
{
    float h = g_horrorAmount;

    float moon = 1.0f - 0.6f * h;
    shader.setVec3("dirLight.direction", g_scenes[g_currentScene].windowIn + glm::vec3(0.0f, -0.75f, 0.15f));
    shader.setVec3("dirLight.ambient", glm::vec3(0.06f, 0.065f, 0.09f) * moon);
    shader.setVec3("dirLight.diffuse", glm::vec3(0.50f, 0.56f, 0.80f) * moon);
    shader.setVec3("dirLight.specular", glm::vec3(0.30f, 0.32f, 0.40f) * moon);

    glm::vec3 color = LAMP_COLOR * LAMP_LEVELS[g_lampMode];
    shader.setVec3("pointLights[0].position", g_scenes[g_currentScene].lampPos);
    shader.setVec3("pointLights[0].ambient", color * 0.05f);
    shader.setVec3("pointLights[0].diffuse", color * 1.4f);
    shader.setVec3("pointLights[0].specular", color * 0.4f);
    shader.setFloat("pointLights[0].constant", 1.0f);
    shader.setFloat("pointLights[0].linear", 0.22f);
    shader.setFloat("pointLights[0].quadratic", 0.20f);

    bool on = g_flashlightOn;
    if (h > 0.5f && std::sin(t * 31.0f) * std::sin(t * 7.0f) > 0.45f) on = false;
    glm::vec3 spotDiffuse = glm::vec3(0.0f);
    glm::vec3 spotSpecular = glm::vec3(0.0f);
    if (on) {
        spotDiffuse = glm::vec3(1.0f, 0.95f, 0.85f);
        spotSpecular = glm::vec3(0.8f);
    }
    shader.setVec3("spotLight.position", spotPos);
    shader.setVec3("spotLight.direction", spotDir);
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", spotDiffuse);
    shader.setVec3("spotLight.specular", spotSpecular);
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(15.0f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(22.0f)));
}

unsigned int cubeVAO = 0;

void drawTiles(Shader& shader, Model* piece, glm::vec3 start, glm::vec3 step, int n, float rotY, glm::vec3 stretch)
{
    for (int i = 0; i < n; i++)
    {

        // ceiling
    glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, start + step * (float)i);
        model = glm::rotate(model, glm::radians(rotY), WORLD_UP);
        model = glm::scale(model, stretch);
        shader.setMat4("model", model);
        piece->Draw(shader);

    }
}

void drawRoom(Shader& shader)
{
    const Scene& s = g_scenes[g_currentScene];
    float w = s.halfX * 2.0f, d = s.halfZ * 2.0f, h = s.height;
    shader.setFloat("material.shininess", 16.0f);
    shader.setVec3("tint", glm::vec3(1.0f));

    // ceiling
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, h + 0.05f, 0.0f));
    model = glm::scale(model, glm::vec3(w, 0.1f, d));
    shader.setMat4("model", model);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, s.ceilingTex);
    shader.setInt("material.texture_diffuse1", 0);
    shader.setInt("material.texture_specular1", 0);
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // tile floor and walls across the room
    glm::vec3 f = s.floorSize, g = s.wallSize;
    float lenX = w + 2.0f * g.z, zb = s.halfZ + g.z / 2.0f, xb = s.halfX + g.z / 2.0f;

    float tx = w / s.floorNX, tz = d / s.floorNZ, l1 = lenX / s.wallNX, l2 = d / s.wallNZ;
    for (int j = 0; j < s.floorNZ; j++)

        drawTiles(shader, s.floorModel, glm::vec3(-s.halfX + tx / 2.0f, -f.y, -s.halfZ + tz * (j + 0.5f)), glm::vec3(tx, 0.0f, 0.0f), s.floorNX, 0.0f, glm::vec3(tx / f.x, 1.0f, tz / f.z));
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f, -zb), glm::vec3(l1, 0.0f, 0.0f), s.wallNX,   0.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f,  zb), glm::vec3(l1, 0.0f, 0.0f), s.wallNX, 180.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));
    drawTiles(shader, s.wallModel, glm::vec3(-xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), s.wallNZ,  90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));
    drawTiles(shader, s.wallModel, glm::vec3( xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), s.wallNZ, -90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));

    model = glm::mat4(1.0f);
    model = glm::translate(model, s.windowPos + s.windowIn * (s.windowDepth / 2.0f + 0.01f));
    model = glm::rotate(model, glm::radians(s.windowRotY), WORLD_UP);
    shader.setMat4("model", model);
    s.windowModel->Draw(shader);
}
