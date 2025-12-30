//
// P5c_main.h - Entry point and initialization
// Part of P5c library
//
// Usage: In your main(), call p5c_run(setupFunc, drawFunc)
// Example:
//   void setup() { size(800, 600); }
//   void draw() { background(0); }
//   int main() {
//       p5c_run(setup, draw);
//       return 0;
//   }
//

#ifndef P5C_MAIN_H
#define P5C_MAIN_H

#include "p5c_path.h"

// Main entry point - call this from your main() function
// setupFunc: your setup function (called once at start)
// drawFunc: your draw function (called every frame)
// Optional callbacks for mouse/keyboard events
inline void p5c_run(
    P5cCallback setupFunc,
    P5cCallback drawFunc,
    P5cCallback mousePressedFunc = nullptr,
    P5cCallback mouseReleasedFunc = nullptr,
    P5cCallback keyPressedFunc = nullptr,
    P5cCallback keyReleasedFunc = nullptr
) {
    // stb_image: flip images vertically to match OpenGL texture coordinates
    stbi_set_flip_vertically_on_load(true);
    
    // Set up callbacks
    p5c_setup_callback() = setupFunc;
    p5c_draw_callback() = drawFunc;
    p5c_mousePressed_callback() = mousePressedFunc;
    p5c_mouseReleased_callback() = mouseReleasedFunc;
    p5c_keyPressed_callback() = keyPressedFunc;
    p5c_keyReleased_callback() = keyReleasedFunc;
    
    // Initialize state
    p5c_strokeCol() = Color(0, 0, 0, 255);
    p5c_fillCol() = Color(255, 255, 255, 255);
    p5c_lastver() = PVector(0, 0, 0);
    p5c_timeToWait() = int(float(1000) / p5c_framerate());
    p5c_currentTime() = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch());
    srand(static_cast<unsigned int>(time(nullptr)));
    
    // Call user's setup function
    p5c_call_setup();
    
    // Start the main loop
    glutMainLoop();
}

// Simplified version - just setup and draw
inline void p5c_run(P5cCallback setupFunc, P5cCallback drawFunc) {
    p5c_run(setupFunc, drawFunc, nullptr, nullptr, nullptr, nullptr);
}

#endif // P5C_MAIN_H

