#pragma once
#include "mat4x4.h"

class Point {
public:
    float* x;
    float* y;

    Point() : x(new float(0)), y(new float(0)) {};
    Point(float _x, float _y) {
        x = new float(_x);
        y = new float(_y);
    }

    Point(Vec4 v, float angleRotateX = 0.f, float angleRotateY = 0.f, float angleRotateZ = 0.f, float angleCameraRotateX = 0.f, float angleCameraRotateY = 0.f, float angleCameraRotateZ = 0.f) {
        float _x, _y;
        v = getRotateXMatrix(angleRotateX) * v;
        v = getRotateYMatrix(angleRotateY) * v;
        v = getRotateZMatrix(angleRotateZ) * v;
        v = getProectionMatrix() * v;
        _x = (*v.x + 1) * (WIDTH/2);
        _y = (*v.y + 1) * (HEIGHT/2);

        x = new float(_x);
        y = new float(_y);
    }

    Point(const Point& obj) {
        x = new float(*obj.x);
        y = new float(*obj.y);
    }

    ~Point() {
        delete x;
        delete y;
    }

    friend std::istream& operator >> (std::istream& stream, Point& obj) {
        float _x, _y;
        stream >> _x >> _y;
        obj.x = new float(_x);
        obj.y = new float(_y);
        return stream;
    }

    friend std::ostream& operator << (std::ostream& stream, Point& obj) {
        stream << "( " << *obj.x << ", " << *obj.y << " )";
        return stream;
    }

    friend std::ifstream& operator >> (std::ifstream& stream, Point& obj) {
        float _x, _y;
        stream >> _x >> _y;
        obj.x = new float(_x);
        obj.y = new float(_y);
        return stream;
    }

    friend std::ofstream& operator << (std::ofstream& stream, Point& obj) {
        stream << "( " << *obj.x << ", " << *obj.y << " )";
        return stream;
    }
    bool operator == (Point other) {
        return (*x == *other.x) && (*y == *other.y);
    }
    bool operator != (Point other) {
        return (*x != *other.x) || (*y != *other.y);
    }
    Point& operator = (Point other) {
        if (*this != other) {
            x = new float(*other.x);
            y = new float(*other.y);
        }
        return *this;
    }
};

class Triangle2d {
public:
    Point* a;
    Point* b;
    Point* c;

    Triangle2d(Point& _a, Point& _b, Point& _c) {
        a = new Point(_a);
        b = new Point(_b);
        c = new Point(_c);
    }

    Triangle2d(const Triangle2d& obj) {
        a = new Point(*obj.a);
        b = new Point(*obj.b);
        c = new Point(*obj.c);
    }
    ~Triangle2d() {
        delete a;
        delete b;
        delete c;
    }
};
