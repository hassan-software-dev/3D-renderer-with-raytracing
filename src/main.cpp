#include "raylib.h"
#include "SceneCamera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Cube.h"
#include "Lambertian.h"
#include "Metallic.h"
#include "Transparent.h"
#include "Light.h"
#include <iostream>

using namespace std;

int main() {
    const int screenWidth = 1366;
    const int screenHeight = 768;
    
    InitWindow(screenWidth, screenHeight, "3D Renderer with Raytracing");
    SetTargetFPS(60);
    
    SceneCamera camera;
    Scene scene;
    
    // Add initial objects
    scene.addShape(new Sphere(
        Vector3{0, 0, 0}, 1.0f, new Lambertian(BROWN)));
    scene.addShape(new Sphere(
        Vector3{-3, 0, 0}, 1.0f, new Metallic(Color{200, 200, 200, 255}, 0.05f)));
    scene.addShape(new Sphere(
        Vector3{3, 0, 0}, 1.0f, new Transparent(Color{255, 255, 255, 100}, 1.5f)));
    
    // Add lights
    scene.addLight(new Light(Vector3{5, 5, 5}, WHITE, 1.5f));
    
    int selectedMaterial = 0;
    int selectedShape = 0;
    bool useRaytracing = false;
    
    // Create render texture for raytracing
    RenderTexture2D renderTarget = LoadRenderTexture(screenWidth, screenHeight);
    Image raytracedImage = GenImageColor(screenWidth, screenHeight, BLACK);
    Texture2D raytracedTexture = LoadTextureFromImage(raytracedImage);
    UnloadImage(raytracedImage);
    
    // Cache for optimization
    Vector3 lastCameraPos = camera.getPosition();
    Vector3 lastCameraTarget = camera.getCamera().target;
    bool needsRerender = true;
    
    while (!WindowShouldClose()) {
        // Update
        camera.update();
        
        // Check if camera moved (need to rerender)
        Vector3 currentPos = camera.getPosition();
        Vector3 currentTarget = camera.getCamera().target;
        if (Vector3Distance(currentPos, lastCameraPos) > 0.001f || 
            Vector3Distance(currentTarget, lastCameraTarget) > 0.001f) {
            needsRerender = true;
            lastCameraPos = currentPos;
            lastCameraTarget = currentTarget;
        }
        
        // UI Controls
        if (IsKeyPressed(KEY_ONE)) selectedMaterial = 0;
        if (IsKeyPressed(KEY_TWO)) selectedMaterial = 1;
        if (IsKeyPressed(KEY_THREE)) selectedMaterial = 2;
        if (IsKeyPressed(KEY_Q)) selectedShape = 0;
        if (IsKeyPressed(KEY_E)) selectedShape = 1;
        if (IsKeyPressed(KEY_T)) { useRaytracing = !useRaytracing; needsRerender = true; }
        
        // Place object on left click
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Ray raylibRay = GetMouseRay(GetMousePosition(), camera.getCamera());
            CustomRay mouseRay(raylibRay.position, raylibRay.direction);
            Vector3 placePos = Vector3Add(camera.getPosition(), 
                Vector3Scale(mouseRay.direction, 5.0f));
            
            RenderMaterial* mat;
            if (selectedMaterial == 0) mat = new Lambertian(BROWN);
            else if (selectedMaterial == 1) mat = new Metallic(Color{200, 200, 200, 255}, 0.05f);
            else mat = new Transparent(Color{255, 255, 255, 100}, 1.5f);
            
            if (selectedShape == 0) {
                scene.addShape(new Sphere(placePos, 1.0f, mat));
            } else {
                scene.addShape(new Cube(placePos, 2.0f, mat));
            }
            needsRerender = true;
        }
        
        // Select object with middle click
        if (IsMouseButtonPressed(MOUSE_MIDDLE_BUTTON)) {
            Ray raylibRay = GetMouseRay(GetMousePosition(), camera.getCamera());
            CustomRay mouseRay(raylibRay.position, raylibRay.direction);
            scene.selectAt(mouseRay);
        }
        
        // Delete selected
        if (IsKeyPressed(KEY_DELETE)) {
            scene.removeSelected();
            needsRerender = true;
        }
        
        // Raytrace the scene if needed
        if (useRaytracing && needsRerender) {
            Camera cam = camera.getCamera();
            Vector3 cameraPos = cam.position;
            Vector3 cameraTarget = cam.target;
            Vector3 cameraUp = cam.up;
            
            // Calculate camera basis vectors
            Vector3 w = Vector3Normalize(Vector3Subtract(cameraPos, cameraTarget));
            Vector3 u = Vector3Normalize(Vector3CrossProduct(cameraUp, w));
            Vector3 v = Vector3CrossProduct(w, u);
            
            int renderWidth = screenWidth;
            int renderHeight = screenHeight;
            
            float aspectRatio = (float)screenWidth / (float)screenHeight;
            float viewportHeight = 2.0f * tanf(cam.fovy * 0.5f * DEG2RAD);
            float viewportWidth = viewportHeight * aspectRatio;
            
            Vector3 horizontal = Vector3Scale(u, viewportWidth);
            Vector3 vertical = Vector3Scale(v, viewportHeight);
            Vector3 lowerLeftCorner = Vector3Subtract(
                Vector3Subtract(Vector3Subtract(cameraPos, Vector3Scale(horizontal, 0.5f)), 
                Vector3Scale(vertical, 0.5f)), w);
            
            // Render
            Image img = GenImageColor(renderWidth, renderHeight, BLACK);
            for (int y = 0; y < renderHeight; y++) {
                for (int x = 0; x < renderWidth; x++) {
                    float u_coord = (float)x / (float)(renderWidth - 1);
                    float v_coord = (float)y / (float)(renderHeight - 1);
                    Vector3 dir = Vector3Normalize(
                        Vector3Subtract(
                            Vector3Add(
                                Vector3Add(lowerLeftCorner, Vector3Scale(horizontal, u_coord)),
                                Vector3Scale(vertical, v_coord)
                            ),
                            cameraPos
                        )
                    );
                    CustomRay ray(cameraPos, dir);
                    Color pixelColor = scene.rayColor(ray, 5, cameraPos);
                    ImageDrawPixel(&img, x, renderHeight - 1 - y, pixelColor);
                }
            }
            
            
            UnloadTexture(raytracedTexture);
            raytracedTexture = LoadTextureFromImage(img);
            UnloadImage(img);
            
            needsRerender = false;
        }
        
        // Draw
        BeginDrawing();
        ClearBackground(DARKGRAY);
        
        if (useRaytracing) {
            DrawTexture(raytracedTexture, 0, 0, WHITE);
        } else {
            BeginMode3D(camera.getCamera());
            scene.draw();
            DrawGrid(100, 1.0f);
            EndMode3D();
        }
        
        // UI
        DrawText("Controls:", 10, 10, 20, BLACK);
        DrawText("WASD - Move | Space- Up | Ctrl - Down | Right Mouse - Rotate | R - Reset", 10, 35, 16, WHITE);
        DrawText("Hold Shift + Move Mouse - Free Rotation | Left Click - Place Object", 10, 55, 16, WHITE);
        DrawText("Middle Click - Select | Del - Delete | T - Toggle Raytracing", 10, 75, 16, WHITE);
        DrawText("1=Lambertian 2=Metallic 3=Transparent | Q=Sphere E=Cube", 10, 95, 16, WHITE);
        
        const string matNames[] = {"Lambertian", "Metallic", "Transparent"};
        const string shapeNames[] = {"Sphere", "Cube"};
        const string qualityNames[] = {"Full", "Half", "", "Quarter"};
        DrawText(TextFormat("Material: %s | Shape: %s | Mode: %s", 
            matNames[selectedMaterial].c_str(), shapeNames[selectedShape].c_str(),
            useRaytracing ? "RAYTRACING" : "RASTERIZED",
            screenWidth, screenHeight ), 
            10, 140, 16, useRaytracing ? GREEN : BLUE);
        
        DrawFPS(screenWidth - 100, 10);
        
        EndDrawing();
    }
    
    UnloadTexture(raytracedTexture);
    UnloadRenderTexture(renderTarget);
    CloseWindow();
    return 0;
}
