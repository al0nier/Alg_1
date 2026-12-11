#include "skeletal_animation.h"
#include "raymath.h"

static Matrix PoseMatrix(const Transform& pose) {
    Matrix scale = MatrixScale(pose.scale.x, pose.scale.y, pose.scale.z);
    Matrix rotation = QuaternionToMatrix(pose.rotation);
    Matrix move = MatrixTranslate(pose.translation.x, pose.translation.y, pose.translation.z);
    return MatrixMultiply(MatrixMultiply(scale, rotation), move);
}

static Transform RelativeToParent(const Transform& child, const Transform& parent) {
    Quaternion inverse = QuaternionInvert(parent.rotation);
    Vector3 offset = Vector3Subtract(child.translation, parent.translation);
    Transform local;
    local.translation = Vector3Divide(Vector3RotateByQuaternion(offset, inverse), parent.scale);
    local.rotation = QuaternionNormalize(QuaternionMultiply(inverse, child.rotation));
    local.scale = Vector3Divide(child.scale, parent.scale);
    return local;
}

void SkeletalAnimation::SetClip(const ModelSkeleton& skeleton, const ModelAnimation& clip) {
    int count = skeleton.boneCount;
    inverseBind.resize(count);
    globalPose.resize(count);
    normalMatrices.resize(count);
    for (int bone = 0; bone < count; ++bone)
        inverseBind[bone] = MatrixInvert(PoseMatrix(skeleton.bindPose[bone]));

    localFrames.resize(clip.keyframeCount);
    for (int frame = 0; frame < clip.keyframeCount; ++frame) {
        localFrames[frame].resize(count);
        const Transform* pose = clip.keyframePoses[frame];
        for (int bone = 0; bone < count; ++bone) {
            int parent = skeleton.bones[bone].parent;
            if (parent < 0) localFrames[frame][bone] = pose[bone];
            else localFrames[frame][bone] = RelativeToParent(pose[bone], pose[parent]);
        }
    }
}

void SkeletalAnimation::Apply(Model& model, float frame) {
    int first = (int)frame;
    int next = (first + 1) % localFrames.size();
    float t = frame - first;
    for (unsigned int bone = 0; bone < model.skeleton.boneCount; ++bone) {
        const Transform& a = localFrames[first][bone];
        const Transform& b = localFrames[next][bone];
        Transform local;
        local.translation = Vector3Lerp(a.translation, b.translation, t);
        local.rotation = QuaternionSlerp(a.rotation, b.rotation, t);
        local.scale = Vector3Lerp(a.scale, b.scale, t);

        int parent = model.skeleton.bones[bone].parent;
        globalPose[bone] = PoseMatrix(local);
        if (parent >= 0) 
            globalPose[bone] = MatrixMultiply(globalPose[bone], globalPose[parent]);
        model.boneMatrices[bone] = MatrixMultiply(inverseBind[bone], globalPose[bone]);
        normalMatrices[bone] = MatrixTranspose(MatrixInvert(model.boneMatrices[bone]));
    }
    UpdateMeshes(model);
}

void SkeletalAnimation::UpdateMeshes(Model& model) const {
    for (int m = 0; m < model.meshCount; ++m) {
        Mesh& mesh = model.meshes[m];
        if (!mesh.boneWeights || !mesh.boneIndices || !mesh.animVertices) continue;
        bool hasNormals = mesh.normals && mesh.animNormals;
        for (int v = 0; v < mesh.vertexCount; ++v) {
            int i = 3 * v;
            Vector3 rest = { mesh.vertices[i], mesh.vertices[i+1], mesh.vertices[i+2] };
            Vector3 restNormal{};
            if (hasNormals) restNormal = { mesh.normals[i], mesh.normals[i+1], mesh.normals[i+2] };
            Vector3 position{}, normal{};
            for (int j = 0; j < 4; ++j) {
                int slot = 4 * v + j;
                float weight = mesh.boneWeights[slot];
                if (weight == 0) continue;
                int bone = mesh.boneIndices[slot];
                Vector3 p = Vector3Transform(rest, model.boneMatrices[bone]);
                position = Vector3Add(position, Vector3Scale(p, weight));
                if (hasNormals) {
                    Vector3 n = Vector3Transform(restNormal, normalMatrices[bone]);
                    normal = Vector3Add(normal, Vector3Scale(n, weight));
                }
            }
            mesh.animVertices[i] = position.x;
            mesh.animVertices[i+1] = position.y;
            mesh.animVertices[i+2] = position.z;
            if (hasNormals) {
                normal = Vector3Normalize(normal);
                mesh.animNormals[i] = normal.x;
                mesh.animNormals[i+1] = normal.y;
                mesh.animNormals[i+2] = normal.z;
            }
        }
        int bytes = mesh.vertexCount * 3 * sizeof(float);
        UpdateMeshBuffer(mesh, SHADER_LOC_VERTEX_POSITION, mesh.animVertices, bytes, 0);
        if (hasNormals) UpdateMeshBuffer(mesh, SHADER_LOC_VERTEX_NORMAL, mesh.animNormals, bytes, 0);
    }
}
