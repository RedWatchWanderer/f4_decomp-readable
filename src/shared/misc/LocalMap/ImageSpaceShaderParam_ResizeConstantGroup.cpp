#include "f4_common.h"

// Private stand-in for the part of this parameter class this function touches.
struct ImageSpaceShaderParam {
    uint8_t unk00[0x30];
    float* pfVertexConstantGroup;   // +0x30
    int iVSize;                     // +0x38
    uint8_t unk3c[4];
    float* pfPixelConstantGroup;    // +0x40
    int iPSize;                     // +0x48
};

struct LocalMemoryManager { uint8_t unk00[0x100]; };
extern "C" LocalMemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* initFence);
extern "C" void MemoryManager_Deallocate(void* manager, void* ptr, bool value);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, int alignment, bool value);

inline bool NeedsInitState() { return MemoryManager_Instance_uiinitFence != 2; }
inline void LocalUpdateInitState()
{
    if (NeedsInitState())
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}
inline void LocalDeallocate(void* ptr)
{
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
inline void* operator new[](size_t size)
{
    LocalUpdateInitState();
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct TlsScope {
    uint32_t saved;
    TlsScope() : saved(etMemContextS) { etMemContextS = 0x1f; }
    ~TlsScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1401e0c80
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam* param, int aiVSize, int aiPSize)
{
    TlsScope scope;

    void* oldVertex = param->pfVertexConstantGroup;
    LocalUpdateInitState();
    LocalDeallocate(oldVertex);

    void* oldPixel = param->pfPixelConstantGroup;
    LocalUpdateInitState();
    LocalDeallocate(oldPixel);

    if (aiVSize > 0) {
        float* newPtr = new float[aiVSize * 4];
        param->iVSize = aiVSize;
        param->pfVertexConstantGroup = newPtr;
    }

    if (aiPSize > 0) {
        float* newPtr = new float[aiPSize * 4];
        param->iPSize = aiPSize;
        param->pfPixelConstantGroup = newPtr;
    }

}
