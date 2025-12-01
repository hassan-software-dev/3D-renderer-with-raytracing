#pragma once
#include "raylib.h"
#include "raymath.h"
#include "CustomRay.h"

class RenderMaterial;

class HitRecord {
    public:
    Vector3 point;
    Vector3 normal;
    float t;
    RenderMaterial* material;
    bool frontFace;
    
    void setFaceNormal(const CustomRay& ray, const Vector3& outwardNormal) {
        frontFace = Vector3DotProduct(ray.direction, outwardNormal) < 0;
        normal = frontFace ? outwardNormal : Vector3Negate(outwardNormal);
    }
};

