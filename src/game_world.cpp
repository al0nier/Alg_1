#include "game_world.h"
#include "static_cube.h"
#include "target.h"
#include "camera_marker.h"
#include "enemy.h"
#include "log.h"
#include "raymath.h"
#include "scope_marker.h"
#include <algorithm>

GameWorld::GameWorld(bool simulateEnemies) : simulateEnemies(simulateEnemies), ready(true) {
    if (!simulateEnemies)
        return;
    ready = Enemy::LoadResources();
    if (!ready) Logger::Log("Cannot load knight model or textures");
    CreateDefaultLevel();
}

GameWorld::~GameWorld() {
    Clear();
    if (simulateEnemies) Enemy::UnloadResources();
}

bool GameWorld::IsReady() const {
    return ready;
}

void GameWorld::CreateDefaultLevel() {
    Clear();
    for (int x = -50; x < 50; x += 10) {
        for (int z = -50; z < 50; z += 10) {
            PlaceObject(LargeCube, { x + 5.0f, -0.5f, z + 5.0f });
        }
    }
    AddObject(new Target({ 0.0f, 1.0f, 0.0f }));
    AddObject(new CameraMarker({ 0.0f, 115.0f, 115.0f }));
}

bool GameWorld::CanAim() const {
    return ball && !thrown;
}

Camera3D GameWorld::AimCamera(float angle) const {
    Vector3 origin = ball ? ball->position : Vector3{ 0, 0.5f, 14 };
    Vector3 forward = { sinf(angle * DEG2RAD), 0, -cosf(angle * DEG2RAD) };
    Camera3D camera{};
    camera.position = Vector3Subtract(origin, Vector3Scale(forward, 16));
    camera.position.y += 7.5f;
    camera.target = Vector3Add(origin, Vector3Scale(forward, 19));
    camera.up = { 0, 1, 0 };
    camera.fovy = 50;
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}

static Vector3 ShotDirection(Vector3 cameraPosition, Vector3 ballPosition) {
    Vector3 direction = Vector3Subtract(ballPosition, cameraPosition);
    direction.y = 0;
    return Vector3Normalize(direction);
}

void GameWorld::DrawAim(Camera3D camera) const {
    if (!CanAim()) return;
    Vector3 direction = ShotDirection(camera.position, ball->position);
    Vector3 end = Vector3Add(ball->position, Vector3Scale(direction, 5));
    BeginMode3D(camera);
    DrawLine3D(ball->position, end, YELLOW);
    EndMode3D();
}

void GameWorld::ThrowBall(Camera3D camera, const GameSettings& settings) {
    if (!ball || thrown) return;
    ScopeMarker marker("Shot ray", "Physics");
    Ray ray = { camera.position, Vector3Normalize(Vector3Subtract(ball->position, camera.position)) };
    if (physics.Raycast(ray) != ball) return;
    Vector3 direction = ShotDirection(camera.position, ball->position);
    if (Vector3LengthSqr(direction) == 0) return;
    ball->inverseMass = 1 / settings.ballMass;
    ball->AddImpulse(Vector3Scale(direction, settings.shotImpulse));
    thrown = true;
}

void GameWorld::Clear() {
    physics.Clear();
    grid.cells.clear();
    ball = nullptr;
    thrown = false;
    for (GameObject* object : objects) {
        delete object;
    }
    objects.clear();
    dynamicObjects.clear();
    emitters.clear();
    target = nullptr;
    cameraMarker = nullptr;
    enemySystem.Reset();
}

void GameWorld::PlaceObject(ObjectType type, Vector3 position, float ballDiameter) {
    switch (type) {
    case SmallCube:
    case LargeCube:   AddObject(new StaticCube(type, position)); break;
    case PlayerSpawn: AddObject(new Target(position)); break;
    case CameraSpawn: AddObject(new CameraMarker(position)); break;
    case BowlingBall:
    case BowlingPin:  AddObject(new PhysicsBody(type, position, ballDiameter)); break;
    case Fountain:
    case SparkWire:   AddObject(new ParticleEmitter(type, position)); break;
    default: break;
    }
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
    grid.Add(object);
    if (auto* emitter = dynamic_cast<ParticleEmitter*>(object))
        emitters.push_back(emitter);
    PhysicsBody* body = dynamic_cast<PhysicsBody*>(object);
    if (body) {
        if (body->type == BowlingBall) {
            if (ball) RemoveObject(ball);
            ball = body;
            thrown = false;
        }
        physics.Add(body);
    }

    DynamicObject* dynamic = dynamic_cast<DynamicObject*>(object);
    if (dynamic != nullptr) {
        dynamicObjects.push_back(dynamic);
    }
}

void GameWorld::RemoveObject(GameObject* object) {
    grid.Remove(object, object->position);
    auto emitter = std::find(emitters.begin(), emitters.end(), object);
    if (emitter != emitters.end()) emitters.erase(emitter);
    PhysicsBody* body = dynamic_cast<PhysicsBody*>(object);
    if (body) physics.Remove(body);
    if (object == ball) ball = nullptr;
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
    std::vector<std::pair<GameObject*, Vector3>> moving;
    for (GameObject* object : objects) {
        if (object->active && (object->type == BowlingBall || object->type == BowlingPin))
            moving.emplace_back(object, object->position);
    }
    if (!moving.empty()) {
        physics.Update(deltaTime, settings);
        for (const auto& [object, oldPosition] : moving)
            grid.Move(object, oldPosition);
    }

    for (ParticleEmitter* emitter : emitters) {
        if (emitter->active) emitter->Update(deltaTime, settings.gravity, settings.drag);
    }
    if (!simulateEnemies) return;
    while (GetEnemyCount() > settings.maxEnemies) {
        RemoveObject(dynamicObjects.back());
    }
    if (target == nullptr || !ready) return;

    for (DynamicObject* object : dynamicObjects) {
        if (!object->active) continue;
        Vector3 old = object->position;
        object->Update(deltaTime, target->position);
        grid.Move(object, old);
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
    renderer.Draw(grid, emitters, camera, inEditor);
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
