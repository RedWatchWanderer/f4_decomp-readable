#include "f4_common.h"
#include "MemoryManager.h"

// The engine's heap.  src: modding community (MemoryManager)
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

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct BoneOwner;

struct BoneWeight {
    BoneWeight() : m_fTime(-1.0f), m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~BoneWeight();

    void NiRotKey_LoadBinary(BoneOwner* owner);

    float m_fTime;
    NiQuaternion m_quat;
};

// Allocates count bone weights and binds each to owner.
BoneWeight* NiStepRotKey_CreateFromStream(BoneOwner* stream, uint32_t uiNumKeys) {
    BoneWeight* pkStepRotKeys = new BoneWeight[uiNumKeys];
    for (uint32_t i = 0; i < uiNumKeys; ++i) {
        pkStepRotKeys[i].NiRotKey_LoadBinary(stream);
    }
    return pkStepRotKeys;
}
