//
// P5c_input.h - Input handling (keyboard and mouse)
// Part of P5c library
//

#ifndef P5C_INPUT_H
#define P5C_INPUT_H

#include "p5c_types.h"

// Helper to call setup
inline void p5c_call_setup() {
    if (p5c_setup_callback()) {
        p5c_setup_callback()();
    }
}

// Helper to call draw
inline void p5c_call_draw() {
    if (p5c_draw_callback()) {
        p5c_draw_callback()();
    }
}

// Helper to call mousePressed
inline void p5c_call_mousePressed() {
    if (p5c_mousePressed_callback()) {
        p5c_mousePressed_callback()();
    }
}

// Helper to call mouseReleased
inline void p5c_call_mouseReleased() {
    if (p5c_mouseReleased_callback()) {
        p5c_mouseReleased_callback()();
    }
}

// Helper to call keyPressed
inline void p5c_call_keyPressed() {
    if (p5c_keyPressed_callback()) {
        p5c_keyPressed_callback()();
    }
}

// Helper to call keyReleased
inline void p5c_call_keyReleased() {
    if (p5c_keyReleased_callback()) {
        p5c_keyReleased_callback()();
    }
}

inline void handleMousePress(int button, int state, int x, int y) {
    p5c_mouseX() = x;
    p5c_mouseY() = y;
    p5c_mouseButton() = button;
    if (state == GLUT_DOWN) {
        p5c_call_mousePressed();
    } else {
        p5c_call_mouseReleased();
    }
}

inline void handleMousePos(int x, int y) {
    p5c_mouseX() = x;
    p5c_mouseY() = y;
}

inline void handleKeypress(unsigned char input, int x, int y) {
    p5c_key() = (char)input;
    p5c_keyCode() = input;
    p5c_call_keyPressed();
}

inline void handleKeyrelease(unsigned char input, int x, int y) {
    p5c_key() = input;
    p5c_keyCode() = input;
    p5c_call_keyReleased();
}

#endif // P5C_INPUT_H

