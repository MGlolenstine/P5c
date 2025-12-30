//
// P5c_window.h - Window management
// Part of P5c library
//

#ifndef P5C_WINDOW_H
#define P5C_WINDOW_H

#include "p5c_text.h"

// Forward declarations
inline void display();
inline void handleResize(int w, int h);

inline void name(const char* s) {
    p5c_title() = s;
}

inline void frameRate(int frames) {
    p5c_framerate() = frames;
    p5c_timeToWait() = int(float(1000) / p5c_framerate());
}

inline long millis() {
    return glutGet(GLUT_ELAPSED_TIME);
}

inline void size(int w_, int h_, int mode = -1) {
    p5c_height() = h_;
    p5c_width() = w_;
    char* myargv[1];
    int myargc = 1;
    myargv[0] = strdup("Untitled");
    glutInit(&myargc, myargv);
    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(p5c_width(), p5c_height());
    if (p5c_title() == nullptr) {
        p5c_window() = glutCreateWindow(myargv[0]);
    } else {
        p5c_window() = glutCreateWindow(strdup(p5c_title()));
    }
    if (mode == 1) {
        glMatrixMode(GL_MODELVIEW);
    }
    glutReshapeFunc(handleResize);
    glutKeyboardFunc(handleKeypress);
    glutKeyboardUpFunc(handleKeyrelease);
    glutMotionFunc(handleMousePos);
    glutPassiveMotionFunc(handleMousePos);
    glutMouseFunc(handleMousePress);
    glutDisplayFunc(display);
}

inline void display() {
    if (!p5c_translated()) {
        glTranslated(-p5c_width() / 2, -p5c_height() / 2, 0);
        frameRate(p5c_framerate());
        p5c_translated() = true;
    }
    while (true) {
        if (std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count() > 
            p5c_currentTime().count() + p5c_timeToWait()) {
            p5c_currentTime() = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch());
            glMatrixMode(GL_MODELVIEW);
            p5c_call_draw();
            glFlush();
            glutPostRedisplay();
            break;
        }
    }
}

inline void handleResize(int w, int h) {
    glTranslated(p5c_width() / 2, p5c_height() / 2, 0);
    p5c_width() = w;
    p5c_height() = h;
    glTranslated(-w / 2, h / 2, 0);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-w / 2, w / 2, -h / 2, h / 2, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    display();
}

#endif // P5C_WINDOW_H

