#pragma once
#include "skeletal_animation.h"

class AnimationScene {
    Model custom{};
    Model reference{};
    ModelAnimation* clips = nullptr;
    int clipCount = 0;
    int selected = 0;
    float frame = 0;
    bool ready = false;
    SkeletalAnimation player;
public:
    AnimationScene() = default;
    AnimationScene(const AnimationScene&) = delete;
    AnimationScene& operator=(const AnimationScene&) = delete;
    ~AnimationScene();
    void Open();
    void Update(float dt, int clipStep);
    void Draw() const;
};
