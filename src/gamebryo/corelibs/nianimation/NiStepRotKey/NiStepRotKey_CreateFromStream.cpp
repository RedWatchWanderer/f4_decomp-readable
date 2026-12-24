#include "f4_common.h"

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct NiQuaternion;
void NiQuaternion_ctor(NiQuaternion* quaternion, float w, float x, float y, float z);

// A rotation.  src: modding community (NiQuaternion)
struct NiQuaternion {
    NiQuaternion(float w, float x, float y, float z) { NiQuaternion_ctor(this, w, x, y, z); }

    float w;
    float x;
    float y;
    float z;
};

struct BoneOwner;

struct BoneWeight {
    BoneWeight() : weight(-1.0f), rotation(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~BoneWeight();

    void NiRotKey_LoadBinary(BoneOwner* owner);

    float weight;
    NiQuaternion rotation;
};

// Allocates count bone weights and binds each to owner.
BoneWeight* NiStepRotKey_CreateFromStream(BoneOwner* owner, uint32_t count) {
    BoneWeight* weights = new BoneWeight[count];
    for (uint32_t i = 0; i < count; ++i) {
        weights[i].NiRotKey_LoadBinary(owner);
    }
    return weights;
}
