#include "physics_world.h"
#include "scope_marker.h"
#include "log.h"
#include "raymath.h"
#include <algorithm>
#include <cfloat>
#include <cmath>

void PhysicsWorld::Add(PhysicsBody* body) {
    bodies.push_back(body);
    changed = true;
}

void PhysicsWorld::Remove(PhysicsBody* body) {
    auto it = std::find(bodies.begin(), bodies.end(), body);
    if (it == bodies.end())
        return;
    bodies.erase(it);
    previousContacts.clear();
    changed = true;
}

void PhysicsWorld::Clear() {
    bodies.clear();
    previousContacts.clear();
    changed = true;
}

void PhysicsWorld::SyncTree() {
    if (changed) {
        tree.Build(bodies);
        changed = false;
    } else tree.Refit(bodies);
}

PhysicsBody* PhysicsWorld::Raycast(Ray ray) {
    SyncTree();
    int nearest = -1;
    float distance = FLT_MAX;
    tree.Raycast(0, ray, bodies, nearest, distance);
    return nearest < 0 ? nullptr : bodies[nearest];
}

void PhysicsWorld::BroadPhase() {
    ScopeMarker marker("Broad phase", "Physics");
    SyncTree();
    candidates.clear();
    std::vector<int> hits;
    for (int i = 0; i < (int)bodies.size(); ++i) {
        PhysicsBody* a = bodies[i];
        if (!a->active || a->inverseMass == 0) continue;
        hits.clear();
        tree.Query(0, a->GetBounds(), hits);
        for (int j : hits) {
            if (!bodies[j]->active || i == j) continue;
            if (bodies[j]->inverseMass == 0 || i < j) candidates.emplace_back(i, j);
        }
    }
}

static float NormalSpeed(const PhysicsBody& a, const PhysicsBody& b, Vector3 normal) {
    return Vector3DotProduct(Vector3Subtract(b.velocity, a.velocity), normal);
}

void PhysicsWorld::NarrowPhase() {
    ScopeMarker marker("Narrow phase", "Physics");
    collisions.clear();
    for (Pair pair : candidates) {
        PhysicsBody& a = *bodies[pair.first];
        PhysicsBody& b = *bodies[pair.second];
        Contact c;
        if (!FindContact(a, b, c)) continue;
        float speed = NormalSpeed(a, b, c.normal);
        if (speed < -0.5f) c.bounceSpeed = -speed * std::min(a.restitution, b.restitution);
        collisions.push_back({ pair, c });
    }
}

void PhysicsWorld::Solve(int iterations) {
    ScopeMarker marker("Solve impulses", "Physics");
    for (int pass = 0; pass < iterations; ++pass) {
        for (Collision& collision : collisions) {
            PhysicsBody& a = *bodies[collision.pair.first];
            PhysicsBody& b = *bodies[collision.pair.second];
            Contact& c = collision.contact;
            float massSum = a.inverseMass + b.inverseMass;
            float change = (c.bounceSpeed - NormalSpeed(a, b, c.normal)) / massSum;
            float total = std::max(0.f, c.impulse + change);
            Vector3 impulse = Vector3Scale(c.normal, total - c.impulse);
            a.AddImpulse(Vector3Negate(impulse));
            b.AddImpulse(impulse);
            c.impulse = total;
        }
    }
    for (const Collision& collision : collisions) {
        PhysicsBody& a = *bodies[collision.pair.first];
        PhysicsBody& b = *bodies[collision.pair.second];
        const Contact& c = collision.contact;
        Vector3 shift = Vector3Scale(c.normal, c.depth / (a.inverseMass + b.inverseMass));
        a.position = Vector3Subtract(a.position, Vector3Scale(shift, a.inverseMass));
        b.position = Vector3Add(b.position, Vector3Scale(shift, b.inverseMass));
    }
}

void PhysicsWorld::Events() {
    ScopeMarker marker("Contact events", "Physics");
    std::set<Pair> current;
    for (const Collision& collision : collisions) {
        Pair pair = collision.pair;
        current.insert(pair);
        if (!previousContacts.count(pair) &&
            ((bodies[pair.first]->type == BowlingBall && bodies[pair.second]->type == BowlingPin) ||
             (bodies[pair.second]->type == BowlingBall && bodies[pair.first]->type == BowlingPin)))
            Logger::Log("Ball hit a pin");
    }
    previousContacts.swap(current);
}

void PhysicsWorld::Step(float dt, const GameSettings& s) {
    {
        ScopeMarker marker("Forces / motion", "Physics");
        for (PhysicsBody* b : bodies) {
            if (!b->active || b->inverseMass == 0) 
                continue;
            float mass = 1 / b->inverseMass;
            b->AddForce({ 0, -mass * s.gravity, 0 });
            b->velocity = Vector3Add(b->velocity, Vector3Scale(b->force, dt * b->inverseMass));
            b->force = {};
            b->velocity = Vector3Scale(b->velocity, 1 / (1 + dt * s.drag));
            b->position = Vector3Add(b->position, Vector3Scale(b->velocity, dt));
        }
    }
    BroadPhase();
    NarrowPhase();
    Solve(s.solverIterations);
    Events();
}

void PhysicsWorld::Update(float dt, const GameSettings& s) {
    if (bodies.empty()) return;
    ScopeMarker marker("Physics", "Physics");
    for (PhysicsBody* body : bodies) {
        if (body->type == BowlingBall) body->inverseMass = 1 / s.ballMass;
        if (body->type == BowlingPin) body->inverseMass = 1 / s.pinMass;
        body->restitution = s.restitution;
    }
    dt = std::min(dt, 0.1f);
    if (dt <= 0) return;
    int steps = (int)std::ceil(dt * s.physicsHz);
    for (int i = 0; i < steps; ++i) Step(dt / steps, s);
}
