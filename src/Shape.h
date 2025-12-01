#pragma once

#include "raylib.h"
#include "raymath.h"
#include "CustomRay.h"
#include "HitRecord.h"
#include "RenderMaterial.h"
#include <cmath>

using namespace std;

class Shape {
protected:
    Vector3 position;
    RenderMaterial* material;
    bool isSelected;
    
public:
    Shape(Vector3 pos, RenderMaterial* mat) 
        : position(pos), material(mat), isSelected(false) {}
    
    virtual ~Shape() {
        delete material;
    }
    
    virtual bool hit(const CustomRay& ray, float tMin, float tMax, HitRecord& rec) const = 0;
    virtual void draw() const = 0;
    virtual BoundingBox getBounds() const = 0;
    
    void setSelected(bool selected) { isSelected = selected; }
    bool getSelected() const { return isSelected; }
    Vector3 getPosition() const { return position; }
    RenderMaterial* getMaterial() const { return material; }
};

