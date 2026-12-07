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

class Camera {
    private:
        double angleX;
        double angleY;
        double distanceZ;

    public:
        Camera();
        void Rotate(double dx, double dy);
        void Zoom(double amount);
        double GetAngleX() const;
        double GetAngleY() const;
        double GetDistance() const;
};

class Shape3D {
    protected:
        std::vector<Vertex3D> vertices;
        std::vector<Edge> edges;
        std::vector<Face> faces;

    public:
        virtual ~Shape3D() = default;
        void Draw(HDC hdc, int centerX, int centerY, const Camera& camera) const;
    };

class Pyramid : public Shape3D {
    public:
        Pyramid();
};

class Cube : public Shape3D {
    public:
        Cube();
};
