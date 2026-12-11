#pragma once
// lighting_room.h - PART I (setLights) and PART J (drawSlab, drawRoom, cubeVAO, moonlit window frame).
// Lab 5 (6_multiple_lights lighting uniforms + cube); Lab 4 (scaled cubes).
// Moved verbatim out of main.cpp - only valid when included from main.cpp.
// =====================================================================================================
// PART I - LIGHTS (set every frame)
// REQUIREMENT : "at least 3 light sources, each of a different type ... Light sources change their
//               color intensities using keyboard keys, or automatically without pressing any keys"
//   -> AUTOMATIC: the lamp flame flickers
//   -> KEYS     : L = lamp brightness (bright / dim / very dim / off), F = flashlight on/off
//   Lights: directional = moonlight through the window, point = the room's imported lamp,
//           spot = the player's flashlight.
// REQUIREMENT (Horror Effect): "Light effects & animations (for example: the light dims and moves
//               creepily)" -> moonlight dims, the lamp turns blood red and stutters, the flashlight
//               flickers.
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
// Lab 5 manual (chapter 3, materials): the light colour is animated with sin(glfwGetTime()) at a
//   different speed per channel  -> same idea for the candle flicker below.
// OUTSIDE LAB : #7 the horror numbers (how much the lights dim / redden / flicker).
// =====================================================================================================
// the window's "into the room" direction: the window faces local +Z, turned by windowRotY (Lab 4 rotate)
glm::vec3 windowInward(const Scene& s)
{
    return glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(s.windowRotY), WORLD_UP) * glm::vec4(0.0f, 0.0f, 1.0f, 0.0f));
}

void setLights(Shader& shader, float t, glm::vec3 spotPos, glm::vec3 spotDir)
{
    const Scene& s = g_scenes[g_currentScene];
    float h = g_horrorAmount;                // 0 = normal, 1 = full horror

    // directional light = MOONLIGHT, the main light: it comes in through the window (into the room
    // and downwards) and is the strongest light in the room. It dims during horror.
    float moon = 1.0f - 0.6f * h;            // [OUTSIDE LAB #7]
    shader.setVec3("dirLight.direction", windowInward(s) + glm::vec3(0.0f, -0.75f, 0.15f));
    shader.setVec3("dirLight.ambient", glm::vec3(0.06f, 0.065f, 0.09f) * moon);
    shader.setVec3("dirLight.diffuse", glm::vec3(0.50f, 0.56f, 0.80f) * moon);
    shader.setVec3("dirLight.specular", glm::vec3(0.30f, 0.32f, 0.40f) * moon);

    // point lights = the flames of the room's imported light models (parlor: chandelier + candelabra,
    // bedroom: oil lamp). L key = brightness (bright / dim / very dim / off), and the flames flicker by
    // themselves (automatic). Lab 5 sets pointLights[0..3] one by one; here the same lines run in a loop.
    for (int i = 0; i < 2; i++)
    {
        std::string L = "pointLights[" + std::to_string(i) + "]";
        float level = (s.lampObject[i] >= 0) ? LAMP_LEVELS[g_lampMode] : 0.0f;   // [OUTSIDE LAB #13] no 2nd light model = off
        glm::vec3 color = LAMP_COLOR * level;
        float flicker = 0.85f + 0.15f * std::sin(t * 9.0f + i) * std::sin(t * 23.0f);   // Lab 5 sin(time) colour
        // >>> OUTSIDE LAB #7 : horror -> the flames turn blood red and stutter on/off
        color = glm::mix(color, glm::vec3(1.0f, 0.05f, 0.02f) * level, 0.75f * h);
        float stutter = glm::max(0.0f, std::sin(t * 17.0f + 2.0f * i) * std::sin(t * 5.3f)) * 1.6f + 0.05f;
        flicker = glm::mix(flicker, stutter, h);
        // <<< OUTSIDE LAB #7
        shader.setVec3(L + ".position", s.lampPos[i]);
        shader.setVec3(L + ".ambient", color * 0.05f);
        shader.setVec3(L + ".diffuse", color * flicker * 1.6f);
        shader.setVec3(L + ".specular", color * flicker * 0.5f);
        shader.setFloat(L + ".constant", 1.0f);     // Lab 5 manual attenuation table,
        shader.setFloat(L + ".linear", 0.22f);      //   "range 20" row: Kc 1.0, Kl 0.22, Kq 0.20
        shader.setFloat(L + ".quadratic", 0.20f);
    }

    // spot light = the player's flashlight (from the eyes, where the player looks)
    bool on = g_flashlightOn;
    if (h > 0.5f && std::sin(t * 31.0f) * std::sin(t * 7.0f) > 0.45f) on = false;   // [OUTSIDE LAB #7] flickers
    shader.setVec3("spotLight.position", spotPos);     // Lab 5: camera.Position
    shader.setVec3("spotLight.direction", spotDir);    // Lab 5: camera.Front
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", on ? glm::vec3(1.0f, 0.95f, 0.85f) : glm::vec3(0.0f));
    shader.setVec3("spotLight.specular", on ? glm::vec3(0.8f) : glm::vec3(0.0f));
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
    // >>> OUTSIDE LAB #14 : how many pieces fit best, and their stretched length
    int nx = (int)std::round(w / f.x), nz = (int)std::round(d / f.z), n1 = (int)std::round(lenX / g.x), n2 = (int)std::round(d / g.x);
    float tx = w / nx, tz = d / nz, l1 = lenX / n1, l2 = d / n2;
    for (int j = 0; j < nz; j++)
        // <<< OUTSIDE LAB #14
        drawTiles(shader, s.floorModel, glm::vec3(-s.halfX + tx / 2.0f, -f.y, -s.halfZ + tz * (j + 0.5f)), glm::vec3(tx, 0.0f, 0.0f), nx, 0.0f, glm::vec3(tx / f.x, 1.0f, tz / f.z));
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f, -zb), glm::vec3(l1, 0.0f, 0.0f), n1,   0.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));  // back
    drawTiles(shader, s.wallModel, glm::vec3(-lenX / 2.0f + l1 / 2.0f, 0.0f,  zb), glm::vec3(l1, 0.0f, 0.0f), n1, 180.0f, glm::vec3(l1 / g.x, 1.0f, 1.0f));  // front
    drawTiles(shader, s.wallModel, glm::vec3(-xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), n2,  90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));  // left
    drawTiles(shader, s.wallModel, glm::vec3( xb, 0.0f, -d / 2.0f + l2 / 2.0f), glm::vec3(0.0f, 0.0f, l2), n2, -90.0f, glm::vec3(l2 / g.x, 1.0f, 1.0f));  // right

    // moonlit window = the imported window frame, standing on the inside face of its wall (Lab 4 model
    // matrix). The moon picture is added on top of its glass in main() with the Lab 3 shader, unlit.
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, s.windowPos + windowInward(s) * (s.windowDepth / 2.0f + 0.01f));
    model = glm::rotate(model, glm::radians(s.windowRotY), WORLD_UP);
    shader.setMat4("model", model);
    s.windowModel->Draw(shader);
}

