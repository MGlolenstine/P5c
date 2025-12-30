//
// P5c_platform.h - Platform detection, compiler setup, and standard includes
// Part of P5c library
//

#ifndef P5C_PLATFORM_H
#define P5C_PLATFORM_H

// Platform detection
#if defined(_WIN32) || defined(_WIN64)
    #define P5C_PLATFORM_WINDOWS
#elif defined(__APPLE__) && defined(__MACH__)
    #define P5C_PLATFORM_MACOS
#elif defined(__linux__)
    #define P5C_PLATFORM_LINUX
#else
    #error "Unsupported platform"
#endif

// Compiler-specific warning suppressions
#if defined(__clang__)
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wunused-parameter"
    #pragma clang diagnostic ignored "-Wreturn-stack-address"
    #pragma clang diagnostic ignored "-Wmissing-noreturn"
    #pragma clang diagnostic ignored "-Wdeprecated-declarations"
#elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wunused-parameter"
    #pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
    #pragma warning(push)
    #pragma warning(disable: 4100)
    #pragma warning(disable: 4996)
#endif

// Weak symbol support
#if defined(__GNUC__) || defined(__clang__)
    #define P5C_WEAK __attribute__((weak))
#else
    #define P5C_WEAK
#endif

// Windows-specific setup
#ifdef P5C_PLATFORM_WINDOWS
    #define NOMINMAX
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    #pragma comment(lib, "freeglut.lib")
    #pragma comment(lib, "opengl32.lib")
    #pragma comment(lib, "glu32.lib")
    #pragma comment(lib, "DevIL.lib")
    #pragma comment(lib, "ILU.lib")
    #pragma comment(lib, "ILUT.lib")
#endif

// Constants
const int CLOSE = 1;
const int P3D = 1;

// Standard includes
#include <chrono>
#include <cmath>
#include <iostream>
#include <fstream>
#include <cstring>
#include <utility>
#include <vector>
#include <cstdlib>
#include <sstream>
#include <algorithm>
#include <random>
#include <string>

// Platform-specific includes
#ifdef P5C_PLATFORM_WINDOWS
    #include <direct.h>
    #define getcwd _getcwd
#elif defined(P5C_PLATFORM_MACOS)
    #include <unistd.h>
    #include <mach-o/dyld.h>
    #include <limits.h>
#else
    #include <unistd.h>
    #include <linux/limits.h>
#endif

// OpenGL and GLUT includes
#ifdef P5C_PLATFORM_MACOS
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
    #include <GLUT/glut.h>
#else
    #include <GL/freeglut.h>
    #include <GL/freeglut_std.h>
    #include <GL/freeglut_ext.h>
#endif

// Callback type for user functions
typedef void (*P5cCallback)();

#endif // P5C_PLATFORM_H
