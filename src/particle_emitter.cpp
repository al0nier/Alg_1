#include "particle_emitter.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>

static float RandomFloat(float low, float high) {
    return low + (high - low) * GetRandomValue(0, 10000) / 10000.f;
}

ParticleEmitter::ParticleEmitter(ObjectType kind, Vector3 center) {
    type = kind;
    position = center;
    size = Dimensions(kind);
    if (kind == Fountain) {
        outlet = center + Vector3{ 0, size.y / 2, 0 };
        axis = { 0, 1, 0 };
        radius = 0.13f;
        coneAngle = 15;
        minSpeed = 7;
        maxSpeed = 10;
        interval = 0.008f;
        burst = 1;
        lifetime = 2.5f;
        spriteSize = 0.19f;
        texture = LoadTexture("resources/Water_drop.png");
    } else {
        outlet = center + Vector3{ size.x / 2, 0, 0 };
        axis = Vector3Normalize({ 1, 1, 0 });
        radius = 0.05f;
        coneAngle = 32;
        minSpeed = 3;
        maxSpeed = 7;
        interval = 0.45f;
        burst = 14;
        lifetime = 0.85f;
        spriteSize = 0.12f;
        texture = LoadTexture("resources/Spark.png");
    }
}

ParticleEmitter::~ParticleEmitter() {
    if (texture.id) UnloadTexture(texture);
}

void ParticleEmitter::Emit() {
    Vector3 side = { 0, 0, 1 };
    Vector3 across = Vector3CrossProduct(axis, side);
    float angle = RandomFloat(0, 2 * PI);
    Vector3 radial = side * std::cos(angle) + across * std::sin(angle);
    Vector3 start = outlet + radial * (radius * std::sqrt(RandomFloat(0, 1)));

    angle = RandomFloat(0, 2 * PI);
    radial = side * std::cos(angle) + across * std::sin(angle);
    float cosine = RandomFloat(std::cos(coneAngle * DEG2RAD), 1);
    Vector3 direction = axis * cosine + radial * std::sqrt(1 - cosine * cosine);
    particles.push_back({ start, direction * RandomFloat(minSpeed, maxSpeed), lifetime });
}

void ParticleEmitter::Integrate(Particle& p, float dt, float gravity, float drag) {
    Vector3 g = { 0, -gravity, 0 };

    Vector3 v1 = p.velocity;
    Vector3 a1 = g - v1 * drag;

    Vector3 v2 = v1 + a1 * (dt / 2);
    Vector3 a2 = g - v2 * drag;

    Vector3 v3 = v1 + a2 * (dt / 2);
    Vector3 a3 = g - v3 * drag;

    Vector3 v4 = v1 + a3 * dt;
    Vector3 a4 = g - v4 * drag;

    p.position += (v1 + v2 * 2 + v3 * 2 + v4) * (dt / 6);
    p.velocity += (a1 + a2 * 2 + a3 * 2 + a4) * (dt / 6);
}

void ParticleEmitter::Update(float dt, float gravity, float drag) {
    dt = std::min(dt, 0.25f);
    while (dt > 0) {
        float step = std::min(dt, 1.f / 120);
        dt -= step;
        elapsed += step;
        while (elapsed >= interval) {
            elapsed -= interval;
            for (int i = 0; i < burst; ++i) Emit();
        }
        for (size_t i = 0; i < particles.size();) {
            Particle& p = particles[i];
            Integrate(p, step, gravity, drag);
            p.life -= step;
            if (p.life <= 0) {
                p = particles.back();
                particles.pop_back();
            } else ++i;
        }
    }
}

void ParticleEmitter::Draw() const {
    if (type == Fountain) {
        Vector3 base = { position.x, position.y - size.y / 2, position.z };
        DrawCylinderEx(base, position, size.x / 2, size.x / 2, 20, DARKGRAY);
        DrawCylinderEx(position, outlet, 0.28f, radius, 16, LIGHTGRAY);
    } else {
        Vector3 start = { position.x - size.x / 2, position.y, position.z };
        DrawCylinderEx(start, position, size.y / 2, size.y / 2, 12, DARKGRAY);
        DrawCylinderEx(position, outlet, radius, radius, 10, ORANGE);
    }
}

void ParticleEmitter::DrawParticles(Camera3D camera) const {
    if (!texture.id) return;
    for (const Particle& p : particles) {
        float alpha = std::min(1.f, 4 * p.life / lifetime);
        DrawBillboard(camera, texture, p.position, spriteSize, Fade(WHITE, alpha));
    }
}
