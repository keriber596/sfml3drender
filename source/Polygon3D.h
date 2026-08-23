#pragma once
#include "Vec4.h"
#include <iostream>

struct Polygon {
    Vec4* a, * b, * c;

    Polygon(Vec4 _a, Vec4 _b, Vec4 _c) {
        a = new Vec4(_a);
        b = new Vec4(_b);
        c = new Vec4(_c);
    }
    Polygon(Vec4* _a, Vec4* _b, Vec4* _c) {
        a = new Vec4(*_a);
        b = new Vec4(*_b);
        c = new Vec4(*_c);
    }
    Polygon() :a(nullptr), b(nullptr), c(nullptr) {};

    Polygon(const Polygon& oth) {
        a = new Vec4(*oth.a);
        b = new Vec4(*oth.b);
        c = new Vec4(*oth.c);
    }

    ~Polygon() {
        delete a;
        delete b;
        delete c;

    }
    friend bool operator == (const Polygon& a, const Polygon& b) {
        if (!a.a || !a.b || !a.c || !b.a || !b.b || !b.c) {
            return false;
        }
        return *a.a == *b.a && *a.b == *b.b && *a.c == *b.c;
    }

    Polygon& operator = (const Polygon& oth) {
        if (*this == oth) {
            return *this;
        }
        delete a, b, c;
        a = new Vec4(*oth.a);
        b = new Vec4(*oth.b);
        c = new Vec4(*oth.c);
        return *this;
    }

    friend std::ostream& operator << (std::ostream& stream, Polygon& obj) {
        stream << *obj.a << " " << *obj.b << " " << *obj.c;
        return stream;
    }
};

