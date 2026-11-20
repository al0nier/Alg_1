#include "enemy.h"
#include "raymath.h"
#include "rlgl.h"
#include <vector>

const float AttackDistance = 1.0f;
Model Enemy::model{};
BoundingBox Enemy::modelBounds{};
float Enemy::modelScale = 1.0f;
Vector3 Enemy::modelOffset{};

bool Enemy::LoadResources() {
    const char* path = "resources/the_infected_knight.glb";
    if (!FileExists(path)) return false;

    model = LoadModel(path);
    if (!IsModelValid(model)) return false;

    // Order of materials in this GLB: head, armour, arm/boots, body, virus/knife.
    // Index 0 in raylib is occupied by the standard material.
    const char* textureFiles[] = {
        "head_diffuse.jpg", "armor_diffuse.jpg", "arms_boots_diffuse.jpg",
        "body_diffuse.jpg", "virus_knife_diffuse.jpg"
    };
    if (model.materialCount < 6) return false;
    for (int i = 0; i < 5; ++i) {
        Texture2D texture = LoadTexture(TextFormat(
            "resources/the_infected_knight_textures/textures/%s", textureFiles[i]));
        if (texture.id == 0) return false;
        model.materials[i + 1].maps[MATERIAL_MAP_ALBEDO].texture = texture;
        model.materials[i + 1].maps[MATERIAL_MAP_ALBEDO].color = WHITE;
    }

    BoundingBox original = GetModelBoundingBox(model);
    model.transform = MatrixRotateX(PI / 2);
    modelBounds.min = { original.min.x, -original.max.z, original.min.y };
    modelBounds.max = { original.max.x, -original.min.z, original.max.y };
    float height = modelBounds.max.y - modelBounds.min.y;
    if (height <= 0.0f) return false;
    modelScale = 2.0f / height;
    modelOffset.x = -(modelBounds.min.x + modelBounds.max.x) * 0.5f * modelScale;
    modelOffset.y = -modelBounds.min.y * modelScale;
    modelOffset.z = -(modelBounds.min.z + modelBounds.max.z) * 0.5f * modelScale;
    return true;
}

void Enemy::UnloadResources() {
    std::vector<unsigned int> unloaded;
    for (int i = 0; i < model.materialCount; ++i) {
        for (int j = MATERIAL_MAP_ALBEDO; j <= MATERIAL_MAP_BRDF; ++j) {
            Texture2D texture = model.materials[i].maps[j].texture;
            if (texture.id == 0 || texture.id == rlGetTextureIdDefault()) continue;
            bool found = false;
            for (unsigned int id : unloaded) {
                if (id == texture.id) found = true;
            }
            if (!found) {
                UnloadTexture(texture);
                unloaded.push_back(texture.id);
            }
        }
    }
    UnloadModel(model);
    model = {};
}

Enemy::Enemy(Vector3 position, float speed) {
    this->position = position;
    this->speed = speed;
    type = EnemyObject;
}

void Enemy::Update(float deltaTime, Vector3 targetPosition) {
    targetPosition.y = position.y;
    Vector3 direction = Vector3Subtract(targetPosition, position);
    float distance = Vector3Length(direction);
    float remainingDistance = distance - AttackDistance;
    float step = speed * deltaTime;

    if (remainingDistance <= step) {
        active = false;
        return;
    }

    direction = Vector3Normalize(direction);
    position = Vector3Add(position, Vector3Scale(direction, step));
}

void Enemy::Draw() const {
    Vector3 drawPosition = Vector3Add(position, modelOffset);
    DrawModel(model, drawPosition, modelScale, WHITE);
}

BoundingBox Enemy::GetBounds() const {
    BoundingBox bounds;
    Vector3 offset = Vector3Add(position, modelOffset);
    bounds.min = Vector3Add(Vector3Scale(modelBounds.min, modelScale), offset);
    bounds.max = Vector3Add(Vector3Scale(modelBounds.max, modelScale), offset);
    return bounds;
}
