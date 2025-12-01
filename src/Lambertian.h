#pragma once
#include "RenderMaterial.h"


class Lambertian : public RenderMaterial {
public:
    Lambertian(Color c) : RenderMaterial(c) {}
    
    bool scatter(const CustomRay& rayIn, const HitRecord& rec, Color& attenuation, CustomRay& scattered) const override {
        Vector3 scatterDirection = Vector3Add(rec.normal, randomUnitVector());
        
        if (isNearZero(scatterDirection)) {
            scatterDirection = rec.normal;
        }
        
        scattered = CustomRay(rec.point, scatterDirection);
        attenuation = color;
        return true;
    }
    
    Color getColor() const override { return color; }
    MaterialType getType() const override {
        return MaterialType::LAMBERTIAN;
    }
    
private:
    static Vector3 randomUnitVector() {
        float a = GetRandomValue(0, 360) * DEG2RAD;
        float z = GetRandomValue(-100, 100) / 100.0f;
        float r = sqrtf(1 - z * z);
        return {r * cosf(a), r * sinf(a), z};
    }
    
    static bool isNearZero(Vector3 v) {
        const float s = 1e-8f;
        return (fabsf(v.x) < s) && (fabsf(v.y) < s) && (fabsf(v.z) < s);
    }
};
