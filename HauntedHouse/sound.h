// =====================================================================================
// sound.h - BONUS: sound effects
// -------------------------------------------------------------------------------------
// REQUIREMENT (BONUS, optional): "Sound and audio features are optional bonus elements.
//   Five different sound effects are added to the 3D world."
//   We use 7: background music (ambience), player movement (footsteps), hitting boundaries
//   (bump), object interaction (creak), camera views (whoosh), horror toggle (horror),
//   switching between scenes (door).
// LAB CODE    : none - no lab covered audio.
// >>> OUTSIDE LAB #11 (BONUS) - this whole file (4 small functions).
//   Uses the Windows built-in "winmm" library (mciSendString), so nothing extra has to be
//   installed. The project description allows this: "You may use any additional libraries."
//   "type mpegvideo" lets several sounds play at the same time and supports "repeat" (loop).
// <<< OUTSIDE LAB #11
// =====================================================================================
#ifndef SOUND_H
#define SOUND_H

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX            // stop windows.h from defining min/max macros that break glm
#undef APIENTRY             // glad.h already defined it; windows.h defines it again (same value)
#include <windows.h>
#include <mmsystem.h>
#include <string>
#pragma comment(lib, "winmm.lib")

// open a .wav file once and give it a short name (alias)
inline void soundLoad(const std::string& file, const std::string& alias)
{
    std::string cmd = "open \"" + file + "\" type mpegvideo alias " + alias;
    mciSendStringA(cmd.c_str(), NULL, 0, NULL);
}

static bool g_soundMuted = false;   // MUTE button / M key: when true nothing is played

// play from the start (loop = keep repeating, used for music and footsteps)
inline void soundPlay(const std::string& alias, bool loop = false)
{
    if (g_soundMuted) return;
    std::string cmd = "play " + alias + " from 0" + (loop ? " repeat" : "");
    mciSendStringA(cmd.c_str(), NULL, 0, NULL);
}

inline void soundStop(const std::string& alias)
{
    std::string cmd = "stop " + alias;
    mciSendStringA(cmd.c_str(), NULL, 0, NULL);
}

// MUTE button / M key: stop the music and footsteps, and block every other sound until unmuted
inline void soundToggleMute()
{
    g_soundMuted = !g_soundMuted;
    if (g_soundMuted) { soundStop("ambience"); soundStop("footsteps"); }
    else soundPlay("ambience", true);
}

#endif
