#include "f4_common.h"

namespace {

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct LocalMemoryManager {
};

struct LocalResult {
    uint32_t iActionValue;
    float Location_x;
    float Location_y;
    float Location_z;
    unsigned int fTimeStamp;
    unsigned int hRef;


    LocalResult() : fTimeStamp(0xff7fffff) {
        hRef = 0;
        iActionValue = 0;
        Location_x = NiPoint3_ZERO;
        Location_y = NiPoint3_ZERO_y;
        (&Location_z)[0] = NiPoint3_ZERO_z;
        fTimeStamp = 0xff7fffff;
        hRef = BSUntypedPointerHandle_21_5_hNull;
    }
};

struct Holder {
    uint8_t unk00[0x4b8];
    LocalResult* pActorsGeneratedDetectionEvent;
};

struct Self {
    uint8_t unk00[0x10];
    Holder* pHigh;
};

struct Arg3 {
    float x;
    float y;
    float z;
};

struct Extra {
    uint8_t unk00[0x28];
    uint32_t m_uiRefCount;
};


extern "C" void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned int* value, void* ref);
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);

}  // namespace

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 0x140e37ec0
void AIProcess_SetActorsDetectionEvent(Self* self, void* unused, Arg3* arLocation, int aiSoundLevel, Extra* apRef)
{
    Holder* holder = self->pHigh;
    if (holder == 0)
        return;

    LocalResult* result = holder->pActorsGeneratedDetectionEvent;
    if (result == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        result = mem ? new (mem) LocalResult() : 0;
    }

    result->iActionValue = aiSoundLevel;
    result->Location_x = arLocation->x;
    result->Location_y = arLocation->y;
    result->Location_z = arLocation->z;

    unsigned int value;
    *(float*)&value = AITimer_fTimer;
    result->fTimeStamp = value;

    if (apRef != 0 && (apRef->m_uiRefCount & 0x3ff) == 0)
        result->hRef = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((unsigned int*)&value, apRef);
        result->hRef = value;
    }

    self->pHigh->pActorsGeneratedDetectionEvent = result;
}
