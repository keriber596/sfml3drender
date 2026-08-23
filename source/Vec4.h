#pragma once
#include "StartUp.h"
#include <cmath>
#include <iostream>
#include <fstream>

class Vec4 {
public:
    float* x;
    float* y;
    float* z;
    float* w;

    Vec4() : x(new float(0)), y(new float(0)), z(new float(0)), w(new float(1)) {};
    Vec4(float _x, float _y, float _z) {
        x = new float(_x);
        y = new float(_y);
        z = new float(_z);
        w = new float(1);
    }

    Vec4(const Vec4& other) {
        x = new float(*other.x);
        y = new float(*other.y);
        z = new float(*other.z);
        w = new float(1);
    }

    ~Vec4() {
        delete x;
        delete y;
        delete z;
        delete w;
    }

    float length() {
        return sqrt((*x) * (*x) + (*y) * (*y) + (*z) * (*z));
    }

    bool operator == (const Vec4& b) {
        if (!this) {
            return false;
        }
        return (*x == *b.x && *y == *b.y && *z == *b.z && *w == *b.w);
    }


    Vec4& operator = (const Vec4& obj) {
        if (*this == obj) {
            return *this;
        }
        *x = float(*obj.x);
        *y = float(*obj.y);
        *z = float(*obj.z);
        *w = float(*obj.w);
        return *this;
    }

    friend Vec4 operator + (const Vec4& a, const Vec4& b) {
        return Vec4((*a.x) + (*b.x), (*a.y) + (*b.y), (*a.z) + (*b.z));
    }

    friend Vec4 operator - (const Vec4& a, const Vec4& b) {
        return Vec4((*a.x) - (*b.x), (*a.y) - (*b.y), (*a.z) - (*b.z));
    }

    friend Vec4 operator * (const Vec4& a, const int& k) {
        return Vec4(*a.x * k, *a.y * k, *a.z * k);
    }

    friend Vec4 operator * (const int& k, const Vec4& a) {
        return a * k;
    }

    friend Vec4 operator / (const Vec4& a, const int& k) {
        return Vec4(*a.x / k, *a.y / k, *a.z / k);
    }

    friend Vec4 operator / (const int& k, const Vec4& a) {
        return a / k;
    }

    friend Vec4 operator * (const Vec4& a, const float& k) {
        return Vec4(*a.x * k, *a.y * k, *a.z * k);
    }

    friend Vec4 operator * (const float& k, const Vec4& a) {
        return a * k;
    }

    friend Vec4 operator / (const Vec4& a, const float& k) {
        return Vec4(*a.x / k, *a.y / k, *a.z / k);
    }

    friend float scalarMultiply(Vec4& a, Vec4& b) {
        return *a.x * *b.x + *a.y * *b.y + *a.z * *b.z;
    }

    friend float angleBetween(Vec4 a, Vec4 b) {
        return scalarMultiply(a, b) / (a.length() * b.length());
    }

    friend Vec4 vectorMultiply(Vec4& a, Vec4& b) {
        return Vec4(*a.y * *b.z - *b.y * *a.z, *a.x * *b.z - *b.x * *a.z, *a.x * *b.y - *b.x * *a.y);
    }

    friend std::istream& operator >> (std::istream& stream, Vec4& obj) {
        float _x, _y, _z;
        stream >> _x >> _y >> _z;
        obj.x = &_x;
        obj.y = &_y;
        obj.z = &_z;
        return stream;
    }
    friend std::ostream& operator << (std::ostream& stream, Vec4& obj) {
        std::cout << "(" << *obj.x << ", " << *obj.y << ", " << *obj.z << ", " << *obj.w << ")";
        return stream;
    }

    friend std::ifstream& operator >> (std::ifstream& stream, Vec4& obj) {
        float _x, _y, _z;
        stream >> _x >> _y >> _z;
        obj.x = new float(_x);
        obj.y = new float(_y);
        obj.z = new float(_z);
        return stream;
    }
    friend std::ofstream& operator << (std::ofstream& stream, Vec4& obj) {
        std::cout << "(" << *obj.x << ", " << *obj.y << ", " << *obj.z << ", " << *obj.w << ")";
        return stream;
    }
};
