#include "raylib.h"
#include "config_loader.h"
#include "console.h"
#include "editor.h"
#include "game_world.h"
#include "log.h"
#include "map_file.h"
#include "player_camera.h"
#include "scope_marker.h"

int main() {
    InitWindow(1280, 800, "Lab 2");
    SetTargetFPS(60);

    GameSettings settings;
    if (!ConfigLoader::Load(settings)) {
        Logger::Log("Failed to load config. Using defaults.");
    }
    {
        GameWorld world;
        PlayerCamera camera;
        Editor editor;
        Console console;
        bool inEditor = false;

        if (MapFile::Load(world)) {
            Logger::Log("Loaded level.map");
            if (world.GetCameraMarker() != nullptr)
                camera.SetPosition(world.GetCameraMarker()->position);
        }
        else {
            Logger::Log("Cannot load level.map. Using default level.");
        }

        while (!WindowShouldClose()) {
            ScopeMarker::BeginFrame();
            ScopeMarker frame("Frame", "Frame");
            float deltaTime = GetFrameTime();

            Camera3D activeCamera;
            {
                ScopeMarker update("Update", "Update");
                Logger::Update(deltaTime, settings.logShowTime);
                console.Update(settings);

                if (IsKeyPressed(KEY_F5)) {
                    console.ReloadConfig(settings);
                }
                if (!console.IsOpen()) {
                    if (IsKeyPressed(KEY_F1)) {
                        inEditor = !inEditor;
                        if (!inEditor && world.GetCameraMarker() != nullptr)
                            camera.SetPosition(world.GetCameraMarker()->position);
                    }
                    if (IsKeyPressed(KEY_F2)) {
                        if (MapFile::Save(world)) Logger::Log("Saved level.map");
                        else Logger::Log("Cannot save level.map");
                    }
                    if (IsKeyPressed(KEY_F3)) {
                        if (MapFile::Load(world)) {
                            Logger::Log("Loaded level.map");
                            if (world.GetCameraMarker() != nullptr)
                                camera.SetPosition(world.GetCameraMarker()->position);
                        }
                        else Logger::Log("Cannot load level.map");
                    }
                }

                Vector3 targetPosition = { 0.0f, 0.0f, 0.0f };
                if (world.GetTarget() != nullptr)
                    targetPosition = world.GetTarget()->position;

                if (!inEditor || console.IsOpen()) editor.StopMouseLook();
                if (inEditor) {
                    if (!console.IsOpen()) editor.Update(deltaTime, world);
                    activeCamera = editor.GetCamera();
                }
                else {
                    world.Update(deltaTime, settings);
                    camera.Update(deltaTime, targetPosition, !console.IsOpen());
                    activeCamera = camera.GetCamera();
                }
            }

            {
                ScopeMarker render("Render", "Render");
                BeginDrawing();
                ClearBackground(DARKBLUE);

                world.Draw(activeCamera, inEditor);
                if (inEditor) editor.DrawPreview();

                Logger::Draw();
                ScopeMarker::DrawMarkers();
                world.DrawStatistics();
                if (inEditor) editor.DrawHelp();
                if (!world.IsReady())
                    DrawText("Check knight model and textures in resources", 15, 205, 18, RED);

                DrawText("F1: editor/game | F2: save | F3: load | F5: config | ~: console | Esc: exit",
                    15, GetScreenHeight() - 30, 18, RAYWHITE);
                console.Draw();

                {
                    ScopeMarker endDrawing("EndDrawing", "Render");
                    EndDrawing();
                }
            }
        }
    }

    CloseWindow();
    return 0;
}
