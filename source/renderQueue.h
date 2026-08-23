#pragma once
#include <algorithm>
#include "Polygon3d.h"
#include "Vec4.h"
#include "ModelLoader.h"

class RPNode {
public:
	Polygon polygon;
	RPNode* next;
};
class RenderQueue {
public:
	RPNode* head;
	RPNode* back;

	RenderQueue() {
		head = nullptr;
		back = nullptr;
	}
	
};


bool isVisible(Vec4** v) {
	Vec4 first = *v[1] - *v[0], second = *v[1] - *v[2];
	Vec4 normale = vectorMultiply(first, second);
	Vec4 null_angle(0, 0, 1);
	float res =  angleBetween(normale, null_angle);
	if (res >= 0 && res <=1) {
		return true;
	}
	return false;
}

Vec4* maxVertex(Polygon& polygon) {
	if (polygon.a->z >= polygon.b->z && polygon.a->z >= polygon.c->z) {
		return polygon.a;
	}
	if (polygon.b->z >= polygon.c->z) {
		return polygon.b;
	}
	return polygon.c;
}

int partition(Model3D& model, int low, int high) {
	float pivot = *maxVertex(model.polygons[high])->z;
	int i = (low - 1);
	for (int j = low; j < high-1; j++) {
		if (*maxVertex(model.polygons[j])->z <= pivot) {
			i++;
			std::swap(model.polygons[i], model.polygons[j]);
		}
	}
	std::swap(model.polygons[i+1], model.polygons[high]);
	return i + 1;
}

void quickSort(Model3D& model, int low, int high) {
	if (low < high) {
		int pi = partition(model, low, high);
		quickSort(model, low, pi - 1);
		quickSort(model, pi + 1, high);
	}
}
