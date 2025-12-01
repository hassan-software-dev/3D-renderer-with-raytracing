#pragma once

#include "raylib.h"

class Light {
    Vector3 position;
    Color color;
    float intensity;
    
public:
    Light(Vector3 pos, Color c, float i = 1.0f) 
        : position(pos), color(c), intensity(i) {}
    
    Vector3 getPosition() const { return position; }
    Color getColor() const { return color; }
    float getIntensity() const { return intensity; }
    
    void draw() const {
        DrawSphere(position, 0.3f, color);
        DrawSphereWires(position, 0.3f, 8, 8, WHITE);
    }
};

