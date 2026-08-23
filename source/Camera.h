#pragma once
#include "Vec4.h"
#include "Mat4x4.h"


class Camera {
public:
	Vec4 position;
	Camera() : position(Vec4()) {};
	Camera(float x, float y, float z) {
		position = Vec4(x, y, z);
	}
};

Vec4 toCameraCoordinates(const Camera& camera, Vec4 vector) {
    return vector + camera.position;
}


Vec4** get3DCoordinates(Camera camera, Polygon& polygon, float angleRotateX = 0.f, float angleRotateY = 0.f,
    float angleRotateZ = 0.f, float x1 = 0.f, float y1 = 0.f, float z1 = 0.f) {
    Vec4** v = new Vec4 * [3];
    camera.position = getRotateXMatrix(x1) * camera.position;
    camera.position = getRotateYMatrix(y1) * camera.position;
    camera.position = getRotateZMatrix(z1) * camera.position;

    Mat4x4 MRX = getRotateXMatrix(angleRotateX);
    Mat4x4 MRY = getRotateYMatrix(angleRotateY);
    Mat4x4 MRZ = getRotateZMatrix(angleRotateZ);
    Mat4x4 MP = getProectionMatrix(x1, y1, z1);
    v[0] = new Vec4(*polygon.a);
    v[1] = new Vec4(*polygon.b);
    v[2] = new Vec4(*polygon.c);
    *v[0] = MRX * *v[0];
    *v[0] = MRY * *v[0];
    *v[0] = MRZ * *v[0];
    *v[0] = MP * *v[0];
    *v[0] = toCameraCoordinates(camera, *v[0]);

    *v[1] = MRX * *v[1];
    *v[1] = MRY * *v[1];
    *v[1] = MRZ * *v[1];
    *v[1] = MP * *v[1];
    *v[1] = toCameraCoordinates(camera, *v[1]);

    *v[2] = MRX * *v[2];
    *v[2] = MRY * *v[2];
    *v[2] = MRZ * *v[2];
    *v[2] = MP * *v[2];
    *v[2] = toCameraCoordinates(camera, *v[2]);
    return v;
}

float* get2DCoordinates(Vec4** v) {
    float* polygon2D = new float[6];
    float _x, _y, scaleToCenter;
    _x = ((*v[0]->x * (WIDTH / 2)) / *v[0]->z) + CAMERA_CENTER_X;
    _y = ((*v[0]->y * HEIGHT) / *v[0]->z) + CAMERA_CENTER_Y;

    polygon2D[0] = _x;
    polygon2D[1] = _y;

    _x = ((*v[1]->x * (WIDTH / 2)) / *v[1]->z) + CAMERA_CENTER_X;
    _y = ((*v[1]->y * HEIGHT) / *v[1]->z) + CAMERA_CENTER_Y;

    polygon2D[2] = _x;
    polygon2D[3] = _y;

    _x = ((*v[2]->x * (WIDTH / 2)) / *v[2]->z) + CAMERA_CENTER_X;
    _y = ((*v[2]->y * HEIGHT) / *v[2]->z) + CAMERA_CENTER_Y;


    polygon2D[4] = _x;
    polygon2D[5] = _y;
    return polygon2D;
}
