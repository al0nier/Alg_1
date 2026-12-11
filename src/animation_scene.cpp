#include "animation_scene.h"
#include <cmath>

AnimationScene::~AnimationScene() {
    if (clips) UnloadModelAnimations(clips, clipCount);
    if (custom.materials) UnloadModel(custom);
    if (reference.materials) UnloadModel(reference);
}

void AnimationScene::Open() {
    const char* path = "resources/robot.glb";
    if (!custom.materials && FileExists(path)) {
        custom = LoadModel(path);
        reference = LoadModel(path);
        clips = LoadModelAnimations(path, &clipCount);
        ready = IsModelValid(custom) && IsModelValid(reference) && clips && clipCount > 0 &&
            custom.skeleton.boneCount > 0 && custom.skeleton.bones && custom.skeleton.bindPose &&
            custom.boneMatrices && reference.boneMatrices && reference.currentPose;
        for (int i = 0; ready && i < clipCount; ++i)
            ready = IsModelAnimationValid(custom, clips[i]) && clips[i].keyframeCount > 0 && clips[i].keyframePoses;
        for (unsigned int i = 0; ready && i < custom.skeleton.boneCount; ++i)
            ready = custom.skeleton.bones[i].parent < (int)i;

        for (int i = 0; i < custom.materialCount; ++i) {
            Color& color = custom.materials[i].maps[MATERIAL_MAP_ALBEDO].color;
            if (color.r > 2 * color.b && color.r > color.g) color = SKYBLUE;
        }
    }
    if (!ready) return;
    selected = 0;
    frame = 0;
    player.SetClip(custom.skeleton, clips[selected]);
}

void AnimationScene::Update(float dt, int clipStep) {
    if (!ready) return;
    if (clipStep != 0) {
        selected = (selected + clipStep + clipCount) % clipCount;
        player.SetClip(custom.skeleton, clips[selected]);
        frame = 0;
    }
    const ModelAnimation& clip = clips[selected];
    if (clip.keyframeCount > 1)
        frame = std::fmod(frame + dt * 60.f, (float)(clip.keyframeCount - 1));
    else frame = 0;
    player.Apply(custom, frame);
    UpdateModelAnimation(reference, clip, frame);
}

void AnimationScene::Draw() const {
    if (!ready) {
        DrawText("anim_test: cannot load the model or clips from resources/robot.glb", 20, 340, 20, RED);
        return;
    }
    Camera3D camera = { { 0, 4.7f, 13.5f }, { 0, 2.7f, 0 }, { 0, 1, 0 }, 40, CAMERA_PERSPECTIVE };
    BeginMode3D(camera);
    DrawGrid(16, 1);
    DrawModel(custom, { -2, 0, 0 }, 1, WHITE);
    DrawModel(reference, { 2, 0, 0 }, 1, WHITE);
    EndMode3D();
    DrawRectangle(0, GetScreenHeight() - 68, GetScreenWidth(), 68, Fade(BLACK, 0.65f));
    DrawText(TextFormat("anim_test  |  %s  |  Left / Right: clip", clips[selected].name),
        15, GetScreenHeight() - 58, 20, RAYWHITE);
    DrawText("Left: custom      Right: raylib", 15, GetScreenHeight() - 30, 20, RAYWHITE);
}
