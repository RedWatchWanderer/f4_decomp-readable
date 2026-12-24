// Functions of game/magic/AbsorbEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142a93f80
namespace ns_init_DEG_15_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float real_41700000;
extern float DEG_15_AbsorbEffect;

void init_DEG_15_AbsorbEffect()
{
	DEG_15_AbsorbEffect = real_41700000 * DEG_1_AbsorbEffect;
}
}   // namespace ns_init_DEG_15_AbsorbEffect

// @f4 0x142a93fa0
namespace ns_init_DEG_1_AbsorbEffect {
extern float DEG_TO_RAD_AbsorbEffect;
extern float DEG_1_AbsorbEffect;

void init_DEG_1_AbsorbEffect()
{
    DEG_1_AbsorbEffect = DEG_TO_RAD_AbsorbEffect;
}
}   // namespace ns_init_DEG_1_AbsorbEffect

// @f4 0x142a93fc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect {
extern unsigned char EmptyIdentifierSC_AbsorbEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AbsorbEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect

// @f4 0x142a93fd0
namespace ns_init_absorbRegistrar {
// Registrar instance for the ABSORB active effect. // src: PDB 1.10.155
extern unsigned char absorbRegistrar[];

// AbsorbEffect::Instantiate // src: PDB 1.10.155
extern void AbsorbEffect_Instantiate();

// ValueModifierEffect::CheckTarget // src: PDB 1.10.155
extern void ValueModifierEffect_CheckTarget();

typedef void (*EffectCallback)();

// ActiveEffectFactory::AutoAERegistrar::AutoAERegistrar // src: PDB 1.10.155
extern void* ActiveEffectFactory_AutoAERegistrar_ctor(void* registrar, int effectId,
                           EffectCallback instantiate, void* unused,
                           EffectCallback checkTarget);

// Dynamic initializer for the ABSORB effect registrar. // src: PDB 1.10.155
void* init_absorbRegistrar()
{
    return ActiveEffectFactory_AutoAERegistrar_ctor(&absorbRegistrar, 4, AbsorbEffect_Instantiate, nullptr,
                         ValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_absorbRegistrar

// @f4 0x142a94000
namespace ns_init_bhkConvert_fBS2HkScaleSC_AbsorbEffect {
extern float fHk2BSScaleSC_AbsorbEffect;
extern float fBS2HkScaleSC_AbsorbEffect;

float init_bhkConvert_fBS2HkScaleSC_AbsorbEffect()
{
    fBS2HkScaleSC_AbsorbEffect = 1.0f / fHk2BSScaleSC_AbsorbEffect;
    return 1.0f / fHk2BSScaleSC_AbsorbEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AbsorbEffect

// @f4 0x142a94020
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect {
extern float DEG_15_AbsorbEffect;
extern float fMaxAngleToConsiderForwardC_AbsorbEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect()
{
    fMaxAngleToConsiderForwardC_AbsorbEffect = DEG_15_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect

// @f4 0x142a94040
namespace ns_init_Movement_Constants_fSmallAngleS_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float fSmallAngleS_AbsorbEffect;

void init_Movement_Constants_fSmallAngleS_AbsorbEffect()
{
    fSmallAngleS_AbsorbEffect = DEG_1_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AbsorbEffect

// @f4 0x142a94060
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float fSmallAngleSpeedS_AbsorbEffect;

void init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect()
{
    fSmallAngleSpeedS_AbsorbEffect = DEG_1_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect

// @f4 0x142a94080
namespace ns_init_bhkConvert_vBS2HkScaleSC_AbsorbEffect {
extern float fBS2HkScaleSC_AbsorbEffect;
extern float vBS2HkScaleSC_AbsorbEffect;
extern float vBS2HkScaleSC_m128_f32_1_AbsorbEffect;
extern float vBS2HkScaleSC_m128_f32_2_AbsorbEffect;

void init_bhkConvert_vBS2HkScaleSC_AbsorbEffect()
{
	vBS2HkScaleSC_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
	vBS2HkScaleSC_m128_f32_1_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
	vBS2HkScaleSC_m128_f32_2_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AbsorbEffect

// @f4 0x142a940b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_AbsorbEffect {
extern float fHk2BSScaleSC_AbsorbEffect;
extern float vHk2BSScaleSC_AbsorbEffect;
extern float vHk2BSScaleSC_m128_f32_1_AbsorbEffect;
extern float vHk2BSScaleSC_m128_f32_2_AbsorbEffect;

void init_bhkConvert_vHk2BSScaleSC_AbsorbEffect()
{
	vHk2BSScaleSC_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
	vHk2BSScaleSC_m128_f32_1_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
	vHk2BSScaleSC_m128_f32_2_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AbsorbEffect

// @f4 0x142bd4660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AbsorbEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AbsorbEffect
