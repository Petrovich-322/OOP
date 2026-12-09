#define NOMINMAX
#include <algorithm>
#include <cmath>

#include "camera.h"

Camera::Camera() : angleX(0.3), angleY(0.3), distanceZ(500.0) {}

void Camera::Rotate(double dx, double dy) {
    angleX += dx;
    angleY += dy;
}

void Camera::Zoom(double amount) {
    distanceZ = std::max(220.0, std::min(1200.0, distanceZ + amount));
}

double Camera::GetAngleX() const { return angleX; }
double Camera::GetAngleY() const { return angleY; }
double Camera::GetDistance() const { return distanceZ; }

bool Camera::IsAbove(double planeY) const { 
    return -distanceZ * std::sin(angleX) > planeY; 
}