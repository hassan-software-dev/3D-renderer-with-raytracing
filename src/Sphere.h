#pragma once
#include "Shape.h"

using namespace std;
class Sphere : public Shape {
    float radius;
    
public:
    Sphere(Vector3 center, float r, RenderMaterial* mat)
        : Shape(center, mat), radius(r) {}
    
    bool hit(const CustomRay& ray, float tMin, float tMax, HitRecord& rec) const override {
        Vector3 oc = Vector3Subtract(ray.origin, position);
        float a = Vector3LengthSqr(ray.direction);
        float halfB = Vector3DotProduct(oc, ray.direction);
        float c = Vector3LengthSqr(oc) - radius * radius;
        float discriminant = halfB * halfB - a * c;
        
        if (discriminant < 0) return false;
        
        float sqrtd = sqrtf(discriminant);
        float root = (-halfB - sqrtd) / a;
        
        if (root < tMin || tMax < root) {
            root = (-halfB + sqrtd) / a;
            if (root < tMin || tMax < root)
                return false;
        }
        
        rec.t = root;
        rec.point = ray.pointAt(rec.t);
        Vector3 outwardNormal = Vector3Scale(Vector3Subtract(rec.point, position), 1.0f / radius);
        rec.setFaceNormal(ray, outwardNormal);
        rec.material = material;
        
        return true;
    }
    
    void draw() const override {
        Color drawColor = material->getColor();
        if (isSelected) {
            DrawSphereWires(position, radius, 16, 16, YELLOW);
        }
        DrawSphere(position, radius, drawColor);
    }
    
    BoundingBox getBounds() const override {
        Vector3 min = {position.x - radius, position.y - radius, position.z - radius};
        Vector3 max = {position.x + radius, position.y + radius, position.z + radius};
        return {min, max};
    }
};