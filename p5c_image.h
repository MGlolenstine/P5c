//
// P5c_image.h - Image loading and rendering
// Part of P5c library
//

#ifndef P5C_IMAGE_H
#define P5C_IMAGE_H

#include "p5c_graphics.h"

// Temporarily undefine width/height macros to avoid conflicts with stb_image.h
// Use pragma push/pop if available (GCC/Clang), otherwise use undef
#if defined(__GNUC__) || defined(__clang__)
#pragma push_macro("width")
#pragma push_macro("height")
#undef width
#undef height
#else
#ifdef width
#undef width
#endif
#ifdef height
#undef height
#endif
#endif

// stb_image for cross-platform image loading
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Restore width/height macros after stb_image.h
#if defined(__GNUC__) || defined(__clang__)
#pragma pop_macro("width")
#pragma pop_macro("height")
#else
#ifndef width
#define width p5c_width()
#endif
#ifndef height
#define height p5c_height()
#endif
#endif

inline void image(PImage img, int x, int y, int w = -1, int h = -1) {
    y = p5c_height() - y;
    if (w == -1 && h == -1) {
        w = img.width;
        h = img.height;
    } else if (w != -1 && h == -1) {
        float ratio = (float)w / img.width;
        h = int(img.height * ratio);
    }
    GLuint textureName = img.imgName;
    glColor4d(255, 255, 255, 255);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureName);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0);
    glVertex2f(x, y - h);
    glTexCoord2f(1.0, 0.0);
    glVertex2f(x + w, y - h);
    glTexCoord2f(1.0, 1.0);
    glVertex2f(x + w, y);
    glTexCoord2f(0.0, 1.0);
    glVertex2f(x, y);
    glEnd();
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

inline PImage loadImage(const char url[]) {
    int w, h, channels;
    unsigned char* data = stbi_load(url, &w, &h, &channels, STBI_rgb_alpha);

    if (!data) {
        std::cout << "Failed to load image: " << url << std::endl;
        std::cout << "Error: " << stbi_failure_reason() << std::endl;
        return PImage();
    }

    GLuint textureName;
    PImage img = PImage(w, h);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glGenTextures(1, &textureName);
    glBindTexture(GL_TEXTURE_2D, textureName);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    img.imgName = textureName;

    stbi_image_free(data);
    return img;
}

inline PImage loadPixels() {
    PImage img = PImage(p5c_width(), p5c_height());
    auto* pixmap = (GLubyte*)malloc((size_t)p5c_width() * p5c_height() * 4);
    GLuint textureName;
    glReadBuffer(GL_FRONT_AND_BACK);
    glReadPixels(0, 0, p5c_width(), p5c_height(), GL_RGBA, GL_UNSIGNED_BYTE, pixmap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, p5c_width(), p5c_height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, pixmap);
    glGenTextures(1, &textureName);
    glBindTexture(GL_TEXTURE_2D, textureName);
    img.imgName = textureName;
    return img;
}

#endif // P5C_IMAGE_H

