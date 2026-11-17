#include "raylib.h"
#include "config_loader.h"
#include "console.h"
#include "enemy_system.h"
#include "log.h"
#include "player_camera.h"
#include "scope_marker.h"
#include "static_cube.h"
#include "target.h"
#include <vector>

int main() {
    InitWindow(1280, 800, "Lab 1");
    SetTargetFPS(60);

    GameSettings settings;
    if (!ConfigLoader::Load(settings)) {
        Logger::Log("Failed to load config file. Using default settings.");
    }
    PlayerCamera camera;
    Target target(0.0f, 0.0f);
    EnemySystem enemies;
    Console console;

    std::vector<StaticCube> cubes;
    cubes.reserve(100 * 100);
    for (int x = -50; x < 50; ++x) {
        for (int z = -50; z < 50; ++z) {
            cubes.push_back(StaticCube(x + 0.5f, z + 0.5f, GRAY));
        }
    }

    while (!WindowShouldClose()) {
        ScopeMarker::BeginFrame();
        ScopeMarker frame("Frame", "Frame");
        float deltaTime = GetFrameTime();

        Logger::Update(deltaTime, settings.logShowTime);
        console.Update(settings);

        if (IsKeyPressed(KEY_F5)) {
            console.ReloadConfig(settings);
        }
        if (IsKeyPressed(KEY_F1)) {
            camera.Reset();
            Logger::Log("Camera reset");
        }
        if (!console.IsOpen()) {
            camera.Update(deltaTime);
        }

        enemies.Update(deltaTime, target.GetPosition(), settings);

        {
            ScopeMarker render("Render", "Render");
            BeginDrawing();
            ClearBackground(DARKBLUE);

            BeginMode3D(camera.GetCamera());
            for (const StaticCube& cube : cubes) {
                cube.Draw();
            }
            target.Draw();
            enemies.Draw();
            EndMode3D();

            Logger::Draw();
            ScopeMarker::DrawMarkers();
            DrawText("WASD / Arrows: move | F1: reset | F5: config | ~: console | Esc: exit",
                15, GetScreenHeight() - 30, 18, RAYWHITE);
            console.Draw();

            {
                ScopeMarker endDrawing("EndDrawing", "Render");
                EndDrawing();
            }
        }
    }

    CloseWindow();
    return 0;
}