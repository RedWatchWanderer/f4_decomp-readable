// Functions of gamebryo/corelibs/nianimation/NiStepFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x141c50c80
namespace ns_NiStepFloatKey_RegisterLoader {
typedef void (*Handler)();

extern bool bRegistered_NiStepFloatKey;
extern uint8_t NiAnimationKey_ms_keysizes_5;
extern Handler NiAnimationKey_ms_loaders_5;
extern Handler NiAnimationKey_ms_curves_5;
extern Handler NiAnimationKey_ms_interps_5;
extern Handler NiAnimationKey_ms_interpd1s_5;
extern Handler NiAnimationKey_ms_interpd2s_5;
extern Handler NiAnimationKey_ms_equals_5;
extern Handler NiAnimationKey_ms_copies_5;
extern Handler NiAnimationKey_ms_arrays_5;
extern Handler NiAnimationKey_ms_deletes_5;
extern Handler NiAnimationKey_ms_inserts_5;
extern Handler NiAnimationKey_ms_saves_5;
extern Handler NiAnimationKey_ms_fillderived_5;

void NiStepFloatKey_CreateFromStream();
void NiStepFloatKey_SaveToStream();
void NiStepFloatKey_Copy();
void NiStepFloatKey_CreateArray();
void NiStepFloatKey_DeleteArray();
void NiStepFloatKey_Interpolate();
void NiStepFloatKey_Equal();
void NiStepFloatKey_FillDerivedVals();
void NiStepFloatKey_Insert();

// Fills the handler table once; returns 1 on the first call and 0 afterwards.
int NiStepFloatKey_RegisterLoader()
{
    if (bRegistered_NiStepFloatKey)
        return 0;
    bRegistered_NiStepFloatKey = true;
    NiAnimationKey_ms_loaders_5 = NiStepFloatKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_5 = 8;
    NiAnimationKey_ms_saves_5 = NiStepFloatKey_SaveToStream;
    NiAnimationKey_ms_curves_5 = 0;
    NiAnimationKey_ms_copies_5 = NiStepFloatKey_Copy;
    NiAnimationKey_ms_interpd1s_5 = 0;
    NiAnimationKey_ms_arrays_5 = NiStepFloatKey_CreateArray;
    NiAnimationKey_ms_interpd2s_5 = 0;
    NiAnimationKey_ms_deletes_5 = NiStepFloatKey_DeleteArray;
    NiAnimationKey_ms_interps_5 = NiStepFloatKey_Interpolate;
    NiAnimationKey_ms_equals_5 = NiStepFloatKey_Equal;
    NiAnimationKey_ms_fillderived_5 = NiStepFloatKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_5 = NiStepFloatKey_Insert;
    return 1;
}
}   // namespace ns_NiStepFloatKey_RegisterLoader

// @f4 0x141c50d40
namespace ns_NiStepFloatKey_RegisterSupportedFunctions {
extern "C" {
void NiStepFloatKey_Interpolate(void);
void NiStepFloatKey_Equal(void);
void NiStepFloatKey_FillDerivedVals(void);
void NiStepFloatKey_Insert(void);
extern void* NiAnimationKey_ms_interps[];
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_inserts[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiStepFloatKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiStepFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiStepFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiStepFloatKey_Insert;
}
}   // namespace ns_NiStepFloatKey_RegisterSupportedFunctions

// @f4 0x141c50ec0
namespace ns_NiStepFloatKey_SaveToStream {
void NiFloatKey_SaveBinary(void* self, void** e);
void ProcessElements(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiFloatKey_SaveBinary(self, p + i); }
}   // namespace ns_NiStepFloatKey_SaveToStream

// @f4 0x141c50f20
namespace ns_NiStepFloatKey_Copy {
void NiStepFloatKey_Copy(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace ns_NiStepFloatKey_Copy

// @f4 0x141c50fe0
namespace ns_NiStepFloatKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepFloatKey_DeleteArray(void* apArg1)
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
}   // namespace ns_NiStepFloatKey_DeleteArray

// @f4 0x141c511e0
namespace ns_NiStepFloatKey_Interpolate {
struct Entry { unsigned unknown; unsigned value; };
extern const float real_3f800000;

void NiStepFloatKey_Interpolate(float weight, const Entry* left, const Entry* right, unsigned* result)
{
    if (!(weight >= real_3f800000))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace ns_NiStepFloatKey_Interpolate

// @f4 0x141c51200
namespace ns_NiStepFloatKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatKey_Equal();

void NiStepFloatKey_Equal(void)
{
    NiFloatKey_Equal();
    return;
}
}   // namespace ns_NiStepFloatKey_Equal

// @f4 0x141c51210
namespace ns_NiStepFloatKey_FillDerivedVals {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiStepFloatKey_FillDerivedVals()
{
}
}   // namespace ns_NiStepFloatKey_FillDerivedVals

// @f4 0x141c51230
namespace ns_NiStepFloatKeyautoloader_ctor {
extern int NiStepFloatKeyautoloaderresult;
int NiStepFloatKey_RegisterLoader(void*);

void* NiStepFloatKeyautoloader_ctor(void* apArg1)
{
    NiStepFloatKeyautoloaderresult = NiStepFloatKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiStepFloatKeyautoloader_ctor

// @f4 0x141c51260
namespace ns_NiStepFloatKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepFloatKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_NiStepFloatKey_vector_deleting_dtor

// @f4 0x142af2170
namespace ns_init_theNiStepFloatKeyautoloader {
extern uint32_t NiStepFloatKeyautoloaderresult;
uint32_t NiStepFloatKey_RegisterLoader();

void init_theNiStepFloatKeyautoloader()
{
    NiStepFloatKeyautoloaderresult = NiStepFloatKey_RegisterLoader();
}
}   // namespace ns_init_theNiStepFloatKeyautoloader
