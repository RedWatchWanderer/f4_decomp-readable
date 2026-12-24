// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x141406a60
namespace ns_GameScript_mem_ObjectReference_GetHeadingAngle {
// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ICachedErrorMessage holding a C string.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const char* message;         // +0x08
    BSFixedString sCachedValue;  // +0x10
};

// TESObjectREFR orientation and location fields.  // src: PDB 1.10.155
struct TESObjectREFR
{
    char _pad0[0xc8];
    float angleZ;      // data.Angle.z, +0xc8
    char _pad1[4];
    float location[4]; // data.Location, +0xd0
};

// vftable of CachedErrorMessageImpl<char const *>.  // src: PDB 1.10.155
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char string_1247[];  // "Cannot get the heading angle to a None object"
extern const float real_43340000;   // 180.0
extern const float real_43b40000;   // 360.0
extern const float real_c3340000;   // -180.0
extern float RAD_TO_DEG_BGSTESObjectREFRBindings;         // RAD_TO_DEG

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);      // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);      // ICachedErrorMessage dtor
void BSFixedString_ctor_void(BSFixedString* apThis);           // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* apThis);           // BSFixedString dtor
float NiPoint3_GetZAngleFromVector(const __m128* apVector);         // NiPoint3::GetZAngleFromVector
float fmodf_2(float aValue, float aModulus);   // fmodf
}

// GameScript::`anonymous namespace'::mem_ObjectReference_GetHeadingAngle
// Returns the heading angle, in degrees, from one reference toward another.
// src: PC_PDB_2019 0x141406a60
extern "C" float mem_ObjectReference_GetHeadingAngle(
    IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectREFR* apSelf,
    TESObjectREFR* arg1)
{
    union {
        __m128 direction;
        CachedErrorMessage error;
    } local;

    TESObjectREFR* self = apSelf;
    unsigned int stackID = auiStackID;
    IVirtualMachine* vm = apVM;
    __m128 zeroVec = _mm_setzero_ps();
    float zero = _mm_cvtss_f32(zeroVec);

    if (arg1 != nullptr)
    {
        __m128 delta = _mm_sub_ps(_mm_load_ps(arg1->location), _mm_load_ps(apSelf->location));
        float dx = delta.m128_f32[0];
        float dy = delta.m128_f32[1];
        local.direction.m128_f32[0] = dx;
        local.direction.m128_f32[1] = dy;
        local.direction.m128_f32[2] = delta.m128_f32[2];
        if (dx == zero && dy == zero)
            return zero;

        float angle = NiPoint3_GetZAngleFromVector(&local.direction);
        float halfTurn = real_43340000;
        angle = angle - self->angleZ;
        angle = angle * RAD_TO_DEG_BGSTESObjectREFRBindings;
        if (angle > halfTurn)
            return fmodf_2(angle - real_c3340000, real_43b40000) - halfTurn;
        if (angle < real_c3340000)
            return fmodf_2(angle - real_c3340000, real_43b40000) + halfTurn;
        return angle;
    }

    BSScript_ICachedErrorMessage_ctor(&local.error);
    local.error.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    local.error.message = string_1247;
    BSFixedString_ctor_void(&local.error.sCachedValue);

    // PostCachedErrorToLogger lives at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))vm->__vftable[60])(
        vm, &local.error, stackID, 2);

    BSFixedString_dtor(&local.error.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&local.error);
    return zero;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetHeadingAngle
