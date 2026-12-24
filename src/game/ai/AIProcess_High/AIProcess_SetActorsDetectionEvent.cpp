#include "f4_common.h"

namespace {

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct MemoryManager_140e37ec0 {
};

struct Result_140e37ec0 {
    uint32_t unk00;
    float unk04;
    float unk08;
    float unk0c;
    unsigned int unk10;
    unsigned int unk14;


    Result_140e37ec0() : unk10(0xff7fffff) {
        unk14 = 0;
        unk00 = 0;
        unk04 = NiPoint3_ZERO_2;
        unk08 = NiPoint3_ZERO_y;
        (&unk0c)[0] = NiPoint3_ZERO_z;
        unk10 = 0xff7fffff;
        unk14 = BSUntypedPointerHandle_21_5_hNull;
    }
};

struct Holder_140e37ec0 {
    uint8_t unk00[0x4b8];
    Result_140e37ec0* result;
};

struct Self_140e37ec0 {
    uint8_t unk00[0x10];
    Holder_140e37ec0* holder;
};

struct Arg3_140e37ec0 {
    float unk00;
    float unk04;
    float unk08;
};

struct Extra_140e37ec0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};


extern "C" void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned int* value, void* ref);
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);

}  // namespace

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 0x140e37ec0
void AIProcess_SetActorsDetectionEvent(Self_140e37ec0* self, void* unused, Arg3_140e37ec0* arg3, uint32_t arg4, Extra_140e37ec0* arg5)
{
    Holder_140e37ec0* holder = self->holder;
    if (holder == 0)
        return;

    Result_140e37ec0* result = holder->result;
    if (result == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        result = mem ? new (mem) Result_140e37ec0() : 0;
    }

    result->unk00 = arg4;
    result->unk04 = arg3->unk00;
    result->unk08 = arg3->unk04;
    result->unk0c = arg3->unk08;

    unsigned int value;
    *(float*)&value = AITimer_fTimer;
    result->unk10 = value;

    if (arg5 != 0 && (arg5->unk28 & 0x3ff) == 0)
        result->unk14 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((unsigned int*)&value, arg5);
        result->unk14 = value;
    }

    self->holder->result = result;
}
