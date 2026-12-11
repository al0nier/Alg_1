#include "raylib.h"
#include "animation_scene.h"
#include "raymath.h"
#include "config_loader.h"
#include "console.h"
#include "editor.h"
#include "game_world.h"
#include "log.h"
#include "map_file.h"
#include "player_camera.h"
#include "scope_marker.h"

int main() {
    InitWindow(1280, 800, "Lab 5");
    SetTargetFPS(240);

    GameSettings settings;
    if (!ConfigLoader::Load(settings)) {
        Logger::Log("Failed to load config. Using defaults.");
    }
    {
        GameWorld world;
        GameWorld bowling(false);
        GameWorld particles(false);
        int pins = 0;
        Camera3D laneCamera{};
        float aimAngle = 0;
        GameWorld* scene = &world;
        const char* mapPath = "level.map";
        PlayerCamera camera;
        PlayerCamera particleCamera;
        PlayerCamera* view = &camera;
        Editor editor;
        AnimationScene animation;
        bool animTest = false;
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
                    if (IsKeyPressed(KEY_KP_1)) {
                        editor.StopMouseLook();
                        inEditor = false;
                        animTest = false;
                        scene = &world;
                        view = &camera;
                        pins = 0;
                        mapPath = "level.map";
                    }
                    if (IsKeyPressed(KEY_KP_2) || IsKeyPressed(KEY_KP_3)) {
                        int count = IsKeyPressed(KEY_KP_2) ? 10 : 100;
                        const char* path = count == 10 ? "bowling10.map" : "bowling100.map";
                        if (MapFile::Load(bowling, path)) {
                            editor.StopMouseLook();
                            inEditor = false;
                            animTest = false;
                            scene = &bowling;
                            pins = count;
                            mapPath = path;
                            aimAngle = 0;
                            laneCamera = bowling.AimCamera(aimAngle);
                        } else Logger::Log(TextFormat("Cannot load %s", path));
                    }
                    if (IsKeyPressed(KEY_KP_4)) {
                        editor.StopMouseLook();
                        inEditor = false;
                        animTest = true;
                        animation.Open();
                    }
                    if (IsKeyPressed(KEY_KP_5)) {
                        if (MapFile::Load(particles, "particles.map")) {
                            editor.StopMouseLook();
                            inEditor = false;
                            animTest = false;
                            pins = 0;
                            mapPath = "particles.map";
                            scene = &particles;
                            view = &particleCamera;
                            const GameObject* marker = scene->GetCameraMarker();
                            view->SetPosition(marker ? marker->position : Vector3{ 0, 6, 15 });
                        } else Logger::Log("Cannot load particles.map");
                    }
                }
                if (!animTest && !console.IsOpen()) {
                    if (IsKeyPressed(KEY_F1)) {
                        inEditor = !inEditor;
                        if (inEditor) editor.Open(pins ? laneCamera : view->GetCamera());
                        else if (!pins && scene->GetCameraMarker() != nullptr)
                            view->SetPosition(scene->GetCameraMarker()->position);
                    }
                    if (IsKeyPressed(KEY_F2)) {
                        if (MapFile::Save(*scene, mapPath)) Logger::Log(TextFormat("Saved %s", mapPath));
                        else Logger::Log(TextFormat("Cannot save %s", mapPath));
                    }
                    if (IsKeyPressed(KEY_F3) || (pins && !inEditor && IsKeyPressed(KEY_R))) {
                        if (MapFile::Load(*scene, mapPath)) {
                            Logger::Log(TextFormat("Loaded %s", mapPath));
                            aimAngle = 0;
                            if (pins) laneCamera = bowling.AimCamera(aimAngle);
                            else if (scene->GetCameraMarker() != nullptr)
                                view->SetPosition(scene->GetCameraMarker()->position);
                        }
                        else Logger::Log(TextFormat("Cannot load %s", mapPath));
                    }
                }

                if (!inEditor || console.IsOpen()) editor.StopMouseLook();
                if (animTest) {
                    int clipStep = 0;
                    if (!console.IsOpen()) {
                        if (IsKeyPressed(KEY_RIGHT)) clipStep = 1;
                        if (IsKeyPressed(KEY_LEFT)) clipStep = -1;
                    }
                    animation.Update(deltaTime, clipStep);
                }
                else if (inEditor) {
                    if (!console.IsOpen()) editor.Update(deltaTime, *scene, pins == 100 ? 3.f : 1.f);
                    activeCamera = editor.GetCamera();
                }
                else if (pins) {
                    if (bowling.CanAim()) {
                        if (!console.IsOpen()) {
                            if (IsKeyDown(KEY_A)) aimAngle -= 40 * deltaTime;
                            if (IsKeyDown(KEY_D)) aimAngle += 40 * deltaTime;
                            aimAngle = Clamp(aimAngle, -60.f, 60.f);
                        }
                        laneCamera = bowling.AimCamera(aimAngle);
                        if (!console.IsOpen() && IsKeyPressed(KEY_SPACE))
                            bowling.ThrowBall(laneCamera, settings);
                    }
                    bowling.Update(deltaTime, settings);
                    activeCamera = laneCamera;
                }
                else {
                    Vector3 targetPosition{};
                    if (scene == &particles) targetPosition.y = 2;
                    if (scene->GetTarget()) targetPosition = scene->GetTarget()->position;
                    view->Update(deltaTime, targetPosition, !console.IsOpen());
                    activeCamera = view->GetCamera();
                    if (!console.IsOpen() && IsKeyPressed(KEY_SPACE)) scene->ThrowBall(activeCamera, settings);
                    scene->Update(deltaTime, settings);
                }
            }

            {
                ScopeMarker render("Render", "Render");
                BeginDrawing();
                ClearBackground(DARKBLUE);

                if (animTest) animation.Draw();
                else {
                    scene->Draw(activeCamera, inEditor);
                    if (inEditor) editor.DrawPreview();
                    else if (pins) bowling.DrawAim(laneCamera);

                    scene->DrawStatistics();
                    if (inEditor) editor.DrawHelp();
                    if (scene == &world && !world.IsReady())
                        DrawText("Check knight model and textures in resources", 15, 205, 18, RED);

                    if (pins && !inEditor) {
                        DrawText(TextFormat("Bowling %d | A/D: aim (%.0f deg) | Space: throw | R: reset", pins, aimAngle),
                            15, GetScreenHeight() - 55, 20, GOLD);
                    }
                    DrawText("F1: editor | F2: save | F3: load | F5: config | ~: console",
                        15, GetScreenHeight() - 30, 18, RAYWHITE);
                }
                Logger::Draw();
                ScopeMarker::DrawMarkers();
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
