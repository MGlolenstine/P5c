//
// P5c_math.h - Math functions
// Part of P5c library
//

#ifndef P5C_MATH_H
#define P5C_MATH_H

#include "p5c_globals.h"

// Forward declaration
class PVector;

inline float map(float n, float min1, float max1, float min2, float max2) {
    return min2 + (max2 - min2) * ((n - min1) / (max1 - min1));
}

inline float random(int min, int max = 0) {
    if (min > max) {
        max = min;
        min = 0;
    }
    float r = min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
    return r;
}

inline double dist(float a1, float a2, float a3, float a4) {
    return std::sqrt(pow(a3 - a1, 2) + pow(a4 - a2, 2));
}

inline double dist(float a1, float a2, float a3, float a4, float a5, float a6) {
    return std::sqrt(pow(a1 - a4, 2) + pow(a2 - a5, 2) + pow(a3 - a6, 2));
}

inline float noiseCalc(double x, double y, int nbOctave) {
    int result = 0;
    int frequence256 = 256;
    auto sx = (int)((x) * frequence256);
    auto sy = (int)((y) * frequence256);
    int octave1 = nbOctave;
    while (octave1 != 0) {
        int bX = sx & 0xFF;
        int bY = sy & 0xFF;
        int sxp = sx >> 8;
        int syp = sy >> 8;

        int Y1376312589_00 = syp * 1376312589;
        int Y1376312589_01 = Y1376312589_00 + 1376312589;
        int XY1376312589_00 = sxp + Y1376312589_00;
        int XY1376312589_10 = XY1376312589_00 + 1;
        int XY1376312589_01 = sxp + Y1376312589_01;
        int XY1376312589_11 = XY1376312589_01 + 1;

        int XYBASE_00 = (XY1376312589_00 << 13) ^ XY1376312589_00;
        int XYBASE_10 = (XY1376312589_10 << 13) ^ XY1376312589_10;
        int XYBASE_01 = (XY1376312589_01 << 13) ^ XY1376312589_01;
        int XYBASE_11 = (XY1376312589_11 << 13) ^ XY1376312589_11;

        int alt1 = (XYBASE_00 * (XYBASE_00 * XYBASE_00 * 15731 + 789221) + 1376312589);
        int alt2 = (XYBASE_10 * (XYBASE_10 * XYBASE_10 * 15731 + 789221) + 1376312589);
        int alt3 = (XYBASE_01 * (XYBASE_01 * XYBASE_01 * 15731 + 789221) + 1376312589);
        int alt4 = (XYBASE_11 * (XYBASE_11 * XYBASE_11 * 15731 + 789221) + 1376312589);

        int grad1X = (alt1 & 0xFF) - 128;
        int grad1Y = ((alt1 >> 8) & 0xFF) - 128;
        int grad2X = (alt2 & 0xFF) - 128;
        int grad2Y = ((alt2 >> 8) & 0xFF) - 128;
        int grad3X = (alt3 & 0xFF) - 128;
        int grad3Y = ((alt3 >> 8) & 0xFF) - 128;
        int grad4X = (alt4 & 0xFF) - 128;
        int grad4Y = ((alt4 >> 8) & 0xFF) - 128;

        int sX1 = bX >> 1;
        int sY1 = bY >> 1;
        int sX2 = 128 - sX1;
        int sY2 = sY1;
        int sX3 = sX1;
        int sY3 = 128 - sY1;
        int sX4 = 128 - sX1;
        int sY4 = 128 - sY1;
        alt1 = (grad1X * sX1 + grad1Y * sY1) + 16384 + ((alt1 & 0xFF0000) >> 9);
        alt2 = (grad2X * sX2 + grad2Y * sY2) + 16384 + ((alt2 & 0xFF0000) >> 9);
        alt3 = (grad3X * sX3 + grad3Y * sY3) + 16384 + ((alt3 & 0xFF0000) >> 9);
        alt4 = (grad4X * sX4 + grad4Y * sY4) + 16384 + ((alt4 & 0xFF0000) >> 9);

        int bX2 = (bX * bX) >> 8;
        int bX3 = (bX2 * bX) >> 8;
        int _3bX2 = 3 * bX2;
        int _2bX3 = 2 * bX3;
        int alt12 = alt1 - (((_3bX2 - _2bX3) * (alt1 - alt2)) >> 8);
        int alt34 = alt3 - (((_3bX2 - _2bX3) * (alt3 - alt4)) >> 8);

        int bY2 = (bY * bY) >> 8;
        int bY3 = (bY2 * bY) >> 8;
        int _3bY2 = 3 * bY2;
        int _2bY3 = 2 * bY3;
        int val = alt12 - (((_3bY2 - _2bY3) * (alt12 - alt34)) >> 8);
        val *= 256;

        result += (val << octave1);
        octave1--;
        sx <<= 1;
        sy <<= 1;
    }
    float tmp = result >> (16 + nbOctave + 1);
    int oct = p5c_octave();
    if (oct == 1) { tmp = map(tmp, 29, 96, 0, 1); }
    else if (oct == 2) { tmp = map(tmp, 47, 143, 0, 1); }
    else if (oct == 3) { tmp = map(tmp, 56, 168, 0, 1); }
    else if (oct == 4) { tmp = map(tmp, 60, 178, 0, 1); }
    else if (oct == 5) { tmp = map(tmp, 63, 184, 0, 1); }
    else if (oct == 6) { tmp = map(tmp, 65, 186, 0, 1); }
    else if (oct == 7) { tmp = map(tmp, -128, 127, 0, 1); }
    return tmp;
}

inline float noise(double x) {
    return noiseCalc(x, 0, p5c_octave());
}

inline float noise(double x, double y) {
    return noiseCalc(x, y, p5c_octave());
}

inline float noise(double x, double y, double z) {
    return noiseCalc(x, y, p5c_octave()) * noiseCalc(z, 0, p5c_octave());
}

#endif // P5C_MATH_H
