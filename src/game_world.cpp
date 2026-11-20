#include "game_world.h"
#include "static_cube.h"
#include "target.h"
#include "camera_marker.h"
#include "enemy.h"
#include "log.h"

GameWorld::GameWorld() {
    ready = Enemy::LoadResources();
    if (!ready) Logger::Log("Cannot load knight model or textures");
    CreateDefaultLevel();
}

GameWorld::~GameWorld() {
    Clear();
    Enemy::UnloadResources();
}

bool GameWorld::IsReady() const {
    return ready;
}

void GameWorld::CreateDefaultLevel() {
    Clear();
    for (int x = -50; x < 50; x += 10) {
        for (int z = -50; z < 50; z += 10) {
            AddObject(new StaticCube({ x + 5.0f, -0.5f, z + 5.0f }, true));
        }
    }
    AddObject(new Target({ 0.0f, 1.0f, 0.0f }));
    AddObject(new CameraMarker({ 0.0f, 115.0f, 115.0f }));
}

void GameWorld::Clear() {
    for (GameObject* object : objects) {
        delete object;
    }
    objects.clear();
    dynamicObjects.clear();
    target = nullptr;
    cameraMarker = nullptr;
    enemySystem.Reset();
}

void GameWorld::AddObject(GameObject* object) {
    if (object->type == PlayerSpawn) {
        if (target != nullptr) RemoveObject(target);
        target = object;
    }
    if (object->type == CameraSpawn) {
        if (cameraMarker != nullptr) RemoveObject(cameraMarker);
        cameraMarker = object;
    }
    objects.push_back(object);

    DynamicObject* dynamic = dynamic_cast<DynamicObject*>(object);
    if (dynamic != nullptr) {
        dynamicObjects.push_back(dynamic);
    }
}

void GameWorld::RemoveObject(GameObject* object) {
    if (object == target) target = nullptr;
    if (object == cameraMarker) cameraMarker = nullptr;

    DynamicObject* dynamic = dynamic_cast<DynamicObject*>(object);
    if (dynamic != nullptr) dynamicObjects.remove(dynamic);

    for (auto it = objects.begin(); it != objects.end(); ++it) {
        if (*it == object) {
            objects.erase(it);
            delete object;
            return;
        }
    }
}

void GameWorld::Update(float deltaTime, const GameSettings& settings) {
    while (GetEnemyCount() > settings.maxEnemies) {
        RemoveObject(dynamicObjects.back());
    }
    if (target == nullptr || !ready) return;

    for (DynamicObject* object : dynamicObjects) {
        object->Update(deltaTime, target->position);
    }

    for (auto it = dynamicObjects.begin(); it != dynamicObjects.end();) {
        DynamicObject* object = *it;
        ++it;
        if (!object->active) {
            RemoveObject(object);
            Logger::Log("Enemy reached target");
        }
    }
    enemySystem.Update(deltaTime, *this, settings);
}

void GameWorld::Draw(Camera3D camera, bool inEditor) {
    renderer.Draw(objects, camera, inEditor);
}

void GameWorld::DrawStatistics() const {
    renderer.DrawStatistics();
}

const std::vector<GameObject*>& GameWorld::GetObjects() const {
    return objects;
}

GameObject* GameWorld::GetTarget() const {
    return target;
}

GameObject* GameWorld::GetCameraMarker() const {
    return cameraMarker;
}

int GameWorld::GetEnemyCount() const {
    return static_cast<int>(dynamicObjects.size());
}
