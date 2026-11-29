#pragma once
#include "bvh.h"
#include "config_loader.h"
#include "contact.h"
#include <set>
#include <utility>

class PhysicsWorld {
    using Pair = std::pair<int, int>;
    struct Collision {
        Pair pair;
        Contact contact;
    };
    std::vector<PhysicsBody*> bodies;
    Bvh tree;
    bool changed = true;
    std::vector<Pair> candidates;
    std::vector<Collision> collisions;
    std::set<Pair> previousContacts;

    void SyncTree();
    void Step(float dt, const GameSettings& settings);
    void BroadPhase();
    void NarrowPhase();
    void Solve(int iterations);
    void Events();
public:
    void Add(PhysicsBody* body);
    void Remove(PhysicsBody* body);
    void Clear();
    void Update(float dt, const GameSettings& settings);
    PhysicsBody* Raycast(Ray ray);
};
