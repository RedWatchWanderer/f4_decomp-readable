// Functions of gamebryo/corelibs/nianimation/NiLinPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiPoint3.h"
#include <new>

// @f4 0x141c4eff0
namespace ns_NiLinPosKey_RegisterLoader {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 NiLinPosKey_CreateFromStream(void); // NiLinPosKey::CreateFromStream
__int64 NiLinPosKey_SaveToStream(void); // NiLinPosKey::SaveToStream
__int64 NiLinPosKey_Copy(void); // NiLinPosKey::Copy
__int64 NiLinPosKey_CreateArray(void); // NiLinPosKey::CreateArray
__int64 NiLinPosKey_DeleteArray(void); // NiLinPosKey::DeleteArray
__int64 NiLinPosKey_ComputeMaxCurvature(void); // NiLinPosKey::ComputeMaxCurvature
__int64 NiLinPosKey_Interpolate(void); // NiLinPosKey::Interpolate
__int64 NiLinPosKey_InterpolateD1(void); // NiLinPosKey::InterpolateD1
__int64 NiLinPosKey_InterpolateD2(void); // NiLinPosKey::InterpolateD2
__int64 NiLinPosKey_Equal(void); // NiLinPosKey::Equal
__int64 NiLinPosKey_FillDerivedVals(void); // NiLinPosKey::FillDerivedVals
__int64 NiLinPosKey_Insert(void); // NiLinPosKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 NiAnimationKey_ms_loaders_7;
extern unsigned __int64 NiAnimationKey_ms_curves_7;
extern unsigned __int64 NiAnimationKey_ms_interps_7;
extern unsigned __int64 NiAnimationKey_ms_interpd1s_7;
extern unsigned __int64 NiAnimationKey_ms_interpd2s_7;
extern unsigned __int64 NiAnimationKey_ms_equals_7;
extern unsigned __int64 NiAnimationKey_ms_copies_7;
extern unsigned __int64 NiAnimationKey_ms_arrays_7;
extern unsigned __int64 NiAnimationKey_ms_deletes_7;
extern unsigned __int64 NiAnimationKey_ms_inserts_7;
extern unsigned __int64 NiAnimationKey_ms_saves_7;
extern unsigned __int64 NiAnimationKey_ms_fillderived_7;
extern unsigned char NiAnimationKey_ms_keysizes_7;
extern unsigned char bRegistered_NiLinPosKey;

// NiLinPosKey::RegisterLoader // src: PDB 1.10.155
__int64 NiLinPosKey_RegisterLoader(void)
{
    if (bRegistered_NiLinPosKey)
        return 0;
    bRegistered_NiLinPosKey = 1;
    NiAnimationKey_ms_keysizes_7 = 16;
    NiAnimationKey_ms_loaders_7 = (__int64)NiLinPosKey_CreateFromStream;
    NiAnimationKey_ms_saves_7 = (__int64)NiLinPosKey_SaveToStream;
    NiAnimationKey_ms_copies_7 = (__int64)NiLinPosKey_Copy;
    NiAnimationKey_ms_arrays_7 = (__int64)NiLinPosKey_CreateArray;
    NiAnimationKey_ms_deletes_7 = (__int64)NiLinPosKey_DeleteArray;
    NiAnimationKey_ms_curves_7 = (__int64)NiLinPosKey_ComputeMaxCurvature;
    NiAnimationKey_ms_interps_7 = (__int64)NiLinPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_7 = (__int64)NiLinPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_7 = (__int64)NiLinPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_7 = (__int64)NiLinPosKey_Equal;
    NiAnimationKey_ms_fillderived_7 = (__int64)NiLinPosKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_7 = (__int64)NiLinPosKey_Insert;
    return 1;
}
}   // namespace ns_NiLinPosKey_RegisterLoader

// @f4 0x141c4f0c0
namespace ns_NiLinPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern char NiLinPosKey_ComputeMaxCurvature_address[];
extern void* NiAnimationKey_ms_interps[];
extern char NiLinPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiLinPosKey_InterpolateD1[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiLinPosKey_InterpolateD2[];
extern void* NiAnimationKey_ms_equals[];
extern char NiLinPosKey_Equal_address[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiLinPosKey_FillDerivedVals_address[];
extern void* NiAnimationKey_ms_inserts[];
void NiLinPosKey_Insert();

void NiLinPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_ComputeMaxCurvature_address;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_Equal_address;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_FillDerivedVals_address;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiLinPosKey_Insert;
}
}   // namespace ns_NiLinPosKey_RegisterSupportedFunctions

// @f4 0x141c4f250
namespace ns_NiLinPosKey_SaveToStream {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void NiPosKey_SaveBinary(void* object, void* element);

void NiLinPosKey_SaveToStream(void* object, Element* elements, uint32_t count)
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
}   // namespace ns_NiLinPosKey_SaveToStream

// @f4 0x141c4f2b0
namespace ns_NiLinPosKey_Copy {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiLinPosKey_Copy(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace ns_NiLinPosKey_Copy

// @f4 0x141c4f370
namespace ns_NiLinPosKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinPosKey_DeleteArray(void* apArg1)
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
}   // namespace ns_NiLinPosKey_DeleteArray

// @f4 0x141c4f5a0
namespace ns_NiLinPosKey_ComputeMaxCurvature {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiLinPosKey_ComputeMaxCurvature()
{
    return 0.0f;
}
}   // namespace ns_NiLinPosKey_ComputeMaxCurvature

// @f4 0x141c4f5b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiLinPosKey_Interpolate {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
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
class NiLinPosKey : public NiPosKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiLinPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    const NiPoint3& start = static_cast<const NiLinPosKey*>(startKey)->position;
    const NiPoint3& end = static_cast<const NiLinPosKey*>(endKey)->position;
    *static_cast<NiPoint3*>(result) = end * fraction + start * (1.0f - fraction);
}
}   // namespace ns_NiLinPosKey_Interpolate
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c4f610
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiLinPosKey_InterpolateD1 {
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
class NiLinPosKey : public NiPosKey
{
protected:
    static void InterpolateD1(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD1 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiLinPosKey::InterpolateD1(float /*fraction*/, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    *static_cast<NiPoint3*>(result) = static_cast<const NiLinPosKey*>(endKey)->position - static_cast<const NiLinPosKey*>(startKey)->position;
}
}   // namespace ns_NiLinPosKey_InterpolateD1
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c4f650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiLinPosKey_InterpolateD2 {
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
class NiLinPosKey : public NiPosKey
{
protected:
    static void InterpolateD2(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD2 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiLinPosKey::InterpolateD2(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace ns_NiLinPosKey_InterpolateD2
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c4f690
namespace ns_NiLinPosKeyautoloader_ctor {
extern int NiLinPosKeyautoloaderresult;
int NiLinPosKey_RegisterLoader(void*);

void* NiLinPosKeyautoloader_ctor(void* apArg1)
{
    NiLinPosKeyautoloaderresult = NiLinPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiLinPosKeyautoloader_ctor

// @f4 0x141c4f6c0
namespace ns_NiLinPosKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinPosKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_NiLinPosKey_vector_deleting_dtor

// @f4 0x141c4f750
namespace ns_NiLinPosKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosKey_Equal();

void NiLinPosKey_Equal(void)
{
    NiPosKey_Equal();
    return;
}
}   // namespace ns_NiLinPosKey_Equal

// @f4 0x141c4f760
namespace ns_NiLinPosKey_FillDerivedVals {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiLinPosKey_FillDerivedVals()
{
}
}   // namespace ns_NiLinPosKey_FillDerivedVals

// @f4 0x142af20a0
namespace ns_init_theNiLinPosKeyautoloader {
extern uint32_t NiLinPosKeyautoloaderresult;
uint32_t NiLinPosKey_RegisterLoader();

void init_theNiLinPosKeyautoloader()
{
    NiLinPosKeyautoloaderresult = NiLinPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiLinPosKeyautoloader
