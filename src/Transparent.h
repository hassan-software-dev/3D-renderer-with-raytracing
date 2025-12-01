#pragma once
#include "RenderMaterial.h"

class Transparent : public RenderMaterial {
    float refractionIndex;
    
public:
    Transparent(Color c, float ri = 1.5f) : RenderMaterial(c), refractionIndex(ri) {}
    
    bool scatter(const CustomRay& rayIn, const HitRecord& rec, Color& attenuation, CustomRay& scattered) const override {
        attenuation = color;
        
        // Window glass effect: mostly pass through straight, slight refraction at edges
        Vector3 unitDirection = Vector3Normalize(rayIn.direction);
        Vector3 normal = rec.normal;
        
        // Calculate viewing angle (for edge refraction)
        float cosTheta = fabs(Vector3DotProduct(unitDirection, normal));
        
        // Very slight refraction based on viewing angle
        // Straight on = no distortion, edges = slight bend
        float refractionAmount = (1.0f - cosTheta) * 0.15f; // Subtle refraction
        
        Vector3 perpendicular = Vector3Normalize(Vector3CrossProduct(unitDirection, normal));
        Vector3 deflection = Vector3Scale(perpendicular, refractionAmount);
        
        Vector3 direction = Vector3Add(unitDirection, deflection);
        direction = Vector3Normalize(direction);
        
        scattered = CustomRay(rec.point, direction);
        return true;
    }
    
    Color getColor() const override {
        return Color{
            static_cast<unsigned char>(color.r * 0.1f),
            static_cast<unsigned char>(color.g * 0.1f),
            static_cast<unsigned char>(color.b * 0.1f),
            static_cast<unsigned char>(50)
        };
    }
    
    MaterialType getType() const override {
        return MaterialType::TRANSPARENT;
    }
};
