#pragma once
#include <cmath>

struct Color3 { float r, g, b; };
struct Vector2 { float x, y; };

struct Vector3 {
    float x, y, z;

    Vector3 operator+(const Vector3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vector3 operator-(const Vector3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vector3 operator*(float s) const { return { x * s, y * s, z * s }; }

    float Length() const { return std::sqrt(x * x + y * y + z * z); }
    float Dist(const Vector3& o) const { return (*this - o).Length(); }
};

struct Matrix4 { float data[16]; };

struct Matrix3x3 {
    float r00, r01, r02;
    float r10, r11, r12;
    float r20, r21, r22;
};

inline bool InvertMatrix(const float m[16], float invOut[16]) {
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (det == 0) return false;
    det = 1.0f / det;
    for (int i = 0; i < 16; i++) invOut[i] = inv[i] * det;
    return true;
}

inline Vector3 Unproject(float winX, float winY, float winZ, float inv[16], int width, int height) {
    float ndcX = (2.0f * winX / width) - 1.0f;
    float ndcY = 1.0f - (2.0f * winY / height);
    float w = ndcX * inv[3] + ndcY * inv[7] + winZ * inv[11] + inv[15];
    Vector3 res;
    res.x = (ndcX * inv[0] + ndcY * inv[4] + winZ * inv[8] + inv[12]) / w;
    res.y = (ndcX * inv[1] + ndcY * inv[5] + winZ * inv[9] + inv[13]) / w;
    res.z = (ndcX * inv[2] + ndcY * inv[6] + winZ * inv[10] + inv[14]) / w;
    return res;
}

inline bool WorldToScreen(Vector3 pos, Vector2& screen, float& depth, Matrix4 matrix, int width, int height) {
    float w = pos.x * matrix.data[12] + pos.y * matrix.data[13] + pos.z * matrix.data[14] + matrix.data[15];
    if (w < 0.1f) return false;
    depth = w;
    float x = pos.x * matrix.data[0] + pos.y * matrix.data[1] + pos.z * matrix.data[2] + matrix.data[3];
    float y = pos.x * matrix.data[4] + pos.y * matrix.data[5] + pos.z * matrix.data[6] + matrix.data[7];
    float ndc_x = x / w;
    float ndc_y = y / w;
    screen.x = (width / 2.0f) * (1.0f + ndc_x);
    screen.y = (height / 2.0f) * (1.0f - ndc_y);
    return true;
}