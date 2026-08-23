#pragma once

#include "Vec4.h"
#include <iomanip>
#include "ModelLoader.h"
#include "Polygon3D.h"


class Mat4x4 {


public:

    float** elem;

    Mat4x4() {
        elem = new float * [4];
        for (int i{}; i < 4; i++) {
            elem[i] = new float[4];
            for (int j{}; j < 4; j++) {
                elem[i][j] = 0;
            }
        }
    }

    Mat4x4(float** data) {
        elem = new float* [4];
        for (int i{}; i < 4; i++) {
            elem[i] = new float[4];
            for (int j{}; j < 4; j++) {
                elem[i][j] = data[i][j];
            }
        }
    }
    Mat4x4(float data[4][4]) {
        elem = new float* [4];
        for (int i{}; i < 4; i++) {
            elem[i] = new float[4];
            for (int j{}; j < 4; j++) {
                elem[i][j] = data[i][j];
            }
        }
    }
    Mat4x4(const Mat4x4& other) {
        elem = new float* [4];
        for (int i{}; i < 4; i++) {
            elem[i] = new float[4];
            for (int j{}; j < 4; j++) {
                elem[i][j] = other.elem[i][j];
            }
        }
    }

    ~Mat4x4() {
        for (int i{}; i < 4; i++) {
            delete[] elem[i];
        }
        delete[] elem;
    }

    friend bool operator == (const Mat4x4& a, const Mat4x4& b) {
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                if (a.elem[i][j] != b.elem[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }
    friend bool operator != (const Mat4x4& a, const Mat4x4& b) {
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                if (a.elem[i][j] != b.elem[i][j]) {
                    return true;
                }
            }
        }
        return false;
    }

    Mat4x4& operator = (const Mat4x4& obj) {
        if (*this == obj) {
            return *this;
        }
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                elem[i][j] = obj.elem[i][j];
            }
        }
    }

    friend Mat4x4 operator * (const Mat4x4& a, const int& k) {
        Mat4x4 m;
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                m.elem[i][j] = a.elem[i][j] * k;
            }
        }
        return m;
    }

    friend Mat4x4 operator * (const int& k, const Mat4x4& a) {
        return a * k;
    }

    friend Mat4x4 operator / (const Mat4x4& a, const int& k) {
        Mat4x4 m;
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                m.elem[i][j] = a.elem[i][j] / k;
            }
        }
        return m;
    }

    friend Mat4x4 operator + (const Mat4x4& a, const Mat4x4& b) {
        Mat4x4 m;
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                m.elem[i][j] = a.elem[i][j] + b.elem[i][j];
            }
        }
        return m;
    }

    friend Mat4x4 operator - (const Mat4x4& a, const Mat4x4& b) {
        Mat4x4 m;
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                m.elem[i][j] = a.elem[i][j] - b.elem[i][j];
            }
        }
        return m;
    }

    friend Mat4x4 operator * (const Mat4x4& a, const Mat4x4& b) {
        Mat4x4 m;

        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                for (int k{}; k < 4; k++) {
                    m.elem[j][i] += a.elem[j][k] * b.elem[k][i];
                }
            }
        }
        return m;
    }

    friend Vec4 operator * (const Mat4x4& a, const Vec4& v) {
        Vec4 rV{};

        *rV.x = *v.x * a.elem[0][0] + *v.y * a.elem[0][1] + *v.z * a.elem[0][2] + *v.w * a.elem[0][3];
        *rV.y = *v.x * a.elem[1][0] + *v.y * a.elem[1][1] + *v.z * a.elem[1][2] + *v.w * a.elem[1][3];
        *rV.z = *v.x * a.elem[2][0] + *v.y * a.elem[2][1] + *v.z * a.elem[2][2] + *v.w * a.elem[2][3];
        *rV.w = *v.x * a.elem[3][0] + *v.y * a.elem[3][1] + *v.z * a.elem[3][2] + *v.w * a.elem[3][3];

        return rV;
    }

    Mat4x4 transpose() {
        Mat4x4 m;

        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                m.elem[j][i] = elem[i][j];
            }
        }
        return m;
    }

    friend std::istream& operator >> (std::istream& stream, Mat4x4& obj) {
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                stream >> obj.elem[i][j];
            }
        }
        return stream;
    }


    friend std::ostream& operator<<(std::ostream& stream, Mat4x4& mat) {
        stream << "+----------+----------+----------+----------+" << std::endl; // Верхняя граница
        for (int i = 0; i < 4; ++i) {
            stream << "|"; // Левая граница
            for (int j = 0; j < 4; ++j) {
                stream << std::setw(9) << mat.elem[i][j] << " |"; // Форматированный вывод
            }
            stream << std::endl;
            stream << "+----------+----------+----------+----------+" << std::endl; // Граница между строками
        }
        return stream;
    }

    friend std::ifstream& operator >> (std::ifstream& stream, Mat4x4& obj) {
        for (int i{}; i < 4; i++) {
            for (int j{}; j < 4; j++) {
                stream >> obj.elem[i][j];
            }
        }
        return stream;
    }

    friend std::ofstream& operator<<(std::ofstream& stream, Mat4x4& mat) {
        stream << "+----------+----------+----------+----------+" << std::endl; // Верхняя граница
        for (int i = 0; i < 4; ++i) {
            stream << "|"; // Левая граница
            for (int j = 0; j < 4; ++j) {
                stream << std::setw(9) << mat.elem[i][j] << " |"; // Форматированный вывод
            }
            stream << std::endl;
            stream << "+----------+----------+----------+----------+" << std::endl; // Граница между строками
        }
        return stream;
    }

};


Mat4x4 getProectionMatrix(float angleCameraRotateX = 0.f, float angleCameraRotateY = 0.f, float angleCameraRotateZ = 0.f) {
    float arr[4][4] = {
      {(ASPECT_RATIO * 1) / (tanf((FOV)/ 2 / 180 * PI)), 0, 0, 0} ,
      {0, (ASPECT_RATIO * 1) / (tanf((FOV)/ 2 / 180 * PI)), 0, 0} ,
      {0, 0, zFar / (zFar - zNear), 1} ,
      {0, 0, (-zFar * zNear ) / (zFar - zNear), 0}
    };

    return Mat4x4(arr);
}

Mat4x4 getRotateXMatrix(float angle = 0.f) {
    float arr[4][4] = {
        {1, 0, 0, 0},
        {0, cosf(angle / 180 * PI), sinf(angle / 180 * PI), 0},
        {0, -sinf(angle / 180 * PI), cosf(angle / 180 * PI), 0},
        {0, 0, 0, 1}
    };

    return Mat4x4(arr);
}

Mat4x4 getRotateYMatrix(float angle = 0.f) {
    float arr[4][4] = {
        {cosf(angle / 180 * PI), 0, -sinf(angle / 180 * PI), 0},
        {0, 1, 0, 0},
        {sinf(angle / 180 * PI), 0, cosf(angle / 180 * PI), 0},
        {0, 0, 0, 1}
    };
    return Mat4x4(arr);
}

Mat4x4 getRotateZMatrix(float angle = 0.f) {
    float arr[4][4] = {
        {cosf(angle / 180 * PI), sinf(angle / 180 * PI), 0, 0},
        {-sinf(angle / 180 * PI), cosf(angle / 180 * PI), 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };
    return Mat4x4(arr);
}
void sizeScale(const float scale = 1.f, const Model3D& model = Model3D()) {
    for (int i{}; i < model.size; ++i) {
        //std::cout << model.polygons[i] << std::endl;
        model.polygons[i] = Polygon(*model.polygons[i].a / scale, *model.polygons[i].b / scale, *model.polygons[i].c / scale);
        //std::cout << model.polygons[i] << std::endl;
    }
}