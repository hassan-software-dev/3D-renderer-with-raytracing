#pragma once
#include "raylib.h"
#include "raymath.h"
#include "CustomRay.h"
#include "HitRecord.h"
#include <cmath>

enum MaterialType {
    LAMBERTIAN,
    METALLIC,
    TRANSPARENT
};

class RenderMaterial {
public:
    Color color;
    
    RenderMaterial(Color c) : color(c) {}
    virtual ~RenderMaterial() = default;
    
    virtual bool scatter(const CustomRay& rayIn, const HitRecord& rec, Color& attenuation, CustomRay& scattered) const = 0;
    virtual Color getColor() const { return color; }
    virtual MaterialType getType() const = 0;
};


