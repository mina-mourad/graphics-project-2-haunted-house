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

    // point light = the room's imported LAMP. L key = brightness (bright / dim / very dim / off),
    // and the flame flickers by itself (automatic).
    glm::vec3 color = LAMP_COLOR * LAMP_LEVELS[g_lampMode];
    float flicker = 0.85f + 0.15f * std::sin(t * 9.0f) * std::sin(t * 23.0f);   // Lab 5 sin(time) colour
    // >>> OUTSIDE LAB #7 : horror -> the lamp turns blood red and stutters on/off
    color = glm::mix(color, glm::vec3(1.0f, 0.05f, 0.02f) * LAMP_LEVELS[g_lampMode], 0.75f * h);
    float stutter = glm::max(0.0f, std::sin(t * 17.0f) * std::sin(t * 5.3f)) * 1.6f + 0.05f;
    flicker = glm::mix(flicker, stutter, h);
    // <<< OUTSIDE LAB #7
    shader.setVec3("pointLights[0].position", s.lampPos);
    shader.setVec3("pointLights[0].ambient", color * 0.05f);
    shader.setVec3("pointLights[0].diffuse", color * flicker * 1.6f);
    shader.setVec3("pointLights[0].specular", color * flicker * 0.5f);
    shader.setFloat("pointLights[0].constant", 1.0f);     // Lab 5 manual attenuation table,
    shader.setFloat("pointLights[0].linear", 0.22f);      //   "range 20" row: Kc 1.0, Kl 0.22, Kq 0.20
    shader.setFloat("pointLights[0].quadratic", 0.20f);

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
// PART J - ROOM: textured floor (ground surface), 4 walls, ceiling and the moonlit window
// REQUIREMENT : "Include a ground surface so the player has something to move across." / "Apply
//               textures to every model." / Lighting: "Directional - Sunlight or moonlight across the
//               whole scene" -> the moon is seen through a window and its light comes from that side.
// LAB CODE    : Lab 5 - 6_multiple_lights.cpp -> the 36-vertex cube (positions, normals, texture
//               coords), "glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, diffuseMap);",
//               "glBindVertexArray(cubeVAO); ... lightingShader.setMat4("model", model);
//                glDrawArrays(GL_TRIANGLES, 0, 36);"
//               Lab 4 - Lab4Camera.cpp pillars: model = translate(...); model = scale(model, vec3(1,3,1));
//               -> a cube scaled flat = floor / wall slab.
// OUTSIDE LAB : #8 uvScale (texture repeats instead of one stretched image).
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

void drawRoom(Shader& shader)
{
    const Scene& s = g_scenes[g_currentScene];
    float w = s.halfX * 2.0f, d = s.halfZ * 2.0f, h = s.height;
    shader.setFloat("material.shininess", 16.0f);
    shader.setVec3("tint", glm::vec3(1.0f));
    // floor + ceiling (1 texture tile = 1.5 m)
    drawSlab(shader, s.floorTex,   glm::vec3(0.0f, -0.05f, 0.0f),    glm::vec3(w, 0.1f, d), 0.0f, glm::vec2(w / 1.5f, d / 1.5f));
    drawSlab(shader, s.ceilingTex, glm::vec3(0.0f, h + 0.05f, 0.0f), glm::vec3(w, 0.1f, d), 0.0f, glm::vec2(w / 2.0f, d / 2.0f));
    // back / front walls, then left / right walls (rotated 90 degrees so the wallpaper stays upright)
    drawSlab(shader, s.wallTex, glm::vec3(0.0f, h / 2.0f, -s.halfZ - 0.05f), glm::vec3(w + 0.2f, h, 0.1f), 0.0f,  glm::vec2(w / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3(0.0f, h / 2.0f,  s.halfZ + 0.05f), glm::vec3(w + 0.2f, h, 0.1f), 0.0f,  glm::vec2(w / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3(-s.halfX - 0.05f, h / 2.0f, 0.0f), glm::vec3(d + 0.2f, h, 0.1f), 90.0f, glm::vec2(d / 2.0f, h / 2.0f));
    drawSlab(shader, s.wallTex, glm::vec3( s.halfX + 0.05f, h / 2.0f, 0.0f), glm::vec3(d + 0.2f, h, 0.1f), 90.0f, glm::vec2(d / 2.0f, h / 2.0f));

    // moonlit window: wooden frame, cross bars and sill = thin cubes (Lab 4 pillars: scaled cubes).
    // The glass (night sky with the moon) is drawn in main() with the Lab 3 shader, unlit.
    glm::vec3 c = s.windowPos, up = WORLD_UP, in = windowInward(s);
    glm::vec3 along = glm::cross(up, in);                           // direction along the wall
    float fw = WINDOW_W, fh = WINDOW_H;
    drawSlab(shader, g_windowFrameTex, c + up * (fh / 2 + 0.05f), glm::vec3(fw + 0.2f, 0.1f, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c - up * (fh / 2 + 0.05f), glm::vec3(fw + 0.2f, 0.1f, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c + along * (fw / 2 + 0.05f), glm::vec3(0.1f, fh, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c - along * (fw / 2 + 0.05f), glm::vec3(0.1f, fh, 0.12f), s.windowRotY, glm::vec2(1.0f));
    drawSlab(shader, g_windowFrameTex, c, glm::vec3(0.05f, fh, 0.06f), s.windowRotY, glm::vec2(1.0f));            // vertical bar
    drawSlab(shader, g_windowFrameTex, c + up * 0.25f, glm::vec3(fw, 0.05f, 0.06f), s.windowRotY, glm::vec2(1.0f)); // cross bar
    drawSlab(shader, g_windowFrameTex, c - up * (fh / 2 + 0.12f) + in * 0.08f, glm::vec3(fw + 0.35f, 0.05f, 0.22f), s.windowRotY, glm::vec2(1.0f)); // sill
}

