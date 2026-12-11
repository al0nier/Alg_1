#pragma once
#include "raylib.h"
#include <vector>

class SkeletalAnimation {
    std::vector<std::vector<Transform>> localFrames;
    std::vector<Matrix> inverseBind;
    std::vector<Matrix> globalPose;
    std::vector<Matrix> normalMatrices;

    void UpdateMeshes(Model& model) const;
public:
    void SetClip(const ModelSkeleton& skeleton, const ModelAnimation& clip);
    void Apply(Model& model, float frame);
};
