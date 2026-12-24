// Functions of gamebryo/corelibs/nianimation/NiStepRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c51a50
namespace ns_NiStepRotKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_17)();
extern void* NiAnimationKey_ms_curves_17;
extern void (*NiAnimationKey_ms_interps_17)();
extern void* NiAnimationKey_ms_interpd1s_17;
extern void* NiAnimationKey_ms_interpd2s_17;
extern void (*NiAnimationKey_ms_equals_17)();
extern void (*NiAnimationKey_ms_copies_17)();
extern void (*NiAnimationKey_ms_arrays_17)();
extern void (*NiAnimationKey_ms_deletes_17)();
extern void (*NiAnimationKey_ms_inserts_17)();
extern void (*NiAnimationKey_ms_saves_17)();
extern void (*NiAnimationKey_ms_fillderived_17)();
extern uint8_t NiAnimationKey_ms_keysizes_17;
extern bool bRegistered_NiStepRotKey;

void NiStepRotKey_CreateFromStream();
void NiStepRotKey_SaveToStream();
void NiStepRotKey_Copy();
void NiStepRotKey_CreateArray();
void NiStepRotKey_DeleteArray();
void NiStepRotKey_Insert();
void NiStepRotKey_Interpolate();
void NiStepRotKey_FillDerivedVals();
void NiStepRotKey_Equal();

uint32_t NiStepRotKey_RegisterLoader()
{
    if (bRegistered_NiStepRotKey) {
        return 0;
    }
    bRegistered_NiStepRotKey = true;
    NiAnimationKey_ms_loaders_17 = NiStepRotKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_17 = 20;
    NiAnimationKey_ms_saves_17 = NiStepRotKey_SaveToStream;
    NiAnimationKey_ms_curves_17 = 0;
    NiAnimationKey_ms_copies_17 = NiStepRotKey_Copy;
    NiAnimationKey_ms_interpd1s_17 = 0;
    NiAnimationKey_ms_arrays_17 = NiStepRotKey_CreateArray;
    NiAnimationKey_ms_interpd2s_17 = 0;
    NiAnimationKey_ms_deletes_17 = NiStepRotKey_DeleteArray;
    NiAnimationKey_ms_interps_17 = NiStepRotKey_Interpolate;
    NiAnimationKey_ms_equals_17 = NiStepRotKey_Equal;
    NiAnimationKey_ms_fillderived_17 = NiStepRotKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_17 = NiStepRotKey_Insert;
    return 1;
}
}   // namespace ns_NiStepRotKey_RegisterLoader

// @f4 0x141c51b10
namespace ns_NiStepRotKey_RegisterSupportedFunctions {
// Fills one cell of the dispatch tables (indexed by two kinds, six columns per row): three handlers are set and
// three slots are cleared.
typedef void (*Handler)();

void NiStepRotKey_Interpolate();
void NiStepRotKey_Equal();
void NiStepRotKey_FillDerivedVals();
void NiStepRotKey_Insert();

extern Handler NiAnimationKey_ms_interps[][6];
extern Handler NiAnimationKey_ms_curves[][6];
extern Handler NiAnimationKey_ms_equals[][6];
extern Handler NiAnimationKey_ms_interpd1s[][6];
extern Handler NiAnimationKey_ms_fillderived[][6];
extern Handler NiAnimationKey_ms_interpd2s[][6];
extern Handler NiAnimationKey_ms_inserts[][6];

void NiStepRotKey_RegisterSupportedFunctions(int a_row, int a_column)
{
	NiAnimationKey_ms_interps[a_row][a_column] = NiStepRotKey_Interpolate;
	NiAnimationKey_ms_curves[a_row][a_column] = 0;
	NiAnimationKey_ms_equals[a_row][a_column] = NiStepRotKey_Equal;
	NiAnimationKey_ms_interpd1s[a_row][a_column] = 0;
	NiAnimationKey_ms_fillderived[a_row][a_column] = NiStepRotKey_FillDerivedVals;
	NiAnimationKey_ms_interpd2s[a_row][a_column] = 0;
	NiAnimationKey_ms_inserts[a_row][a_column] = NiStepRotKey_Insert;
}
}   // namespace ns_NiStepRotKey_RegisterSupportedFunctions

// @f4 0x141c51ca0
namespace ns_NiStepRotKey_SaveToStream {
struct Element20 { uint32_t v[5]; };
void NiRotKey_SaveBinary(void* self, Element20* e);
void ProcessElements(void* self, Element20* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiRotKey_SaveBinary(self, p + i); }
}   // namespace ns_NiStepRotKey_SaveToStream

// @f4 0x141c51d00
namespace ns_NiStepRotKey_Copy {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepRotKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace ns_NiStepRotKey_Copy

// @f4 0x141c51e00
namespace ns_NiStepRotKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepRotKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}
}   // namespace ns_NiStepRotKey_DeleteArray

// @f4 0x141c520f0
namespace ns_NiStepRotKey_FillDerivedVals {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_FillDerivedVals();

void NiStepRotKey_FillDerivedVals(void)
{
    NiRotKey_FillDerivedVals();
    return;
}
}   // namespace ns_NiStepRotKey_FillDerivedVals

// @f4 0x141c52100
namespace ns_NiStepRotKey_ctor {
// NiStepRotKey_ctor: resets a keyed value: time -1 and all four components zero. Returns it.

struct Float4Value
{
    void NiQuaternion_ctor(float a_x, float a_y, float a_z, float a_w);

    float x;
    float y;
    float z;
    float w;
};

struct TimedFloat4
{
    TimedFloat4* NiStepRotKey_ctor();

    float time;
    Float4Value value;
};

TimedFloat4* TimedFloat4::NiStepRotKey_ctor()
{
    time = -1.0f;
    value.NiQuaternion_ctor(0.0f, 0.0f, 0.0f, 0.0f);
    return this;
}
}   // namespace ns_NiStepRotKey_ctor

// @f4 0x141c52130
namespace ns_NiStepRotKeyautoloader_ctor {
extern int NiStepRotKeyautoloaderresult;
int NiStepRotKey_RegisterLoader(void*);

void* NiStepRotKeyautoloader_ctor(void* apArg1)
{
    NiStepRotKeyautoloaderresult = NiStepRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiStepRotKeyautoloader_ctor

// @f4 0x141c52160
namespace ns_NiStepRotKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepRotKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiStepRotKey_vector_deleting_dtor

// @f4 0x141c521f0
namespace ns_NiStepRotKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_Equal();

void NiStepRotKey_Equal(void)
{
    NiRotKey_Equal();
    return;
}
}   // namespace ns_NiStepRotKey_Equal

// @f4 0x142af2200
namespace ns_init_theNiStepRotKeyautoloader {
extern uint32_t NiStepRotKeyautoloaderresult;
uint32_t NiStepRotKey_RegisterLoader();

void init_theNiStepRotKeyautoloader()
{
    NiStepRotKeyautoloaderresult = NiStepRotKey_RegisterLoader();
}
}   // namespace ns_init_theNiStepRotKeyautoloader
