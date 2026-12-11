#pragma once
#include "game_object.h"
#include <vector>

class ParticleEmitter : public GameObject {
private:
    struct Particle {
        Vector3 position;
        Vector3 velocity;
        float life;
    };
    std::vector<Particle> particles;
    Texture2D texture{};
    Vector3 outlet, axis;
    float radius, coneAngle, minSpeed, maxSpeed;
    float interval, lifetime, spriteSize;
    int burst;
    float elapsed = 0;

    void Emit();
    static void Integrate(Particle& p, float dt, float gravity, float drag);
public:
    ParticleEmitter(ObjectType kind, Vector3 center);
    ~ParticleEmitter() override;
    void Update(float dt, float gravity, float drag);
    void Draw() const override;
    void DrawParticles(Camera3D camera) const;
};
