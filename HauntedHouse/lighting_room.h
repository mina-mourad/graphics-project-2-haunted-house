#pragma once
// lighting_room.h - PART I (setLights) and PART J (drawSlab, drawRoom, cubeVAO, moonlit window frame).
// Lab 5 (6_multiple_lights lighting uniforms + cube); Lab 4 (scaled cubes).
// Moved out of main.cpp (commit ec84ced); Part I and Part J were later rewritten for the imported models.
// Only valid when included from main.cpp.
// =====================================================================================================
// PART I - LIGHTS (set every frame)
// REQUIREMENT : "at least 3 light sources, each of a different type ... Light sources change their
//               color intensities using keyboard keys, or automatically without pressing any keys"
//   -> KEYS     : L = lamp brightness (bright / dim / very dim / off), F = flashlight on/off
//   Lights: directional = moonlight through the window, point = the room's light model (parlor:
//           chandelier, bedroom: oil lamp), spot = the player's flashlight.
// REQUIREMENT (Horror Effect): "Light effects & animations (for example: the light dims and moves
//               creepily)" -> the moonlight dims and the flashlight flickers.
// LAB CODE    : Lab 5 - 6_multiple_lights.cpp (all the uniform names and values pattern)
// EXACT LAB 5 :
//   lightingShader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
//   lightingShader.setVec3("dirLight.ambient", 0.05f, 0.05f, 0.05f); ... diffuse 0.4 ... specular 0.5
//   lightingShader.setVec3("pointLights[0].position", pointLightPositions[0]);
//   lightingShader.setVec3("pointLights[0].ambient", 0.05f, 0.05f, 0.05f);
//   lightingShader.setVec3("pointLights[0].diffuse", 0.8f, 0.8f, 0.8f);
//   lightingShader.setFloat("pointLights[0].constant", 1.0f);
//   lightingShader.setFloat("pointLights[0].linear", 0.09f);
//   lightingShader.setFloat("pointLights[0].quadratic", 0.032f);     ( Lab 5 has 4, we use 1 )
//   lightingShader.setVec3("spotLight.position", camera.Position);
//   lightingShader.setVec3("spotLight.direction", camera.Front);
//   lightingShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
//   lightingShader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(15.0f)));
// OUTSIDE LAB : #7 the horror numbers (how much the moonlight dims, when the flashlight flickers).
// =====================================================================================================
void setLights(Shader& shader, float t, glm::vec3 spotPos, glm::vec3 spotDir)
{
    const Scene& s = g_scenes[g_currentScene];
    float h = g_horrorAmount;                // 0 = normal, 1 = full horror

    // directional light = MOONLIGHT, the main light: it comes in through the window (into the room
    // and downwards) and is the strongest light in the room. It dims during horror.
    float moon = 1.0f - 0.6f * h;            // [OUTSIDE LAB #7]
    shader.setVec3("dirLight.direction", s.windowIn + glm::vec3(0.0f, -0.75f, 0.15f));
    shader.setVec3("dirLight.ambient", glm::vec3(0.06f, 0.065f, 0.09f) * moon);
    shader.setVec3("dirLight.diffuse", glm::vec3(0.50f, 0.56f, 0.80f) * moon);
    shader.setVec3("dirLight.specular", glm::vec3(0.30f, 0.32f, 0.40f) * moon);

    // point light = the flame of the room's light model (parlor: chandelier, bedroom: oil lamp).
    // L key = brightness (bright / dim / very dim / off). Steady: no flicker.
    glm::vec3 color = LAMP_COLOR * LAMP_LEVELS[g_lampMode];
    shader.setVec3("pointLights[0].position", s.lampPos);
    shader.setVec3("pointLights[0].ambient", color * 0.05f);
    shader.setVec3("pointLights[0].diffuse", color * 1.4f);
    shader.setVec3("pointLights[0].specular", color * 0.4f);
    shader.setFloat("pointLights[0].constant", 1.0f);     // Lab 5 manual attenuation table,
    shader.setFloat("pointLights[0].linear", 0.22f);      //   "range 20" row: Kc 1.0, Kl 0.22, Kq 0.20
    shader.setFloat("pointLights[0].quadratic", 0.20f);

    // spot light = the player's flashlight (from the eyes, where the player looks)
    bool on = g_flashlightOn;
    if (h > 0.5f && std::sin(t * 31.0f) * std::sin(t * 7.0f) > 0.45f) on = false;   // [OUTSIDE LAB #7] flickers
    glm::vec3 spotDiffuse = glm::vec3(0.0f);            // F key: off = no light
    glm::vec3 spotSpecular = glm::vec3(0.0f);
    if (on) {
        spotDiffuse = glm::vec3(1.0f, 0.95f, 0.85f);
        spotSpecular = glm::vec3(0.8f);
    }
    shader.setVec3("spotLight.position", spotPos);     // Lab 5: camera.Position
    shader.setVec3("spotLight.direction", spotDir);    // Lab 5: camera.Front
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", spotDiffuse);
    shader.setVec3("spotLight.specular", spotSpecular);
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(15.0f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(22.0f)));
}

// =====================================================================================================
// PART J - ROOM: imported floor tiles (ground surface), imported wall segments, ceiling, imported window
// REQUIREMENT : "Include a ground surface so the player has something to move across." / "Apply
//               textures to every model." / Lighting: "Directional - Sunlight or moonlight across the
//               whole scene" -> the moon is seen through a window and its light comes from that side.
// LAB CODE    : Lab 4 Template main.cpp -> "model = glm::translate(...); model = glm::scale(...);
//                ourShader.setMat4("model", model); ourModel.Draw(ourShader);" for every floor tile,
//               wall segment and the window frame (imported models).
//               Lab 5 - 6_multiple_lights.cpp -> the 36-vertex cube (positions, normals, texture
//               coords), "glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, diffuseMap);",
//               "glBindVertexArray(cubeVAO); ... lightingShader.setMat4("model", model);
//                glDrawArrays(GL_TRIANGLES, 0, 36);"   -> the ceiling (a flat textured cube)
//               Lab 4 - Lab4Camera.cpp pillars: model = translate(...); model = scale(model, vec3(1,3,1));
// OUTSIDE LAB : #8 uvScale (texture repeats instead of one stretched image) on the ceiling;
//               #14 repeating ONE loaded floor tile / wall segment over the floor and along the walls,
//               stretched a little (at most about 6 %) so a whole number of pieces fits exactly.
// =====================================================================================================
unsigned int cubeVAO = 0;

void drawSlab(Shader& shader, unsigned int texture, glm::vec3 pos, glm::vec3 size, float rotY, glm::vec2 uvRepeat)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, pos);
    model = glm::rotate(model, glm::radians(rotY), WORLD_UP);
    model = glm::scale(model, size);
    shader.setMat4("model", model);
    shader.setVec2("uvScale", uvRepeat);     // [OUTSIDE LAB #8]

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    shader.setInt("material.texture_diffuse1", 0);
    shader.setInt("material.texture_specular1", 0);
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

// >>> OUTSIDE LAB #14 : draw one imported piece n times in a row (start, start + step, ...);
// "stretch" makes a whole number of pieces fit the room exactly
void drawTiles(Shader& shader, Model* piece, glm::vec3 start, glm::vec3 step, int n, float rotY, glm::vec3 stretch)
{
    for (int i = 0; i < n; i++)
    {
        // <<< OUTSIDE LAB #14
        glm::mat4 model = glm::mat4(1.0f);                         // Lab 4 Template: one model matrix per copy
        model = glm::translate(model, start + step * (float)i);
        model = glm::rotate(model, glm::radians(rotY), WORLD_UP);
        model = glm::scale(model, stretch);
        shader.setMat4("model", model);
        piece->Draw(shader);
        // >>> OUTSIDE LAB #14
    }
}
// <<< OUTSIDE LAB #14

void drawRoom(Shader& shader)
{
    const Scene& s = g_scenes[g_currentScene];
    float w = s.halfX * 2.0f, d = s.halfZ * 2.0f, h = s.height;
    shader.setFloat("material.shininess", 16.0f);
    shader.setVec3("tint", glm::vec3(1.0f));
    // ceiling = a flat textured cube (1 texture tile = 2 m)
    drawSlab(shader, s.ceilingTex, glm::vec3(0.0f, h + 0.05f, 0.0f), glm::vec3(w, 0.1f, d), 0.0f, glm::vec2(w / 2.0f, d / 2.0f));
    shader.setVec2("uvScale", glm::vec2(1.0f));                    // [OUTSIDE LAB #8] imported models: no tiling

    // floor tiles (top surface at y = 0) and wall segments (their +z face is the inside face). The back and
    // front walls are longer by the wall thickness at both ends, so the corners are closed.
    glm::vec3 f = s.floorSize, g = s.wallSize;
    float lenX = w + 2.0f * g.z, zb = s.halfZ + g.z / 2.0f, xb = s.halfX + g.z / 2.0f;   // wall centre lines
    // >>> OUTSIDE LAB #14 : the stretched length of each piece (the piece counts are stored per room)
    float tx = w / s.floorNX, tz = d / s.floorNZ, l1 = lenX / s.wallNX, l2 = d / s.wallNZ;
    for (int j = 0; j < s.floorNZ; j++)
        // <<< OUTSIDE LAB #14
        drawTiles(shader, s.floorModel, glm::vec3(-s.halfX + tx / 2.0f, -f.y, -s.halfZ + tz * (j + 0.5f)), glm::vec3(tx, 0.0f, 0.0f), s.floorNX, 0.0f, glm::vec3(tx / f.x, 1.0f, tz / f.z));
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f, -zb), glm::vec3(l1, 0.0f, 0.0f), s.wallNX,   0.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));  // back
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f,  zb), glm::vec3(l1, 0.0f, 0.0f), s.wallNX, 180.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));  // front
    drawTiles(shader, s.wallModel, glm::vec3(-xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), s.wallNZ,  90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));  // left
    drawTiles(shader, s.wallModel, glm::vec3( xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), s.wallNZ, -90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));  // right

    // moonlit window = the imported window frame, standing on the inside face of its wall (Lab 4 model
    // matrix). The moon picture is added on top of its glass in main() with the Lab 3 shader, unlit.
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, s.windowPos + s.windowIn * (s.windowDepth / 2.0f + 0.01f));
    model = glm::rotate(model, glm::radians(s.windowRotY), WORLD_UP);
    shader.setMat4("model", model);
    s.windowModel->Draw(shader);
}

