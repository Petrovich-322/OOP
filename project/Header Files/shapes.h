#pragma once

#include <windows.h>
#include <vector>
#include "camera.h"

struct Vertex3D {
    double x, y, z;
};

struct Edge {
    int p1, p2;
};

struct Face {
    int v[3];
    COLORREF color;
};

class Shape3D {
    protected:
        std::vector<Vertex3D> vertices;
        std::vector<Edge> edges;
        std::vector<Face> faces;
        bool doubleSided = false;

    public:
        virtual ~Shape3D() = default;
        void Draw(HDC hdc, int centerX, int centerY, const Camera& camera) const;
    };

class Floor : public Shape3D {
    public:
        Floor();
};

class Pyramid : public Shape3D {
    public:
        Pyramid();
};

class Cube : public Shape3D {
    public:
        Cube();
};

class Octahedron : public Shape3D {
    public:
        Octahedron();
};


class Sphere : public Shape3D {
    public:
        Sphere();
};

