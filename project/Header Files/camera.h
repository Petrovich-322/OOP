#pragma once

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
        bool IsAbove(double planeY) const;
};
