#pragma once
#include "raylib.h"
#include "raymath.h"

class SceneCamera {
    Vector3 position;
    Vector3 target;
    Vector3 up;
    Camera3D camera;
    float moveSpeed;              // units per second
    float mouseSensitivity;       // radians per pixel (base)
    float fastMouseMultiplier;    // applied while holding LEFT_SHIFT
    Vector3 initialPosition;
    Vector3 initialTarget;
    bool isRotating;
    
public:
    SceneCamera()
        : position{0, 2, 10}, target{0, 0, 0}, up{0, 1, 0},
          moveSpeed(5.0f), mouseSensitivity(0.003f), fastMouseMultiplier(1.6667f),
          initialPosition{0, 2, 10}, initialTarget{0, 0, 0}, isRotating(false) {
        camera.position = position;
        camera.target = target;
        camera.up = up;
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;
    }
    
    void reset() {
        camera.position = initialPosition;
        camera.target = initialTarget;
        camera.up = up;
    }
    
    void update() {
        float dt = GetFrameTime();
        isRotating = false;

        if (IsKeyPressed(KEY_R)) { reset(); }

        // Precompute basis
        Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
        Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));

        // Movement (time-scaled)
        if (IsKeyDown(KEY_W)) {
            Vector3 delta = Vector3Scale(forward, moveSpeed * dt);
            camera.position = Vector3Add(camera.position, delta);
            camera.target = Vector3Add(camera.target, delta);
        }
        if (IsKeyDown(KEY_S)) {
            Vector3 delta = Vector3Scale(forward, moveSpeed * dt);
            camera.position = Vector3Subtract(camera.position, delta);
            camera.target = Vector3Subtract(camera.target, delta);
        }
        if (IsKeyDown(KEY_A)) {
            Vector3 delta = Vector3Scale(right, moveSpeed * dt);
            camera.position = Vector3Subtract(camera.position, delta);
            camera.target = Vector3Subtract(camera.target, delta);
        }
        if (IsKeyDown(KEY_D)) {
            Vector3 delta = Vector3Scale(right, moveSpeed * dt);
            camera.position = Vector3Add(camera.position, delta);
            camera.target = Vector3Add(camera.target, delta);
        }
        if (IsKeyDown(KEY_SPACE)) {
            float dy = moveSpeed * dt;
            camera.position.y += dy;
            camera.target.y += dy;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL)) {
            float dy = moveSpeed * dt;
            camera.position.y -= dy;
            camera.target.y -= dy;
        }

        // Unified rotation (hold right mouse; shift = faster)
        if (IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
            Vector2 mouseDelta = GetMouseDelta();
            if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) {
                float sens = mouseSensitivity * (IsKeyDown(KEY_LEFT_SHIFT) ? fastMouseMultiplier : 1.0f);

                // Recompute forward (after possible movement)
                forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
                right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));

                float distance = Vector3Distance(camera.position, camera.target);

                Matrix rotY = MatrixRotate(camera.up, -mouseDelta.x * sens);
                forward = Vector3Transform(forward, rotY);

                // Recompute right after yaw
                right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
                Matrix rotX = MatrixRotate(right, -mouseDelta.y * sens);
                forward = Vector3Transform(forward, rotX);

                camera.target = Vector3Add(camera.position,
                                           Vector3Scale(Vector3Normalize(forward), distance));
                isRotating = true;
            }
        }
    }
    
    // New tuning setters
    void setMoveSpeed(float s) { moveSpeed = s; }
    void setMouseSensitivity(float s) { mouseSensitivity = s; }
    void setFastMouseMultiplier(float m) { fastMouseMultiplier = m; }

    Camera3D& getCamera() { return camera; }
    Vector3 getPosition() const { return camera.position; }
    Vector3 getDirection() const { return Vector3Normalize(Vector3Subtract(camera.target, camera.position)); }
    bool isRotatingCamera() const { return isRotating; }
};

