//
// P5c.h - Processing-like library for C++
// Created by notyours on 10/24/17.
// Updated for cross-platform compatibility (Linux, Windows, macOS)
//
// This is the main umbrella header that includes all P5c modules.
// For selective imports, include individual P5c_*.h files instead.
//
// Usage:
//   #include "P5c.h"
//
//   void setup() { size(800, 600); }
//   void draw() { background(0); ellipse(mouseX, mouseY, 50, 50); }
//
//   int main() {
//       p5c_run(setup, draw);
//       return 0;
//   }
//

#ifndef P5C_H
#define P5C_H

// Include all P5c modules in dependency order
#include "p5c_platform.h"   // Platform detection, includes, constants
#include "p5c_globals.h"    // Global state variables
#include "p5c_math.h"       // Math functions: map, random, dist, noise
#include "p5c_types.h"      // Types: Color, PVector, PImage, PString
#include "p5c_input.h"      // Input handling: keyboard, mouse
#include "p5c_graphics.h"   // Drawing: ellipse, rect, line, fill, stroke
#include "p5c_image.h"      // Image loading and rendering
#include "p5c_text.h"       // Text rendering
#include "p5c_window.h"     // Window management: size, display, frameRate
#include "p5c_path.h"       // Path utilities
#include "p5c_main.h"       // Entry point: p5c_run()

#endif // P5C_H

// Compiler-specific warning pop
#if defined(__clang__)
    #pragma clang diagnostic pop
#elif defined(__GNUC__)
    #pragma GCC diagnostic pop
#elif defined(_MSC_VER)
    #pragma warning(pop)
#endif
