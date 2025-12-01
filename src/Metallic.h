#pragma once

#include "RenderMaterial.h"
class Metallic : public RenderMaterial {
    float fuzz;
    
public:
    Metallic(Color c, float f = 0.0f) : RenderMaterial(c), fuzz(f < 1 ? f : 1) {}
    
    bool scatter(const CustomRay& rayIn, const HitRecord& rec, Color& attenuation, CustomRay& scattered) const override {
        Vector3 reflected = reflect(Vector3Normalize(rayIn.direction), rec.normal);
        
        // Add small fuzz for imperfect metal surface
        if (fuzz > 0.001f) {
            reflected = Vector3Add(reflected, Vector3Scale(randomUnitVector(), fuzz));
        }
        
        scattered = CustomRay(rec.point, Vector3Normalize(reflected));
        attenuation = color;
        return Vector3DotProduct(scattered.direction, rec.normal) > 0;
    }
    
    Color getColor() const override { return color; }
    MaterialType getType() const override {
        return MaterialType::METALLIC;
    }
    
private:
    static Vector3 reflect(Vector3 v, Vector3 n) {
        return Vector3Subtract(v, Vector3Scale(n, 2 * Vector3DotProduct(v, n)));
    }
    
    static Vector3 randomUnitVector() {
        float a = GetRandomValue(0, 360) * DEG2RAD;
        float z = GetRandomValue(-100, 100) / 100.0f;
        float r = sqrtf(1 - z * z);
        return {r * cosf(a), r * sinf(a), z};
    }
};