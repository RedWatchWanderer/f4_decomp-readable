#include "f4_common.h"

// Private stand-in for the part of this parameter class this function touches.
struct ImageSpaceShaderParam1401e0c80 {
    uint8_t unk00[0x30];
    float* pfVertexConstantGroup;   // +0x30
    int iVSize;                     // +0x38
    uint8_t unk3c[4];
    float* pfPixelConstantGroup;    // +0x40
    int iPSize;                     // +0x48
};

struct MemoryManager1401e0c80 { uint8_t unk00[0x100]; };
extern "C" MemoryManager1401e0c80 MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* initFence);
extern "C" void MemoryManager_Deallocate(void* manager, void* ptr, bool value);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, int alignment, bool value);

inline bool NeedsInitState1401e0c80() { return MemoryManager_Instance_uiinitFence != 2; }
inline void UpdateInitState1401e0c80()
{
    if (NeedsInitState1401e0c80())
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}
inline void Deallocate1401e0c80(void* ptr)
{
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
inline void* operator new[](size_t size)
{
    UpdateInitState1401e0c80();
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct TlsScope1401e0c80 {
    uint32_t saved;
    TlsScope1401e0c80() : saved(etMemContextS_2) { etMemContextS_2 = 0x1f; }
    ~TlsScope1401e0c80() { etMemContextS_2 = saved; }
};

// src: PC_PDB_2019 0x1401e0c80
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam1401e0c80* param, int aiVSize, int aiPSize)
{
    TlsScope1401e0c80 scope;

    void* oldVertex = param->pfVertexConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldVertex);

    void* oldPixel = param->pfPixelConstantGroup;
    UpdateInitState1401e0c80();
    Deallocate1401e0c80(oldPixel);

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
