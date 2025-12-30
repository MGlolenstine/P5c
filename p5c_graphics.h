//
// P5c_graphics.h - Drawing primitives
// Part of P5c library
//

#ifndef P5C_GRAPHICS_H
#define P5C_GRAPHICS_H

#include "p5c_input.h"

inline void pushMatrix() { glPushMatrix(); }
inline void popMatrix() { glPopMatrix(); }

inline void translate(int x, int y, int z = 0) {
    y = -y;
    glTranslated(x, y, z);
}

inline void beginShape(GLenum shape = 0) {
    glEnable(GL_BLEND);
    glBegin(shape);
    p5c_counterV() = 0;
}

inline void endShape(GLenum close = 0) {
    if (close == 1) {
        glVertex3d(p5c_lastver().x, p5c_lastver().y, p5c_lastver().z);
    }
    glDisable(GL_BLEND);
    glEnd();
    p5c_counterV() = 0;
}

inline void vertex(float x, float y, float z = 0) {
    p5c_counterV()++;
    y = map(y, 0, p5c_height(), p5c_height(), 0);
    if (p5c_counterV() == 1) {
        p5c_lastver() = PVector(x, y, z);
    }
    glColor3f((float)p5c_fillCol().r / 255, (float)p5c_fillCol().g / 255, (float)p5c_fillCol().b / 255);
    glVertex3d(x, y, z);
}

inline void ellipse(float x, float y, float w, float h) {
    y = map(y, 0, p5c_height(), p5c_height(), 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix();
    glTranslated(x, y, 0);
    glColor4d(p5c_fillCol().r, p5c_fillCol().g, p5c_fillCol().b, p5c_fillCol().a);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        double rad = i * M_PI / 180;
        glVertex2d(cos(rad) * w, sin(rad) * h);
    }
    glEnd();
    glColor4d(p5c_strokeCol().r, p5c_strokeCol().g, p5c_strokeCol().b, p5c_strokeCol().a);
    glLineWidth(p5c_strokeweight());
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        double rad = i * M_PI / 180;
        glVertex2d(std::cos(rad) * w, std::sin(rad) * h);
    }
    glEnd();
    glPopMatrix();
    glDisable(GL_BLEND);
}

inline void rect(float x, float y, float w, float h) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    y = map(y, 0, p5c_height(), p5c_height(), 0);
    h = -h;
    glPushMatrix();
    glTranslated(x, y, 0);
    glColor4f((float)p5c_fillCol().r / 256.0f, (float)p5c_fillCol().g / 256.0f,
              (float)p5c_fillCol().b / 256.0f, (float)p5c_fillCol().a / 256.0f);
    glBegin(GL_POLYGON);
    glVertex3d(0, 0, 0);
    glVertex3d(0, h, 0);
    glVertex3d(w, h, 0);
    glVertex3d(w, 0, 0);
    glEnd();
    glColor4f((float)p5c_strokeCol().r / 256.0f, (float)p5c_strokeCol().g / 256.0f,
              (float)p5c_strokeCol().b / 256.0f, (float)p5c_strokeCol().a / 256.0f);
    glLineWidth(p5c_strokeweight());
    glBegin(GL_LINE_LOOP);
    glVertex3d(0, 0, 0);
    glVertex3d(0, h, 0);
    glVertex3d(w, h, 0);
    glVertex3d(w, 0, 0);
    glEnd();
    glPopMatrix();
    glDisable(GL_BLEND);
}

inline void point(float x, float y) {
    y = map(y, 0, p5c_height(), p5c_height(), 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix();
    glTranslated(x, y, 0);
    glColor4d(p5c_strokeCol().r, p5c_strokeCol().g, p5c_strokeCol().b, p5c_strokeCol().a);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        double rad = i * M_PI / 180;
        glVertex2d(cos(rad) * p5c_strokeweight(), sin(rad) * p5c_strokeweight());
    }
    glEnd();
    glPopMatrix();
    glDisable(GL_BLEND);
}

inline void line(float x1, float y1, float x2, float y2) {
    y1 = map(y1, 0, p5c_height(), p5c_height(), 0);
    y2 = map(y2, 0, p5c_height(), p5c_height(), 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(p5c_strokeweight());
    glColor4d(p5c_strokeCol().r, p5c_strokeCol().g, p5c_strokeCol().b, p5c_strokeCol().a);
    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(x2, y2);
    glEnd();
    glDisable(GL_BLEND);
}

inline void strokeWeight(int stroke) { p5c_strokeweight() = stroke; }

inline void stroke(int r, int g = 256, int b = 256, int a = 255) {
    if (g > 255 && b > 255) { g = r; b = r; }
    p5c_strokeCol() = Color(r, g, b, a);
}

inline void fill(int r, int g = 256, int b = 256, int a = 255) {
    if (g > 255 && b > 255) { g = r; b = r; }
    p5c_fillCol() = Color(r, g, b, a);
}

inline void fill(Color color) { p5c_fillCol() = color; }
inline void noFill() { p5c_fillCol().a = 0; }
inline void noStroke() { p5c_strokeCol().a = 0; }

inline void background(int r, int g = 256, int b = 256, int a = 255) {
    if (g > 255 && b > 255) { g = r; b = r; }
    p5c_last() = Color(r, g, b, a);
    float tmpr = map(r, 0, 255, 0, 1);
    float tmpg = map(g, 0, 255, 0, 1);
    float tmpb = map(b, 0, 255, 0, 1);
    float tmpa = map(a, 0, 255, 0, 1);
    glDrawBuffer(GL_FRONT_AND_BACK);
    glClearColor(tmpr, tmpg, tmpb, tmpa);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

#endif // P5C_GRAPHICS_H

