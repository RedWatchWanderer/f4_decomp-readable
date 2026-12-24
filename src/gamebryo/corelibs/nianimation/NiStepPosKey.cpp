// Functions of gamebryo/corelibs/nianimation/NiStepPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c512f0
namespace ns_NiStepPosKey_RegisterLoader {
typedef void (*HandlerFunction)();

extern bool bRegistered_NiStepPosKey;
extern uint8_t NiAnimationKey_ms_keysizes_11;
extern HandlerFunction NiAnimationKey_ms_loaders_11;
extern HandlerFunction NiAnimationKey_ms_saves_11;
extern HandlerFunction NiAnimationKey_ms_copies_11;
extern HandlerFunction NiAnimationKey_ms_arrays_11;
extern HandlerFunction NiAnimationKey_ms_deletes_11;
extern HandlerFunction NiAnimationKey_ms_curves_11;
extern HandlerFunction NiAnimationKey_ms_interps_11;
extern HandlerFunction NiAnimationKey_ms_interpd1s_11;
extern HandlerFunction NiAnimationKey_ms_interpd2s_11;
extern HandlerFunction NiAnimationKey_ms_equals_11;
extern HandlerFunction NiAnimationKey_ms_fillderived_11;
extern HandlerFunction NiAnimationKey_ms_inserts_11;

void NiStepPosKey_CreateFromStream();
void NiStepPosKey_SaveToStream();
void NiStepPosKey_Copy_address();
void NiStepPosKey_CreateArray();
void NiStepPosKey_DeleteArray();
void NiStepPosKey_ComputeMaxCurvature_address();
void NiStepPosKey_Interpolate();
void NiStepPosKey_InterpolateD1();
void NiStepPosKey_InterpolateD2();
void NiStepPosKey_Equal_address();
void NiStepPosKey_FillDerivedVals_address();
void NiStepPosKey_Insert();

// Installs this module's handlers into the dispatch table once; returns 0 when already installed.
int NiStepPosKey_RegisterLoader()
{
    if (bRegistered_NiStepPosKey)
        return 0;
    bRegistered_NiStepPosKey = true;
    NiAnimationKey_ms_keysizes_11 = 0x10;
    NiAnimationKey_ms_loaders_11 = NiStepPosKey_CreateFromStream;
    NiAnimationKey_ms_saves_11 = NiStepPosKey_SaveToStream;
    NiAnimationKey_ms_copies_11 = NiStepPosKey_Copy_address;
    NiAnimationKey_ms_arrays_11 = NiStepPosKey_CreateArray;
    NiAnimationKey_ms_deletes_11 = NiStepPosKey_DeleteArray;
    NiAnimationKey_ms_curves_11 = NiStepPosKey_ComputeMaxCurvature_address;
    NiAnimationKey_ms_interps_11 = NiStepPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_11 = NiStepPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_11 = NiStepPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_11 = NiStepPosKey_Equal_address;
    NiAnimationKey_ms_fillderived_11 = NiStepPosKey_FillDerivedVals_address;
    NiAnimationKey_ms_inserts_11 = NiStepPosKey_Insert;
    return 1;
}
}   // namespace ns_NiStepPosKey_RegisterLoader

// @f4 0x141c513c0
namespace ns_NiStepPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern char NiStepPosKey_ComputeMaxCurvature_address[];
extern void* NiAnimationKey_ms_interps[];
extern char NiStepPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiStepPosKey_InterpolateD1[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiStepPosKey_InterpolateD2[];
extern void* NiAnimationKey_ms_equals[];
extern char NiStepPosKey_Equal_address[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiStepPosKey_FillDerivedVals_address[];
extern void* NiAnimationKey_ms_inserts[];
void NiStepPosKey_Insert();

void NiStepPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_ComputeMaxCurvature_address;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_Equal_address;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_FillDerivedVals_address;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiStepPosKey_Insert;
}
}   // namespace ns_NiStepPosKey_RegisterSupportedFunctions

// @f4 0x141c51550
namespace ns_NiStepPosKey_SaveToStream {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void NiPosKey_SaveBinary(void* object, void* element);

void NiStepPosKey_SaveToStream(void* object, Element* elements, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Element* current = elements;

    do
    {
        NiPosKey_SaveBinary(object, current);
        ++current;
    } while (--remaining);
}
}   // namespace ns_NiStepPosKey_SaveToStream

// @f4 0x141c515b0
namespace ns_NiStepPosKey_Copy {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiStepPosKey_Copy(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace ns_NiStepPosKey_Copy

// @f4 0x141c51670
namespace ns_NiStepPosKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepPosKey_DeleteArray(void* apArg1)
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
}   // namespace ns_NiStepPosKey_DeleteArray

// @f4 0x141c518a0
namespace ns_NiStepPosKey_ComputeMaxCurvature {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiStepPosKey_ComputeMaxCurvature()
{
    return 0.0f;
}
}   // namespace ns_NiStepPosKey_ComputeMaxCurvature

// @f4 0x141c518f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiStepPosKey_InterpolateD1 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiStepPosKey : public NiPosKey
{
protected:
    static void InterpolateD1(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD1 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepPosKey::InterpolateD1(float /*fraction*/, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    *static_cast<NiPoint3*>(result) = static_cast<const NiStepPosKey*>(startKey)->position - static_cast<const NiStepPosKey*>(endKey)->position;
}
}   // namespace ns_NiStepPosKey_InterpolateD1
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c51930
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiStepPosKey_InterpolateD2 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiStepPosKey : public NiPosKey
{
protected:
    static void InterpolateD2(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD2 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepPosKey::InterpolateD2(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace ns_NiStepPosKey_InterpolateD2
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c51970
namespace ns_NiStepPosKeyautoloader_ctor {
extern int NiStepPosKeyautoloaderresult;
int NiStepPosKey_RegisterLoader(void*);

void* NiStepPosKeyautoloader_ctor(void* apArg1)
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiStepPosKeyautoloader_ctor

// @f4 0x141c519a0
namespace ns_NiStepPosKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepPosKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_NiStepPosKey_vector_deleting_dtor

// @f4 0x141c51a30
namespace ns_NiStepPosKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosKey_Equal();

void NiStepPosKey_Equal(void)
{
    NiPosKey_Equal();
    return;
}
}   // namespace ns_NiStepPosKey_Equal

// @f4 0x141c51a40
namespace ns_NiStepPosKey_FillDerivedVals {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiStepPosKey_FillDerivedVals()
{
}
}   // namespace ns_NiStepPosKey_FillDerivedVals

// @f4 0x142af2190
namespace ns_init_theNiStepPosKeyautoloader {
extern uint32_t NiStepPosKeyautoloaderresult;
uint32_t NiStepPosKey_RegisterLoader();

void init_theNiStepPosKeyautoloader()
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiStepPosKeyautoloader
