#define NOMINMAX
#include "shapes.h"
#include <algorithm>
#include <cmath>

void Shape3D::Draw(HDC hdc, int centerX, int centerY, const Camera& camera) const {
    struct ProjectedFace {
        POINT points[3];
        double averageZ;
        COLORREF color;
    };

    const double angleX = camera.GetAngleX();
    const double angleY = camera.GetAngleY();
    const double distanceZ = camera.GetDistance();
    const double cosX = std::cos(angleX), sinX = std::sin(angleX);
    const double cosY = std::cos(angleY), sinY = std::sin(angleY);

    std::vector<POINT> projected(vertices.size());
    std::vector<double> transformedZ(vertices.size());
    std::vector<Vertex3D> transformed(vertices.size());

    for (size_t i = 0; i < vertices.size(); i++) {
        const Vertex3D& vertex = vertices[i];
        const double x1 = vertex.x * cosY + vertex.z * sinY;
        const double z1 = -vertex.x * sinY + vertex.z * cosY;
        const double y2 = vertex.y * cosX - z1 * sinX;
        const double z2 = vertex.y * sinX + z1 * cosX;
        const double cameraZ = std::max(1.0, z2 + distanceZ);

        transformedZ[i] = z2;
        transformed[i] = {x1, y2, z2};
        projected[i].x = centerX + static_cast<LONG>(x1 * 400.0 / cameraZ);
        projected[i].y = centerY - static_cast<LONG>(y2 * 400.0 / cameraZ);
    }

    if (!faces.empty()) {
        std::vector<ProjectedFace> orderedFaces;
        orderedFaces.reserve(faces.size());

        for (const Face& face : faces) {
            const Vertex3D& a = transformed[face.v[0]];
            const Vertex3D& b = transformed[face.v[1]];
            const Vertex3D& c = transformed[face.v[2]];
            
            const double abX = b.x - a.x, abY = b.y - a.y, abZ = b.z - a.z;
            const double acX = c.x - a.x, acY = c.y - a.y, acZ = c.z - a.z;
            
            double nx = abY * acZ - abZ * acY;
            double ny = abZ * acX - abX * acZ;
            double nz = abX * acY - abY * acX;
            
            const double centerX3D = (a.x + b.x + c.x) / 3.0;
            const double centerY3D = (a.y + b.y + c.y) / 3.0;
            const double centerZ3D = (a.z + b.z + c.z) / 3.0;

            if (nx * centerX3D + ny * centerY3D + nz * centerZ3D < 0.0) {
                nx = -nx; ny = -ny; nz = -nz;
            }

            const double toCameraX = -centerX3D;
            const double toCameraY = -centerY3D;
            const double toCameraZ = -distanceZ - centerZ3D;
            if (!doubleSided && nx * toCameraX + ny * toCameraY + nz * toCameraZ <= 0.0) continue;

            ProjectedFace item{};
            item.color = face.color;
            for (int i = 0; i < 3; i++) {
                item.points[i] = projected[face.v[i]];
                item.averageZ += transformedZ[face.v[i]] / 3.0;
            }
            orderedFaces.push_back(item);
        }

        std::sort(orderedFaces.begin(), orderedFaces.end(),
            [](const ProjectedFace& a, const ProjectedFace& b) {
                return a.averageZ > b.averageZ;
            });

        for (const ProjectedFace& face : orderedFaces) {
            HBRUSH brush = CreateSolidBrush(face.color);
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(25, 35, 48));
            
            HGDIOBJ oldBrush = SelectObject(hdc, brush);
            HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(NULL_PEN));
            
            Polygon(hdc, face.points, 3);
            
            SelectObject(hdc, oldBrush);
            SelectObject(hdc, oldPen);
            DeleteObject(brush);
            DeleteObject(pen);
        }
    }
    
    return;
}

Floor::Floor() {
    const double halfSize = 350.0;
    const double floorY = -175.0;
    doubleSided = true;

    vertices = {
        {-halfSize, floorY, -halfSize},
        { halfSize, floorY, -halfSize},
        { halfSize, floorY,  halfSize},
        {-halfSize, floorY,  halfSize}
    };
    faces = {
        {{0, 1, 2}, RGB(215, 222, 232)},
        {{0, 2, 3}, RGB(215, 222, 232)}
    };
}

Pyramid::Pyramid() {
    vertices = {
        {-80, -80, 80}, {80, -80, 80}, {80, -80, -80},
        {-80, -80, -80}, {0, 120, 0}
    };
    faces = {
        {{0,1,4}, RGB(0,120,215)}, {{1,2,4}, RGB(0,90,180)},
        {{2,3,4}, RGB(0,60,150)}, {{3,0,4}, RGB(0,100,190)},
        {{0,1,2}, RGB(120,120,120)}, {{0,2,3}, RGB(145,145,145)}
    };
}

Cube::Cube() {
    vertices = {
        {-100,-100,-100}, {100,-100,-100}, {100,100,-100}, {-100,100,-100},
        {-100,-100,100}, {100,-100,100}, {100,100,100}, {-100,100,100}
    };
    faces = {
        {{0,1,2}, RGB(220,80,75)}, {{0,2,3}, RGB(220,80,75)},
        {{4,6,5}, RGB(235,145,55)}, {{4,7,6}, RGB(235,145,55)},
        {{0,4,5}, RGB(75,155,215)}, {{0,5,1}, RGB(75,155,215)},
        {{3,2,6}, RGB(85,180,115)}, {{3,6,7}, RGB(85,180,115)},
        {{0,3,7}, RGB(165,115,205)}, {{0,7,4}, RGB(165,115,205)},
        {{1,5,6}, RGB(225,105,165)}, {{1,6,2}, RGB(225,105,165)}
    };
}

Octahedron::Octahedron() {
    vertices = {
        {0, 100, 0}, {0, -100, 0},
        {100, 0, 0}, {-100, 0, 0},
        {0, 0, 100}, {0, 0, -100}
    };
    faces = {
        {{0, 2, 4}, RGB(235, 90, 80)},
        {{0, 4, 3}, RGB(245, 155, 65)},
        {{0, 3, 5}, RGB(90, 175, 115)},
        {{0, 5, 2}, RGB(75, 150, 220)},
        {{1, 4, 2}, RGB(170, 115, 205)},
        {{1, 3, 4}, RGB(225, 105, 165)},
        {{1, 5, 3}, RGB(70, 175, 185)},
        {{1, 2, 5}, RGB(225, 190, 75)}
    };
}

Sphere::Sphere() {
    const int latitudeBands = 16;
    const int longitudeSegments = 32;
    const double radius = 100.0;
    const double pi = 3.14159265358979323846;

    vertices.push_back({0.0, radius, 0.0});
    
    for (int band = 1; band < latitudeBands; band++) {
        const double phi = pi * band / latitudeBands;
        for (int segment = 0; segment < longitudeSegments; segment++) {
            const double theta = 2.0 * pi * segment / longitudeSegments;
            vertices.push_back({
                radius * std::sin(phi) * std::cos(theta),
                radius * std::cos(phi),
                radius * std::sin(phi) * std::sin(theta)
            });
        }
    }
    
    const int bottomIndex = static_cast<int>(vertices.size());
    vertices.push_back({0.0, -radius, 0.0}); 

    const COLORREF colors[16] = {
        RGB(230, 45, 55),   RGB(245, 115, 35),
        RGB(255, 205, 35),  RGB(155, 210, 45),
        RGB(45, 175, 80),   RGB(20, 155, 135),
        RGB(30, 190, 205),  RGB(40, 135, 225),
        RGB(45, 80, 200),   RGB(105, 70, 205),
        RGB(155, 65, 195),  RGB(205, 55, 165),
        RGB(245, 90, 135),  RGB(250, 155, 65),
        RGB(110, 185, 70),  RGB(65, 165, 220)
    };

    const int firstRing = 1;
    for (int segment = 0; segment < longitudeSegments; segment++) {
        const int next = (segment + 1) % longitudeSegments;
        faces.push_back({{0, firstRing + segment, firstRing + next}, colors[0]});
    }

    for (int band = 0; band < latitudeBands - 2; band++) {
        const int upper = firstRing + band * longitudeSegments;
        const int lower = upper + longitudeSegments;
        for (int segment = 0; segment < longitudeSegments; segment++) {
            const int next = (segment + 1) % longitudeSegments;
            const int a = upper + segment;
            const int b = upper + next;
            const int c = lower + next;
            const int d = lower + segment;
            const COLORREF color = colors[(segment + band) % 16];
            faces.push_back({{a, d, c}, color});
            faces.push_back({{a, c, b}, color});
        }
    }

    const int lastRing = firstRing + (latitudeBands - 2) * longitudeSegments;
    for (int segment = 0; segment < longitudeSegments; segment++) {
        const int next = (segment + 1) % longitudeSegments;
        faces.push_back({{bottomIndex, lastRing + next, lastRing + segment}, colors[0]});
    }
}


