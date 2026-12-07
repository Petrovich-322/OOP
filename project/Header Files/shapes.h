#pragma once

#include <windows.h>
#include <vector>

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

struct ProjectedFace {
    POINT points[3];
    double averageZ;
    COLORREF color;
};

class Shape3D {
    protected:
        std::vector<Vertex3D> vertices;
        std::vector<Edge> edges;
        std::vector<Face> faces;
        
        double angleX;
        double angleY;
        double distanceZ;

    public:
        explicit Shape3D(double startZ = 500.0);
        virtual ~Shape3D() = default;

        void Rotate(double dx, double dy);
        void Zoom(double amount);
        void Draw(HDC hdc, int centerX, int centerY) const;
};

class Pyramid : public Shape3D {
    public:
        Pyramid();
    };

class Cube : public Shape3D {
    public:
        Cube();
};



