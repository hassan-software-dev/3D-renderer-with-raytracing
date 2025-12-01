#pragma once

#include "Shape.h"
using namespace std;

class Cube : public Shape {
    float size;
    
public:
    Cube(Vector3 center, float s, RenderMaterial* mat)
        : Shape(center, mat), size(s) {}
    
    bool hit(const CustomRay& ray, float tMin, float tMax, HitRecord& rec) const override {
        Vector3 min = {position.x - size/2, position.y - size/2, position.z - size/2};
        Vector3 max = {position.x + size/2, position.y + size/2, position.z + size/2};
        
        float t1 = (min.x - ray.origin.x) / ray.direction.x;
        float t2 = (max.x - ray.origin.x) / ray.direction.x;
        float t3 = (min.y - ray.origin.y) / ray.direction.y;
        float t4 = (max.y - ray.origin.y) / ray.direction.y;
        float t5 = (min.z - ray.origin.z) / ray.direction.z;
        float t6 = (max.z - ray.origin.z) / ray.direction.z;
        
        float tmin = fmaxf(fmaxf(fminf(t1, t2), fminf(t3, t4)), fminf(t5, t6));
        float tmax = fminf(fminf(fmaxf(t1, t2), fmaxf(t3, t4)), fmaxf(t5, t6));
        
        if (tmax < 0 || tmin > tmax || tmin < tMin || tmin > tMax) return false;
        
        rec.t = tmin;
        rec.point = ray.pointAt(rec.t);
        
        Vector3 normal = {0, 0, 0};
        float epsilon = 0.0001f;
        if (fabsf(rec.point.x - min.x) < epsilon) normal = {-1, 0, 0};
        else if (fabsf(rec.point.x - max.x) < epsilon) normal = {1, 0, 0};
        else if (fabsf(rec.point.y - min.y) < epsilon) normal = {0, -1, 0};
        else if (fabsf(rec.point.y - max.y) < epsilon) normal = {0, 1, 0};
        else if (fabsf(rec.point.z - min.z) < epsilon) normal = {0, 0, -1};
        else if (fabsf(rec.point.z - max.z) < epsilon) normal = {0, 0, 1};
        
        rec.setFaceNormal(ray, normal);
        rec.material = material;
        
        return true;
    }
    
    void draw() const override {
        Color drawColor = material->getColor();
        if (isSelected) {
            DrawCubeWires(position, size, size, size, YELLOW);
        }
        DrawCube(position, size, size, size, drawColor);
    }
    
    BoundingBox getBounds() const override {
        Vector3 min = {position.x - size/2, position.y - size/2, position.z - size/2};
        Vector3 max = {position.x + size/2, position.y + size/2, position.z + size/2};
        return {min, max};
    }
};
