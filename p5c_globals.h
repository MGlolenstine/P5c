//
// P5c_globals.h - Global state variables using inline functions
// Part of P5c library
//

#ifndef P5C_GLOBALS_H
#define P5C_GLOBALS_H

#include "p5c_platform.h"

// Forward declarations
class Color;
class PVector;

// Global state accessors using inline functions (C++11 compatible)
// This pattern ensures single instance across translation units

inline int& p5c_width() { static int v = 0; return v; }
inline int& p5c_height() { static int v = 0; return v; }
inline int& p5c_window() { static int v = 0; return v; }
inline char& p5c_key() { static char v = 0; return v; }
inline int& p5c_keyCode() { static int v = 0; return v; }
inline int& p5c_mouseX() { static int v = 0; return v; }
inline int& p5c_mouseY() { static int v = 0; return v; }
inline int& p5c_mouseButton() { static int v = 0; return v; }
inline int& p5c_strokeweight() { static int v = 1; return v; }
inline int& p5c_octave() { static int v = 4; return v; }
inline int& p5c_counterV() { static int v = 0; return v; }
inline bool& p5c_translated() { static bool v = false; return v; }
inline std::string& p5c_path() { static std::string v; return v; }
inline int& p5c_framerate() { static int v = 60; return v; }
inline int& p5c_timeToWait() { static int v = 0; return v; }
inline const char*& p5c_title() { static const char* v = nullptr; return v; }

inline std::chrono::milliseconds& p5c_currentTime() {
    static std::chrono::milliseconds v(0);
    return v;
}

// Callback storage
inline P5cCallback& p5c_setup_callback() { static P5cCallback cb = nullptr; return cb; }
inline P5cCallback& p5c_draw_callback() { static P5cCallback cb = nullptr; return cb; }
inline P5cCallback& p5c_mousePressed_callback() { static P5cCallback cb = nullptr; return cb; }
inline P5cCallback& p5c_mouseReleased_callback() { static P5cCallback cb = nullptr; return cb; }
inline P5cCallback& p5c_keyPressed_callback() { static P5cCallback cb = nullptr; return cb; }
inline P5cCallback& p5c_keyReleased_callback() { static P5cCallback cb = nullptr; return cb; }

// Functions to set callbacks
inline void setSetup(P5cCallback cb) { p5c_setup_callback() = cb; }
inline void setDraw(P5cCallback cb) { p5c_draw_callback() = cb; }
inline void setMousePressed(P5cCallback cb) { p5c_mousePressed_callback() = cb; }
inline void setMouseReleased(P5cCallback cb) { p5c_mouseReleased_callback() = cb; }
inline void setKeyPressed(P5cCallback cb) { p5c_keyPressed_callback() = cb; }
inline void setKeyReleased(P5cCallback cb) { p5c_keyReleased_callback() = cb; }

#endif // P5C_GLOBALS_H
