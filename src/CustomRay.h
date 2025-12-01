#pragma once

#include "raylib.h"
#include "raymath.h"

struct CustomRay {
    Vector3 origin;
    Vector3 direction;
    
    CustomRay(Vector3 o, Vector3 d) : origin(o), direction(Vector3Normalize(d)) {}
    
    Vector3 pointAt(float t) const {
        return Vector3Add(origin, Vector3Scale(direction, t));
    }
};
