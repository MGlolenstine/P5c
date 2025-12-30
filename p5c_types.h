//
// P5c_types.h - Core type definitions
// Part of P5c library
//

#ifndef P5C_TYPES_H
#define P5C_TYPES_H

#include "p5c_math.h"

class Color {
public:
    int r;
    int g;
    int b;
    int a;

    Color() : r(0), g(0), b(0), a(255) {}
    explicit Color(int shade) : r(shade), g(shade), b(shade), a(255) {}
    Color(int r_, int g_, int b_) : r(r_), g(g_), b(b_), a(255) {}
    Color(int r_, int g_, int b_, int a_) : r(r_), g(g_), b(b_), a(a_) {}
};

// Color globals (need Color defined first)
inline Color& p5c_strokeCol() { static Color c(0, 0, 0, 255); return c; }
inline Color& p5c_fillCol() { static Color c(255, 255, 255, 255); return c; }
inline Color& p5c_last() { static Color c; return c; }

#define strokeCol p5c_strokeCol()
#define fillCol p5c_fillCol()
#define last p5c_last()

class PVector {
public:
    float x = 0;
    float y = 0;
    float z = 0;

    PVector() : x(0), y(0), z(0) {}
    PVector(float x_, float y_, float z_ = 0) : x(x_), y(y_), z(z_) {}

    void add(PVector p) { x += p.x; y += p.y; z += p.z; }
    void sub(PVector p) { x -= p.x; y -= p.y; z -= p.z; }
    void set(float x_ = 0, float y_ = 0, float z_ = 0) { x = x_; y = y_; z = z_; }
    PVector copy() { return {x, y, z}; }

    void random2D() {
        x = random(-1, 1);
        y = random(-1, 1);
        z = 0;
    }

    void random3D() {
        x = random(-1, 1);
        y = random(-1, 1);
        z = random(-1, 1);
    }

    void mult(float mg) { x *= mg; y *= mg; z *= mg; }
    void div(float dv) { x /= dv; y /= dv; z /= dv; }

    void normalize() {
        auto a = float(sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2)));
        x = x / a; y = y / a; z = z / a;
    }

    void limit(float max) {
        if (magSq() > max * max) {
            normalize();
            mult(max);
        }
    }

    float magSq() { return (x * x + y * y + z * z); }
};

// PVector globals
inline PVector& p5c_lastver() { static PVector v(0, 0, 0); return v; }
#define lastver p5c_lastver()

// dist overload for PVector (needs PVector defined)
inline double dist(PVector a, PVector b) {
    return std::abs(std::sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2) + pow(a.z - b.z, 2)));
}

class PImage {
public:
    std::vector<Color> pixels;
    GLuint imgName;
    int width;
    int height;
    GLint format = GL_RGBA;

    PImage() : imgName(0), width(64), height(64) {}
    PImage(int width_, int height_) : imgName(0), width(width_), height(height_) {}
    PImage(int width_, int height_, int, int, int) : imgName(0), width(width_), height(height_) {}
    PImage(int width_, int height_, int, int, int, int) : imgName(0), width(width_), height(height_) {}

    void flip() {
        glBindTexture(GL_TEXTURE_2D, imgName);
        std::vector<unsigned char> data(width * height * 4);
        glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());

        std::vector<unsigned char> flipped(width * height * 4);
        int rowSize = width * 4;
        for (int y = 0; y < height; y++) {
            memcpy(&flipped[y * rowSize], &data[(height - 1 - y) * rowSize], rowSize);
        }

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, flipped.data());
    }

    void empty() { width = 0; height = 0; }
};

class PString {
    std::string m_text;
public:
    PString() = default;
    explicit PString(std::string s) : m_text(std::move(s)) {}

    PString operator+(const char* tmp) { return PString(m_text + std::string(tmp)); }
    PString operator+(int tmp) { return PString(m_text + std::to_string(tmp)); }
    PString operator+(float tmp) { return PString(m_text + std::to_string(tmp)); }
    PString operator+(char tmp) {
        std::ostringstream os;
        os << tmp;
        return PString(m_text + os.str());
    }
    PString operator+(double tmp) { return PString(m_text + std::to_string(tmp)); }
    PString operator+(long tmp) { return PString(m_text + std::to_string(tmp)); }
    PString operator+(const std::string& tmp) { return PString(m_text + tmp); }
    PString operator+(PString& tmp) { return PString(m_text + tmp.m_text); }
    PString operator+(bool tmp) { return PString(m_text + (tmp ? "True" : "False")); }

    PString& operator=(const char* tmp) { m_text = std::string(tmp); return *this; }
    PString& operator=(int tmp) { m_text = std::to_string(tmp); return *this; }
    PString& operator=(float tmp) { m_text = std::to_string(tmp); return *this; }
    PString& operator=(char tmp) {
        std::ostringstream os;
        os << tmp;
        m_text = os.str();
        return *this;
    }
    PString& operator=(double tmp) { m_text = std::to_string(tmp); return *this; }
    PString& operator=(std::string tmp) { m_text = std::move(tmp); return *this; }
    PString& operator=(bool tmp) { m_text = tmp ? "True" : "False"; return *this; }

    std::string getText() const { return m_text; }

    PString substr(int beginIndex, int length) {
        return PString(m_text.substr(beginIndex, length));
    }

    int length() { return static_cast<int>(m_text.length()); }

    std::vector<PString> split(char regex) {
        std::vector<PString> vps;
        int prevIndex = 0;
        for (size_t i = 0; i < m_text.length(); i++) {
            if (m_text.at(i) != ' ' && m_text.at(i) == regex) {
                vps.emplace_back(m_text.substr(prevIndex, i - prevIndex));
                prevIndex = static_cast<int>(i) + 1;
            }
        }
        vps.emplace_back(m_text.substr(prevIndex, m_text.length() - prevIndex));
        return vps;
    }
};

inline PString operator "" _s(const char* text, std::size_t len) {
    return PString(std::string(text, len));
}

inline void print(PString str) {
    std::cout << str.getText();
}

inline void println(PString str) {
    std::cout << str.getText() << std::endl;
}

#endif // P5C_TYPES_H
