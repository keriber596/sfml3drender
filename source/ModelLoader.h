#pragma once
#include "Vec4.h"
#include "Polygon3D.h"
#include <fstream>
#include <vector>

class Model3D {
public:
    Polygon* polygons;
    int size;
    Model3D() {
        polygons = nullptr;
        size = 0;
    }
    Model3D(const Model3D& other) {
        polygons = other.polygons;
        size = other.size;
    }
    ~Model3D() {
        delete[] polygons;
    }

    ///////////////////////////////////////////////////////

    void loadObj(std::string filename) {

        std::vector <Polygon*> vPolygons;
        std::vector <Vec4*> vertexes;
        std::ifstream ifs(filename);
        bool flag = false;

        //skip the beginning of the file 
        while (!ifs.eof() && !flag) {
            char symbol;
            int cnt = 0;
            while (ifs.get(symbol)) {
                if (symbol == '\n') {
                    cnt = 0;
                    break;
                }
                if (cnt == 0 && symbol == 'v') {
                    flag = true;
                    break;
                }
                cnt++;
            }
        }
        //add vertex coords
        char symbol1, symbol2;
        float x, y, z;
        ifs >> x >> y >> z;
        ifs.get(symbol1);
        Vec4* newVec = new Vec4(x, y, z);
        vertexes.push_back(newVec);
        flag = false;
        while (!ifs.eof() && !flag) {
            float x, y, z;
            ifs.get(symbol1);
            ifs.get(symbol2);
            if (symbol2 != ' ' || symbol1 != 'v') {
                flag = true;
                break;
            }
            ifs >> x >> y >> z;
            ifs.get(symbol1);
            Vec4* newVec = new Vec4(x, y, z);
            vertexes.push_back(newVec);
        }
        flag = false;

        //skip the textures
        while (!ifs.eof() && !flag) {
            char symbol;
            int cnt = 0;
            while (ifs.get(symbol)) {
                if (symbol == '\n') {
                    cnt = 0;
                    break;
                }
                if (cnt == 0 && symbol == 'f') {
                    flag = true;
                    break;
                }
                cnt++;
            }
        }
        //tranform vertexes into polygons
        int x1, y1, z1;
        ifs >> x1 >> y1 >> z1;
        ifs.get(symbol1);
        Polygon* newPoly = new Polygon(*vertexes[x1 - 1], *vertexes[y1 - 1], *vertexes[z1 - 1]);
        vPolygons.push_back(newPoly);
        flag = false;
        while (!ifs.eof() && !flag) {
            int x1, y1, z1;
            ifs.get(symbol1);
            ifs.get(symbol2);
            if (symbol2 != ' ') {
                flag = true;
            }
            ifs >> x1 >> y1 >> z1;
            ifs.get(symbol1);
            Polygon* newPoly = new Polygon(*vertexes[x1 - 1], *vertexes[y1 - 1], *vertexes[z1 - 1]);
            vPolygons.push_back(newPoly);
        }

        polygons = new Polygon[vPolygons.size() - 1];
        size = vPolygons.size() - 1;
        for (int i{}; i < vPolygons.size() - 1; ++i) {
            polygons[i] = Polygon(*vPolygons[i]);
        }
    }

};
