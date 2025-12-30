//
// P5c_text.h - Text rendering functions
// Part of P5c library
//

#ifndef P5C_TEXT_H
#define P5C_TEXT_H

#include "p5c_image.h"

// Use drawText to avoid conflict with PString::text member
inline void text(char c[], int x, int y) {
    y = p5c_height() - y;
    pushMatrix();
    glColor3d(p5c_fillCol().r, p5c_fillCol().g, p5c_fillCol().b);
    glRasterPos2d(x, y);
    for (size_t i = 0; i < strlen(c); i++) {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, c[i]);
    }
    popMatrix();
}

inline void text(PString string, int x, int y) {
    y = p5c_height() - y;
    pushMatrix();
    glColor3d(p5c_fillCol().r, p5c_fillCol().g, p5c_fillCol().b);
    glRasterPos2d(x, y);
    for (size_t i = 0; i < string.getText().length(); i++) {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, string.getText().at(i));
    }
    popMatrix();
}

inline int textWidth(PString string) {
    return static_cast<int>(string.getText().length() * 9);
}

#endif // P5C_TEXT_H

