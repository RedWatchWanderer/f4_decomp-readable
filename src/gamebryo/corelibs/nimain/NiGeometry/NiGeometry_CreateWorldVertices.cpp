#include "f4_common.h"

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct SceneHeap {};

inline void* operator new[](size_t bytes, SceneHeap)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

struct Point3
{
    float x;
    float y;
    float z;
};

struct SceneTransform
{
    float rotation[3][4];
    Point3 translation;
    float scale;
};

struct SceneBound
{
    Point3 center;
    float radius;
};

struct VertexData
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t objectFlags;
    uint16_t vertexCount;
    uint16_t activeVertexCount;
    SceneBound bounds;
    uint64_t vertexFlags;
    const Point3* vertices;
};

struct SceneGeometry
{
    const void* dispatch;
    uint32_t referenceCount;
    const char* name;
    void* controllers;
    void* extraData;
    void* parent;
    SceneTransform local;
    SceneTransform world;
    SceneBound worldBound;
    SceneTransform previousWorld;
    void* collisionObject;
    uint64_t flags;
    void* rendererState;
    uint64_t vertexDescription;
    void* shaderProperty;
    void* alphaProperty;
    const VertexData* data;

    Point3* NiGeometry_CreateWorldVertices() const;
};

void NiTransform_TransformPoints(const SceneTransform& transform, uint16_t count,
                   const Point3* vertices, Point3* transformed);

Point3* SceneGeometry::NiGeometry_CreateWorldVertices() const
{
    const uint16_t count = data->vertexCount;
    if (!count)
        return 0;

    const SceneHeap heap;
    Point3* transformed = new (heap) Point3[count];
    NiTransform_TransformPoints(world, data->vertexCount, data->vertices, transformed);
    return transformed;
}
