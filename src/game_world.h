#pragma once
#include "game_object.h"
#include "enemy_system.h"
#include "renderer.h"
#include "physics_world.h"
#include "particle_emitter.h"
#include <list>
#include <vector>

class GameWorld {
private:
    std::vector<GameObject*> objects;
    std::list<DynamicObject*> dynamicObjects;
    std::vector<ParticleEmitter*> emitters;
    GameObject* target = nullptr;
    GameObject* cameraMarker = nullptr;
    EnemySystem enemySystem;
    Renderer renderer;
    SpatialGrid grid;
    PhysicsWorld physics;
    bool simulateEnemies;
    PhysicsBody* ball = nullptr;
    bool thrown = false;
    bool ready;

public:
    explicit GameWorld(bool simulateEnemies = true);
    Camera3D AimCamera(float angle) const;
    void DrawAim(Camera3D camera) const;
    bool CanAim() const;
    void ThrowBall(Camera3D camera, const GameSettings& settings);
    ~GameWorld();
    GameWorld(const GameWorld&) = delete;
    GameWorld& operator=(const GameWorld&) = delete;

    bool IsReady() const;
    void CreateDefaultLevel();
    void Clear();
    void PlaceObject(ObjectType type, Vector3 position, float ballDiameter = 1);
    void AddObject(GameObject* object);
    void RemoveObject(GameObject* object);
    void Update(float deltaTime, const GameSettings& settings);
    void Draw(Camera3D camera, bool inEditor);
    void DrawStatistics() const;

    const std::vector<GameObject*>& GetObjects() const;
    GameObject* GetTarget() const;
    GameObject* GetCameraMarker() const;
    int GetEnemyCount() const;
};
