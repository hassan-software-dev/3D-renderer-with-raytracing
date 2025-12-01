#pragma once

#include "Shape.h"
#include "Light.h"
#include "CustomRay.h"
#include "Transparent.h"
#include "Metallic.h"
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

class Scene {
    vector<Shape*> objects;
    vector<Light*> lights;
    
public:
    ~Scene() {
        for (auto shape : objects) {
            delete shape;
        }
        for (auto light : lights) {
            delete light;
        }
    }
    
    void addShape(Shape* shape) {
        objects.push_back(shape);
    }
    
    void addLight(Light* light) {
        lights.push_back(light);
    }
    
    void removeSelected() {
        for (auto it = objects.begin(); it != objects.end(); ) {
            if ((*it)->getSelected()) {
                delete *it;
                it = objects.erase(it);
            } else {
                ++it;
            }
        }
    }
    
    void selectAt(CustomRay ray) {
        HitRecord rec;
        float closestSoFar = 1000.0f;
        Shape* hitShape = nullptr;
        
        for (auto shape : objects) {
            if (shape->hit(ray, 0.001f, closestSoFar, rec)) {
                closestSoFar = rec.t;
                hitShape = shape;
            }
        }
        
        for (auto shape : objects) {
            shape->setSelected(false);
        }
        
        if (hitShape) {
            hitShape->setSelected(true);
        }
    }
    
    bool hitAnything(const CustomRay& ray, float tMin, float tMax, HitRecord& rec) const {
        HitRecord tempRec;
        bool hitAnything = false;
        float closestSoFar = tMax;
        
        for (const auto shape : objects) {
            if (shape->hit(ray, tMin, closestSoFar, tempRec)) {
                hitAnything = true;
                closestSoFar = tempRec.t;
                rec = tempRec;
            }
        }
        
        return hitAnything;
    }
    
    Color rayColor(const CustomRay& ray, int depth, Vector3 cameraPos) const {
        if (depth <= 0) return BLACK;

        HitRecord rec;
        if (hitAnything(ray, 0.001f, 1000.0f, rec)) {
            CustomRay scattered(Vector3{0,0,0}, Vector3{0,0,0});
            Color attenuation;
            if (!rec.material->scatter(ray, rec, attenuation, scattered)) return BLACK;

            switch (rec.material->getType()) {
                case MaterialType::METALLIC:
                    return shadeMetallic(rec, scattered, attenuation, depth, cameraPos);
                case MaterialType::TRANSPARENT:
                    return shadeTransparent(rec, scattered, attenuation, depth, cameraPos);
                default:
                    return shadeLambertian(rec, scattered, attenuation, depth, cameraPos);
            }
        }

        Color lightHitColor;
        if (directLightHit(ray, lightHitColor)) return lightHitColor;
        return background(ray);
    }
    
    void draw() {
        // Draw opaque objects first
        for (Shape* shape : objects) {
            if (!isTransparent(shape)) {
                shape->draw();
            }
        }
        
        // Draw lights
        for (Light* light : lights) {
            light->draw();
        }
        
        // Draw transparent objects last with alpha blending
        BeginBlendMode(BLEND_ALPHA);
        for (Shape* shape : objects) {
            if (isTransparent(shape)) {
                shape->draw();
            }
        }
        EndBlendMode();
    }
    
private:
    bool isTransparent(Shape* shape) {
        return shape->getMaterial()->getType() == MaterialType::TRANSPARENT;
    }


    bool directLightHit(const CustomRay& ray, Color& outColor) const {
        for (const auto& light : lights) {
            Vector3 toLight = Vector3Subtract(light->getPosition(), ray.origin);
            Vector3 dirToLight = Vector3Normalize(toLight);
            float alignment = Vector3DotProduct(ray.direction, dirToLight);
            if (alignment > 0.999f) {
                float t = Vector3DotProduct(toLight, ray.direction);
                Vector3 closestPoint = Vector3Add(ray.origin, Vector3Scale(ray.direction, t));
                if (Vector3Distance(closestPoint, light->getPosition()) < 0.2f) {
                    Color lc = light->getColor();
                    float intensity = light->getIntensity();
                    outColor = Color{
                        (unsigned char)fminf(lc.r * intensity * 2.0f, 255),
                        (unsigned char)fminf(lc.g * intensity * 2.0f, 255),
                        (unsigned char)fminf(lc.b * intensity * 2.0f, 255),
                        255
                    };
                    return true;
                }
            }
        }
        return false;
    }

    Color background(const CustomRay& ray) const {
        Vector3 unitDir = Vector3Normalize(ray.direction);
        float t = 0.5f * (unitDir.y + 1.0f);
        return Color{
            (unsigned char)((1.0f - t) * 255 + t * 128),
            (unsigned char)((1.0f - t) * 255 + t * 180),
            (unsigned char)((1.0f - t) * 255 + t * 255),
            255
        };
    }

    Color shadeMetallic(const HitRecord& rec,
                        const CustomRay& scattered,
                        const Color& attenuation,
                        int depth,
                        const Vector3& cameraPos) const {
        Color reflectedColor = rayColor(scattered, depth - 1, cameraPos);
        Vector3 viewDir = Vector3Normalize(Vector3Subtract(cameraPos, rec.point));

        float lightR = 0.f, lightG = 0.f, lightB = 0.f;
        for (const auto& light : lights) {
            Vector3 lightDir = Vector3Normalize(Vector3Subtract(light->getPosition(), rec.point));
            float lightDist = Vector3Distance(light->getPosition(), rec.point);
            CustomRay shadowRay(rec.point, lightDir);
            HitRecord shadowRec;
            bool inShadow = hitAnything(shadowRay, 0.001f, lightDist - 0.001f, shadowRec);
            if (inShadow) continue;

            Vector3 halfwayDir = Vector3Normalize(Vector3Add(lightDir, viewDir));
            float spec = powf(fmaxf(Vector3DotProduct(rec.normal, halfwayDir), 0.0f), 256.0f);
            Color lc = light->getColor();
            float intensity = light->getIntensity();
            lightR += (lc.r / 255.f) * spec * intensity;
            lightG += (lc.g / 255.f) * spec * intensity;
            lightB += (lc.b / 255.f) * spec * intensity;
        }

        float reflectR = reflectedColor.r / 255.f;
        float reflectG = reflectedColor.g / 255.f;
        float reflectB = reflectedColor.b / 255.f;

        float tintR = attenuation.r / 255.f;
        float tintG = attenuation.g / 255.f;
        float tintB = attenuation.b / 255.f;

        float finalR = (reflectR * tintR * 0.7f) + (lightR * 0.8f) + (tintR * 0.1f);
        float finalG = (reflectG * tintG * 0.7f) + (lightG * 0.8f) + (tintG * 0.1f);
        float finalB = (reflectB * tintB * 0.7f) + (lightB * 0.8f) + (tintB * 0.1f);

        return Color{
            (unsigned char)fminf(finalR * 255.f, 255.f),
            (unsigned char)fminf(finalG * 255.f, 255.f),
            (unsigned char)fminf(finalB * 255.f, 255.f),
            255
        };
    }

    Color shadeTransparent(const HitRecord& rec,
                           const CustomRay& scattered,
                           const Color& attenuation,
                           int depth,
                           const Vector3& cameraPos) const {
        Color refractedColor = rayColor(scattered, depth - 1, cameraPos);
        Vector3 viewDir = Vector3Normalize(Vector3Subtract(cameraPos, rec.point));
        float fresnel = powf(1.f - fabsf(Vector3DotProduct(viewDir, rec.normal)), 4.f);

        float refractR = refractedColor.r / 255.f;
        float refractG = refractedColor.g / 255.f;
        float refractB = refractedColor.b / 255.f;

        float tintR = attenuation.r / 255.f;
        float tintG = attenuation.g / 255.f;
        float tintB = attenuation.b / 255.f;

        float specR = 0.f, specG = 0.f, specB = 0.f;
        for (const auto& light : lights) {
            Vector3 lightDir = Vector3Normalize(Vector3Subtract(light->getPosition(), rec.point));
            Vector3 halfwayDir = Vector3Normalize(Vector3Add(lightDir, viewDir));
            float spec = powf(fmaxf(Vector3DotProduct(rec.normal, halfwayDir), 0.0f), 512.0f);
            Color lc = light->getColor();
            float factor = spec * light->getIntensity() * 0.15f;
            specR += (lc.r / 255.f) * factor;
            specG += (lc.g / 255.f) * factor;
            specB += (lc.b / 255.f) * factor;
        }

        float finalR = refractR * 0.97f * tintR + fresnel * 0.15f + specR;
        float finalG = refractG * 0.97f * tintG + fresnel * 0.15f + specG;
        float finalB = refractB * 0.97f * tintB + fresnel * 0.15f + specB;

        return Color{
            (unsigned char)fminf(finalR * 255.f, 255.f),
            (unsigned char)fminf(finalG * 255.f, 255.f),
            (unsigned char)fminf(finalB * 255.f, 255.f),
            255
        };
    }

    Color shadeLambertian(const HitRecord& rec,
                       const CustomRay& scattered,
                       const Color& attenuation,
                       int depth,
                       const Vector3& cameraPos) const {
        Vector3 viewDir = Vector3Normalize(Vector3Subtract(cameraPos, rec.point));
        float lightR = 0.f, lightG = 0.f, lightB = 0.f;
        float specR = 0.f, specG = 0.f, specB = 0.f;

        for (const auto& light : lights) {
            Vector3 lightDir = Vector3Normalize(Vector3Subtract(light->getPosition(), rec.point));
            float lightDist = Vector3Distance(light->getPosition(), rec.point);
            CustomRay shadowRay(rec.point, lightDir);
            HitRecord shadowRec;
            bool inShadow = hitAnything(shadowRay, 0.001f, lightDist - 0.001f, shadowRec);
            if (inShadow) continue;

            float diff = fmaxf(Vector3DotProduct(rec.normal, lightDir), 0.0f);
            float attenuationDist = 1.f / (1.f + 0.09f * lightDist + 0.032f * lightDist * lightDist);
            Color lc = light->getColor();
            float intensity = light->getIntensity();

            lightR += (lc.r / 255.f) * diff * attenuationDist * intensity;
            lightG += (lc.g / 255.f) * diff * attenuationDist * intensity;
            lightB += (lc.b / 255.f) * diff * attenuationDist * intensity;

            Vector3 halfwayDir = Vector3Normalize(Vector3Add(lightDir, viewDir));
            float spec = powf(fmaxf(Vector3DotProduct(rec.normal, halfwayDir), 0.0f), 32.0f);
            specR += (lc.r / 255.f) * spec * attenuationDist * intensity;
            specG += (lc.g / 255.f) * spec * attenuationDist * intensity;
            specB += (lc.b / 255.f) * spec * attenuationDist * intensity;
        }

        float ambient = 0.15f;
        lightR += ambient;
        lightG += ambient;
        lightB += ambient;

        Color reflectedColor = rayColor(scattered, depth - 1, cameraPos);

        float albedoR = attenuation.r / 255.f;
        float albedoG = attenuation.g / 255.f;
        float albedoB = attenuation.b / 255.f;

        float reflectR = reflectedColor.r / 255.f;
        float reflectG = reflectedColor.g / 255.f;
        float reflectB = reflectedColor.b / 255.f;

        float finalR = (lightR * albedoR * 0.8f) + (specR * 0.2f) + (reflectR * albedoR * 0.1f);
        float finalG = (lightG * albedoG * 0.8f) + (specG * 0.2f) + (reflectG * albedoG * 0.1f);
        float finalB = (lightB * albedoB * 0.8f) + (specB * 0.2f) + (reflectB * albedoB * 0.1f);

        return Color{
            (unsigned char)(fminf(finalR, 1.0f) * 255),
            (unsigned char)(fminf(finalG, 1.0f) * 255),
            (unsigned char)(fminf(finalB, 1.0f) * 255),
            255
        };
    }
};

