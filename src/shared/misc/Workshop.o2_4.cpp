// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include <float.h>
#include <atomic>
#include <new>
#include "Setting.h"

// @f4 0x1401edcb0
namespace ns_hkMath_quadAsin_Workshop {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_Workshop;
extern __m128 coeff4_Workshop;
extern __m128 coeff3_Workshop;
extern __m128 coeff2_Workshop;
extern __m128 coeff1_Workshop;
extern __m128 coeff0_Workshop;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin_Workshop(const __m128* input) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_Workshop);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_Workshop, z);
    zz = _mm_add_ps(coeff3_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace ns_hkMath_quadAsin_Workshop

// @f4 0x1401eddb0
namespace ns_hkMath_quadAcos_Workshop {
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_Workshop;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_Workshop;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_Workshop;
extern const __m128 coeff2_Workshop;
extern const __m128 coeff1_Workshop;
extern const __m128 coeff0_Workshop;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos_Workshop(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_Workshop);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_Workshop, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_Workshop), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}
}   // namespace ns_hkMath_quadAcos_Workshop

// @f4 0x1401eded0
namespace ns_hkMath_acos_Workshop {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_Workshop;
extern __m128 coeff4_Workshop;
extern __m128 coeff3_Workshop;
extern __m128 coeff2_Workshop;
extern __m128 coeff1_Workshop;
extern __m128 coeff0_Workshop;

// Scalar inverse-trigonometric approximation computed in vector registers.
float hkMath_acos_Workshop(float value)
{
    __m128 input = _mm_load_ss(&value);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, input);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, input);
    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, magnitude);
    __m128 remainder = _mm_sub_ps(hkMath_hkSse_floatOne, clamped);
    __m128 small = _mm_cmplt_ps(clamped, linearLimit_Workshop);
    __m128 halved = _mm_mul_ps(remainder, hkMath_hkSse_floatHalf);
    __m128 large = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);
    __m128 root = _mm_sqrt_ps(halved);
    __m128 maskedRoot = _mm_and_ps(root, large);
    __m128 maskedClamped = _mm_andnot_ps(large, clamped);
    __m128 base = _mm_or_ps(maskedRoot, maskedClamped);
    __m128 square = _mm_mul_ps(clamped, clamped);
    __m128 maskedSquare = _mm_andnot_ps(large, square);
    __m128 maskedHalved = _mm_and_ps(large, halved);
    __m128 arg = _mm_or_ps(maskedSquare, maskedHalved);
    __m128 poly = _mm_mul_ps(arg, coeff4_Workshop);
    poly = _mm_add_ps(poly, coeff3_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff2_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff1_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff0_Workshop);
    poly = _mm_mul_ps(poly, arg);
    __m128 scaled = _mm_mul_ps(poly, base);
    __m128 biased = _mm_add_ps(scaled, base);
    __m128 doubled = _mm_add_ps(biased, biased);
    __m128 reflected = _mm_sub_ps(hkMath_hkSse_piOver2, doubled);
    __m128 maskedReflected = _mm_and_ps(reflected, large);
    __m128 maskedBiased = _mm_andnot_ps(large, biased);
    __m128 result = _mm_or_ps(maskedReflected, maskedBiased);
    __m128 maskedResult = _mm_andnot_ps(small, result);
    __m128 maskedClampedSmall = _mm_and_ps(small, clamped);
    result = _mm_or_ps(maskedResult, maskedClampedSmall);
    result = _mm_xor_ps(result, sign);
    result = _mm_sub_ps(hkMath_hkSse_piOver2, result);
    return _mm_cvtss_f32(result);
}
}   // namespace ns_hkMath_acos_Workshop

// @f4 0x1401f4010
namespace ns_Workshop_RegisterForPowerOff {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOffEvent(Object* object);
void BSTEventSource_Workshop_PowerOffEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOff(Object* object)
{
    BSTEventSource_Workshop_PowerOffEvent_RegisterSink(Workshop_QSource_Workshop_PowerOffEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForPowerOff

// @f4 0x1401f4040
namespace ns_Workshop_UnregisterForPowerOff {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOffEvent(Object* object);
void BSTEventSource_Workshop_PowerOffEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOff(Object* object)
{
    BSTEventSource_Workshop_PowerOffEvent_UnregisterSink(Workshop_QSource_Workshop_PowerOffEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForPowerOff

// @f4 0x1401f4070
namespace ns_Workshop_RegisterForBuildableAreaEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_BuildableAreaEvent(Object* object);
void BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForBuildableAreaEvent(Object* object)
{
    BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink(Workshop_QSource_Workshop_BuildableAreaEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForBuildableAreaEvent

// @f4 0x1401f40a0
namespace ns_Workshop_UnregisterForBuildableAreaEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_BuildableAreaEvent(Object* object);
void BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForBuildableAreaEvent(Object* object)
{
    BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink(Workshop_QSource_Workshop_BuildableAreaEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForBuildableAreaEvent

// @f4 0x1401f40d0
namespace ns_Workshop_RegisterForPickRefChangeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_PickRefUpdateEvent(Object* object);
void BSTEventSource_PickRefUpdateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPickRefChangeEvent(Object* object)
{
    BSTEventSource_PickRefUpdateEvent_RegisterSink(Workshop_QSource_PickRefUpdateEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForPickRefChangeEvent

// @f4 0x1401f4100
namespace ns_Workshop_UnregisterForPickRefChangeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_PickRefUpdateEvent(Object* object);
void BSTEventSource_PickRefUpdateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPickRefChangeEvent(Object* object)
{
    BSTEventSource_PickRefUpdateEvent_UnregisterSink(Workshop_QSource_PickRefUpdateEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForPickRefChangeEvent

// @f4 0x1401f4130
namespace ns_Workshop_RegisterForItemScrappedEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemScrappedEvent(Object* object);
void BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemScrappedEvent(Object* object)
{
    BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink(Workshop_QSource_Workshop_ItemScrappedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemScrappedEvent

// @f4 0x1401f4160
namespace ns_Workshop_UnregisterForItemScrappedEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemScrappedEvent(Object* object);
void BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemScrappedEvent(Object* object)
{
    BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemScrappedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemScrappedEvent

// @f4 0x1401f4190
namespace ns_Workshop_RegisterForWorkshopModeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_WorkshopModeEvent(Object* object);
void BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForWorkshopModeEvent(Object* object)
{
    BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink(Workshop_QSource_Workshop_WorkshopModeEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForWorkshopModeEvent

// @f4 0x1401f41c0
namespace ns_Workshop_UnregisterForWorkshopModeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_WorkshopModeEvent(Object* object);
void BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForWorkshopModeEvent(Object* object)
{
    BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink(Workshop_QSource_Workshop_WorkshopModeEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForWorkshopModeEvent

// @f4 0x1401f41f0
namespace ns_Workshop_RegisterForPlacementStatusEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PlacementStatusEvent(Object* object);
void BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPlacementStatusEvent(Object* object)
{
    BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink(Workshop_QSource_Workshop_PlacementStatusEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForPlacementStatusEvent

// @f4 0x1401f4220
namespace ns_Workshop_UnregisterForPlacementStatusEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PlacementStatusEvent(Object* object);
void BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPlacementStatusEvent(Object* object)
{
    BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink(Workshop_QSource_Workshop_PlacementStatusEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForPlacementStatusEvent

// @f4 0x1401f44d0
#pragma push_macro("BSExtraData_1401f44d0")
#pragma push_macro("BSPointerHandle_1401f44d0")
#pragma push_macro("BSReadWriteLock_1401f44d0")
#pragma push_macro("BSTArray_1401f44d0")
#pragma push_macro("BSUntypedPointerHandle_1401f44d0")
#pragma push_macro("BaseExtraList_1401f44d0")
#pragma push_macro("ExtraDataList_1401f44d0")
#pragma push_macro("GridIter_1401f44d0")
#pragma push_macro("PowerGrid_1401f44d0")
#pragma push_macro("ReadGuard_1401f44d0")
#pragma push_macro("ReferenceHandle_1401f44d0")
#pragma push_macro("TESObjectREFR_1401f44d0")
#pragma push_macro("WorkshopState_1401f44d0")
namespace ns_Workshop_HandleReferenceEvent {
// addr: 0x1401f44d0
// src: public symbol, PC_PDB_2019 0x1401f44d0

#define BSReadWriteLock_1401f44d0 BSReadWriteLock
#define BaseExtraList_1401f44d0 BaseExtraList
#define BSExtraData_1401f44d0 BSExtraData
#define PowerGrid_1401f44d0 PowerGrid
#define GridIter_1401f44d0 GridIter
#define ExtraDataList_1401f44d0 ExtraDataList
#define WorkshopState_1401f44d0 WorkshopState
#define BSUntypedPointerHandle_1401f44d0 BSUntypedPointerHandle
#define BSPointerHandle_1401f44d0 BSPointerHandle
#define ReferenceHandle_1401f44d0 ReferenceHandle
#define BSTArray_1401f44d0 BSTArray
#define TESObjectREFR_1401f44d0 TESObjectREFR
#define ReadGuard_1401f44d0 ReadGuard

class PowerGrid_1401f44d0;

class BSReadWriteLock_1401f44d0 {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    uint32_t value;
};

class BSExtraData_1401f44d0;

class BaseExtraList_1401f44d0 {
public:
    // src: PC_PDB_2019 0x140080680
    BSExtraData_1401f44d0* GetExtraData(unsigned char aType) const;
    char storage[0x18];
};

// A pointer-like cursor over the power-grid list held by the extra data.
class GridIter_1401f44d0 {
public:
    PowerGrid_1401f44d0** p;
    GridIter_1401f44d0(PowerGrid_1401f44d0** ap) : p(ap) {}
    PowerGrid_1401f44d0* operator*() const { return *p; }
    GridIter_1401f44d0& operator++() { ++p; return *this; }
    bool operator!=(const GridIter_1401f44d0& o) const { return p != o.p; }
};

// src: PC_PDB_2019 0x140080680
class BSExtraData_1401f44d0 {
public:
    char pad0[0x20];
    PowerGrid_1401f44d0** items;
    char pad1[8];
    uint32_t count;
    GridIter_1401f44d0 begin() const { PowerGrid_1401f44d0** r = 0; if (count) r = items; return GridIter_1401f44d0(r); }
    GridIter_1401f44d0 end() const { PowerGrid_1401f44d0** r = 0; if (count) r = items + count; return GridIter_1401f44d0(r); }
};

class ExtraDataList_1401f44d0 {
public:
    char pad0[8];
    BaseExtraList_1401f44d0 data;
    BSReadWriteLock_1401f44d0 lock;
};

class WorkshopState_1401f44d0 {
public:
    char pad0[0x360];
    uint32_t flags;
};

template <int A, int B>
class BSUntypedPointerHandle_1401f44d0 {
public:
    uint32_t bits;
};

class TESObjectREFR_1401f44d0;

template <class T, class U>
class BSPointerHandle_1401f44d0 {
public:
    BSPointerHandle_1401f44d0() {}
    BSPointerHandle_1401f44d0(const BSPointerHandle_1401f44d0&) {}
    uint32_t raw;
    uint32_t salt;
};

typedef BSPointerHandle_1401f44d0<TESObjectREFR_1401f44d0, BSUntypedPointerHandle_1401f44d0<21, 5> > ReferenceHandle_1401f44d0;

template <class T, class U>
class BSTArray_1401f44d0 {
public:
    char storage[32];
};

template <class T, class U>
unsigned int AddUnique(BSTArray_1401f44d0<T, U>& aArray, const T& aValue);

class TESObjectREFR_1401f44d0 {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void updateRefs(unsigned int) = 0;

    char pad0[0x100 - 8];
    ExtraDataList_1401f44d0* spExtraList;

    // src: PC_PDB_2019 0x140411410
    ReferenceHandle_1401f44d0 GetHandle();
};

extern WorkshopState_1401f44d0* pSaveLoadGame_2;
extern BSReadWriteLock_1401f44d0 Workshop_RecalculateResourcesALock;
extern BSTArray_1401f44d0<ReferenceHandle_1401f44d0, BSTArrayHeapAllocator> Workshop_RecalculateResourcesA;
extern int Workshop_RecalculateResourcesA_iSize;
extern float Workshop_RecalculateResourcesTimer;

// src: PC_PDB_2019 0x140210480
extern "C" int lambda_9dd53f43_operator_call(TESObjectREFR_1401f44d0** aRef, PowerGrid_1401f44d0* aGrid);

namespace TerminalUtils {
// src: PC_PDB_2019 0x140204610
void EstablishTerminalLinks(TESObjectREFR_1401f44d0& aRef);
}

namespace Workshop {

// Holds the read lock while the extra data is consulted.
class ReadGuard_1401f44d0 {
public:
    BSReadWriteLock_1401f44d0* pLock;
};

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop_HandleReferenceEvent(TESObjectREFR_1401f44d0& arWorkshop, TESObjectREFR_1401f44d0& arReference, bool aDeactivated);

}

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop::Workshop_HandleReferenceEvent(TESObjectREFR_1401f44d0& arWorkshop, TESObjectREFR_1401f44d0& arReference, bool aDeactivated)
{
    ExtraDataList_1401f44d0* extras = arWorkshop.spExtraList;
    ReadGuard_1401f44d0 guard = { &extras->lock };
    guard.pLock->LockForRead();
    BSExtraData_1401f44d0* extra = extras->data.GetExtraData(0xBF);
    if (guard.pLock)
        guard.pLock->UnlockRead();

    if (extra && !((static_cast<unsigned char>(pSaveLoadGame_2->flags >> 1)) & 1)) {
        TESObjectREFR_1401f44d0* ref = &arReference;
        GridIter_1401f44d0 it = extra->begin();
        GridIter_1401f44d0 end = extra->end();
        for (; it != end; ++it) {
            if (!lambda_9dd53f43_operator_call(&ref, *it))
                break;
        }
    }

    arWorkshop.updateRefs(0x200);

    Workshop_RecalculateResourcesALock.LockForWrite();
    if (Workshop_RecalculateResourcesA_iSize == 0)
        Workshop_RecalculateResourcesTimer = 0.5f;
    AddUnique(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
    Workshop_RecalculateResourcesALock.UnlockWrite();

    TerminalUtils::EstablishTerminalLinks(arWorkshop);
}
}   // namespace ns_Workshop_HandleReferenceEvent
#pragma pop_macro("BSExtraData_1401f44d0")
#pragma pop_macro("BSPointerHandle_1401f44d0")
#pragma pop_macro("BSReadWriteLock_1401f44d0")
#pragma pop_macro("BSTArray_1401f44d0")
#pragma pop_macro("BSUntypedPointerHandle_1401f44d0")
#pragma pop_macro("BaseExtraList_1401f44d0")
#pragma pop_macro("ExtraDataList_1401f44d0")
#pragma pop_macro("GridIter_1401f44d0")
#pragma pop_macro("PowerGrid_1401f44d0")
#pragma pop_macro("ReadGuard_1401f44d0")
#pragma pop_macro("ReferenceHandle_1401f44d0")
#pragma pop_macro("TESObjectREFR_1401f44d0")
#pragma pop_macro("WorkshopState_1401f44d0")

// @f4 0x1401f45f0
namespace ns_Workshop_HandleReferenceDestructionEvent {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad00[0x340];
    ActorValueInfo* powerGenerated; // +0x340
    ActorValueInfo* powerRequired;  // +0x348
};

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
    virtual void Unk01();
    virtual void Unk02();
    virtual float GetValue(const ActorValueInfo* apValue) const; // +0x18
};

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : handle(arOther.handle) {}
};

struct TESObjectREFR
{
    uint8_t pad00[0x58];
    ActorValueOwner avOwner; // +0x58

    float GetActorValue(const ActorValueInfo* apValue) const
    {
        return avOwner.GetValue(apValue);
    }

    ObjectRefHandle GetHandle(); // GetHandle
};

struct ScriptEventItem
{
    uint8_t pad00[0x16c];
    uint32_t flags; // +0x16c
    uint32_t state; // +0x170

    bool IsFlag1() const
    {
        return (static_cast<uint8_t>(flags >> 1) & 1) != 0;
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SimpleArray
{
    HeapAllocator<T> allocator;
    uint32_t size;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = allocator.data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (size)
            p = allocator.data + size;
        return p;
    }
};

struct DestructionFunctor
{
    TESObjectREFR& reference;
    bool& destroyed;
    bool& repaired;

    DestructionFunctor(TESObjectREFR& arRef, bool& abDestroyed, bool& abRepaired)
        : reference(arRef), destroyed(abDestroyed), repaired(abRepaired)
    {
    }

    int32_t lambda_73807de3_operator_call(ScriptEventItem* apItem) const;
};

struct DataHandler
{
    uint8_t pad00[0x998];
    SimpleArray<ScriptEventItem*> items; // +0x998, size at +0x9a8

    template <class F>
    void ForEachItem(const F& func)
    {
        for (ScriptEventItem* item : items)
        {
            if (item && item->state == 9 && !item->IsFlag1())
            {
                if (func.lambda_73807de3_operator_call(item) == 0)
                    break;
            }
        }
    }
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    volatile uint32_t lockCount;

    void LockForWrite(); // LockForWrite
    void UnlockWrite(); // UnlockWrite
};

extern DataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern SimpleArray<ObjectRefHandle> Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

extern void Workshop_HandleReferenceEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool abDestroyed);
extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern void Workshop_CalculatePowerRating(const TESObjectREFR& arWorkshop);
extern uint32_t AddUnique_Workshop_2(SimpleArray<ObjectRefHandle>& arArray, const ObjectRefHandle& arHandle);

namespace Workshop
{
// src: PC_PDB_2019 0x1401f45f0
void HandleReferenceDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool aDestroyed, bool aRepaired)
{
    DataHandler* dh = BSTSingletonSDMBase_pinstanceS_17;
    dh->ForEachItem(DestructionFunctor(arReference, aDestroyed, aRepaired));

    Workshop_HandleReferenceEvent(arWorkshop, arReference, aDestroyed);

    if (arReference.GetActorValue(BSTSingletonImplicit_ActorValue_QInstance().powerGenerated) > 0.0f ||
        arReference.GetActorValue(BSTSingletonImplicit_ActorValue_QInstance().powerRequired) > 0.0f)
    {
        Workshop_CalculatePowerRating(arWorkshop);
        Workshop_RecalculateResourcesALock.LockForWrite();
        if (Workshop_RecalculateResourcesA.size == 0)
        {
            Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
        }
        AddUnique_Workshop_2(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
        Workshop_RecalculateResourcesALock.UnlockWrite();
    }
}
} // namespace Workshop
}   // namespace ns_Workshop_HandleReferenceDestructionEvent

// @f4 0x1401f4750
namespace ns_Workshop_AutoItemRecipeMaps_ctor {
void Workshop_InitItemRecipeMaps(void* apThis);

void* Workshop_AutoItemRecipeMaps_ctor(void* apThis)
{
	Workshop_InitItemRecipeMaps(apThis);
	return apThis;
}
}   // namespace ns_Workshop_AutoItemRecipeMaps_ctor

// @f4 0x1401f4780
namespace ns_Workshop_HasRecipe {
// Resolves the object for the given owner.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* self);

// The resolved object's flag byte.  src: reasoned name
struct Resolved {
    uint8_t m_pad00[0x18];
    uint8_t m_ucFlags18;   // +0x18
};

// The owner object.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad1b[0xc5];
    Resolved* m_pFieldE0;   // +0xe0
};

// Returns the low flag bit of the resolved object.  src: reasoned name
uint8_t Workshop_HasRecipe(Owner* self)
{
    Owner* pKind = (self->m_ucKind1a == 0x41) ? self : 0;
    Resolved* pResolved = pKind ? (Resolved*)TESObjectREFR_GetOriginalObjectReference(self) : self->m_pFieldE0;

    bool bInverse = !(bool)(pResolved->m_ucFlags18 & 1);
    return (uint8_t)!bInverse;
}
}   // namespace ns_Workshop_HasRecipe

// @f4 0x1401f4960
namespace ns_Workshop_IsReferenceWithinBuildableArea {
class TESWorldSpace;
class NiPoint3;
class TESObjectCELL {
public:
    TESWorldSpace* GetWorldSpace() const {
        const uint16_t flags = *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x40);
        return flags & 1 ? 0 : *reinterpret_cast<TESWorldSpace* const*>(reinterpret_cast<const char*>(this) + 0xc8);
    }
    bool InSameSpace(const TESObjectCELL* other) const {
        const TESWorldSpace* otherWorld = other ? other->GetWorldSpace() : 0;
        const TESWorldSpace* world = GetWorldSpace();
        bool sameSpace = false;
        if (world)
            sameSpace = world == otherWorld;
        else
            sameSpace = !otherWorld && this == other;
        return sameSpace;
    }
};
class TESObjectREFR {
public:
    const TESObjectCELL* ParentCell() const {
        return *reinterpret_cast<TESObjectCELL* const*>(reinterpret_cast<const char*>(this) + 0xb8);
    }
    const NiPoint3& Position() const {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0xd0);
    }
};
namespace Workshop {
    bool IsLocationWithinBuildableArea(const TESObjectREFR&, const NiPoint3&);

    // src: PC_PDB_2019 0x1401f4960
    bool IsReferenceWithinBuildableArea(const TESObjectREFR& workshop, const TESObjectREFR& reference)
    {
        const TESObjectCELL* cell = reference.ParentCell();
        bool inArea = false;
        if (!cell || cell->InSameSpace(workshop.ParentCell()))
            inArea = IsLocationWithinBuildableArea(workshop, reference.Position());
        return inArea;
    }
}
}   // namespace ns_Workshop_IsReferenceWithinBuildableArea

// @f4 0x1401f49d0
namespace ns_Workshop_WorkshopCanSelectRef {
// Base form fields used here.
struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

struct ObjectReference
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t reserved1b[0xc5];
    BaseForm* baseForm;
};

// One slot of the form-ID set; an unused slot has no next pointer.
struct FormIDEntry
{
    uint32_t formID;
    FormIDEntry* next;
};

extern uint32_t Workshop_ScrappableItemsMap_uiSize;     // capacity of the excluded form-ID set
extern FormIDEntry* Workshop_ScrappableItemsMap_pTerminator; // end-of-chain sentinel of the set
extern FormIDEntry* Workshop_ScrappableItemsMap_pTable; // slots of the set

BaseForm* TESObjectREFR_GetOriginalObjectReference(ObjectReference* reference);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* checksum, uint32_t key, uint32_t seed);

// Returns false when the reference's base form is in the excluded form-ID set.
bool Workshop_WorkshopCanSelectRef(ObjectReference* reference)
{
    ObjectReference* actor = reference->formType == 0x41 ? reference : 0;
    BaseForm* base;
    if (actor)
    {
        base = TESObjectREFR_GetOriginalObjectReference(reference);
    }
    else
    {
        base = reference->baseForm;
    }
    uint32_t formID = base->formID;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, formID, 0);
    if (Workshop_ScrappableItemsMap_pTable)
    {
        FormIDEntry* entry = &Workshop_ScrappableItemsMap_pTable[hash & (Workshop_ScrappableItemsMap_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->formID == formID)
                {
                    return false;
                }
                entry = entry->next;
            } while (entry && entry != Workshop_ScrappableItemsMap_pTerminator);
        }
    }
    return true;
}
}   // namespace ns_Workshop_WorkshopCanSelectRef

// @f4 0x1401f4a60
namespace ns_Workshop_WorkshopCanScrapRef {
struct BGSKeyword;
struct TESBoundObject;
struct TESObjectREFR;

extern unsigned __int64 WorkshopNoScrapKeyword_DO_pForm;  // WorkshopNoScrapKeyword_DO.pForm  // src: PDB 1.10.155

extern "C"
{
    bool TESContainer_ContainerCanHoldForm(TESBoundObject* apForm);   // TESContainer::ContainerCanHoldForm  // src: PDB 1.10.155
    bool Workshop_HasRecipe(TESObjectREFR* arRef);     // Workshop::HasRecipe  // src: PDB 1.10.155
    void* ExtraDataList_GetExtraData(void* apExtraList, unsigned char aType);  // ExtraDataList::GetExtraData  // src: PDB 1.10.155
}

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct REFRVtbl  // src: reasoned
{
    char pad0[0x5a8];
    TESBoundObject* (*IsProjectile)(TESObjectREFR* apSelf);  // src: PDB 1.10.155
};

struct TESBoundObject  // src: PDB 1.10.155
{
    char pad0[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
    char pad1[0x158 - 0x1b];
    unsigned __int64 unk158;  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    REFRVtbl* vtbl;                    // 0x00
    char pad08[0x50 - 0x08];
    IKeywordFormBase keywordForm;      // 0x50
    char pad58[0xe0 - 0x58];
    TESBoundObject* pObjectReference;  // 0xe0
    char padE8[0x100 - 0xe8];
    void* pExtraList;                  // 0x100
};

// Workshop::WorkshopCanScrapRef  // src: PDB 1.10.155
bool Workshop_WorkshopCanScrapRef(TESObjectREFR* arRef, bool aIgnoreInventory)
{
    TESBoundObject* pObject = arRef->pObjectReference;
    bool hasRecipe = false;
    if (pObject == nullptr)
        goto done;

    unsigned char cFormType = pObject->cFormType;
    bool formAllowed;
    switch (cFormType)
    {
    case 29:
    case 35:
    case 43:
        formAllowed = true;
        break;
    default:
        formAllowed = false;
        break;
    }

    bool noProjectile = arRef->vtbl->IsProjectile(arRef) == nullptr;
    bool canHold = TESContainer_ContainerCanHoldForm(arRef->pObjectReference);
    bool inventoryOk = canHold && noProjectile;

    if (WorkshopNoScrapKeyword_DO_pForm != 0)
    {
        if (arRef->keywordForm.HasKeyword(reinterpret_cast<BGSKeyword*>(WorkshopNoScrapKeyword_DO_pForm), nullptr))
            goto done;
    }

    if (aIgnoreInventory)
    {
        if (inventoryOk)
            goto done;
    }
    else if (inventoryOk && !formAllowed)
    {
        goto done;
    }

    hasRecipe = Workshop_HasRecipe(arRef);
    if (!hasRecipe)
    {
        TESBoundObject* bound = arRef->pObjectReference;
        if (bound != nullptr && bound->cFormType == 0x23 && bound->unk158 != 0)
        {
            hasRecipe = true;
            goto done;
        }

        hasRecipe = false;
        if (inventoryOk && !aIgnoreInventory)
            hasRecipe = ExtraDataList_GetExtraData(arRef->pExtraList, 0x35) != nullptr;
    }

done:
    return hasRecipe;
}
}   // namespace ns_Workshop_WorkshopCanScrapRef

// @f4 0x1401f4b90
namespace ns_Workshop_CollectScrapRewards {
uint64_t Workshop_FreeBuild();
uint64_t Workshop_ForEachScrapRewardItem_lambda_36dd993d(uint64_t, uint32_t, uint64_t);

uint64_t Workshop_CollectScrapRewards(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = Workshop_FreeBuild();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = Workshop_ForEachScrapRewardItem_lambda_36dd993d(arg1, 0, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_Workshop_CollectScrapRewards

// @f4 0x1401f4bd0
namespace ns_Workshop_IsScrappingBlocked {
extern void *WorkshopNoScrapKeyword_DO_pForm;
// src: reasoned — dispatches the embedded interface to the current global
// observer.
bool DispatchToCurrentObserver(void *object) {
  if (WorkshopNoScrapKeyword_DO_pForm) {
    void *component = static_cast<uint8_t *>(object) + 0x50;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, WorkshopNoScrapKeyword_DO_pForm, 0);
  }
  return false;
}
}   // namespace ns_Workshop_IsScrappingBlocked

// @f4 0x1401f4c00
#pragma push_macro("REFERENCE_VIRTUAL_SLOT")
#pragma push_macro("REFERENCE_VIRTUAL_TEN")
namespace ns_Workshop_WorkshopCanCreateRef {
class Actor;
class BGSKeyword;
class TBO_InstanceData;

enum FormType : uint8_t { kActorReference = 0x41, kFormList = 0x5e };

class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};
class BSHandleRefObject {
protected:
    virtual ~BSHandleRefObject();
    long refCount;
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T> class BSTEventSource {
    BSSpinLock lock;
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
struct OBJ_REFR {
    __m128 angles;
    __m128 position;
    TESBoundObject* objectReference;
};

#define REFERENCE_VIRTUAL_SLOT(n) virtual void UnmodeledVirtual##n();
#define REFERENCE_VIRTUAL_TEN(n) REFERENCE_VIRTUAL_SLOT(n##0) REFERENCE_VIRTUAL_SLOT(n##1) REFERENCE_VIRTUAL_SLOT(n##2) REFERENCE_VIRTUAL_SLOT(n##3) REFERENCE_VIRTUAL_SLOT(n##4) REFERENCE_VIRTUAL_SLOT(n##5) REFERENCE_VIRTUAL_SLOT(n##6) REFERENCE_VIRTUAL_SLOT(n##7) REFERENCE_VIRTUAL_SLOT(n##8) REFERENCE_VIRTUAL_SLOT(n##9)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    REFERENCE_VIRTUAL_TEN(0) REFERENCE_VIRTUAL_TEN(1) REFERENCE_VIRTUAL_TEN(2)
    REFERENCE_VIRTUAL_TEN(3) REFERENCE_VIRTUAL_TEN(4) REFERENCE_VIRTUAL_TEN(5)
    REFERENCE_VIRTUAL_TEN(6) REFERENCE_VIRTUAL_TEN(7) REFERENCE_VIRTUAL_TEN(8)
    REFERENCE_VIRTUAL_TEN(9) REFERENCE_VIRTUAL_TEN(10) REFERENCE_VIRTUAL_TEN(11)
    REFERENCE_VIRTUAL_TEN(12) REFERENCE_VIRTUAL_TEN(13) REFERENCE_VIRTUAL_TEN(14)
    REFERENCE_VIRTUAL_TEN(15) REFERENCE_VIRTUAL_TEN(16) REFERENCE_VIRTUAL_TEN(17)
    virtual const Actor* GetActorReference() const;

    TESBoundObject* GetOriginalObjectReference() const;
    TESBoundObject* GetWorkshopBase() const {
        const TESObjectREFR* actorReference = formType == kActorReference ? this : 0;
        return actorReference ? GetOriginalObjectReference() : data.objectReference;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

#undef REFERENCE_VIRTUAL_TEN
#undef REFERENCE_VIRTUAL_SLOT

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm*);
};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};
class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

private:
    void* head;
};
class BGSSoundDescriptorForm;
class BGSPickupPutdownSounds {
protected:
    virtual ~BGSPickupPutdownSounds();
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};
class TESDescription {
protected:
    virtual ~TESDescription();
    unsigned char descriptionData[0x10];
};
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
};

extern TESObjectREFR* pPlayer_2;

namespace Workshop {
BGSConstructibleObject* GetRecipe(unsigned int formID);
unsigned int GetStoredItemCount(const TESForm& item);

// src: PC_PDB_2019 0x1401f4c00
bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef) {
    bool canCreate = false;
    const bool isNotActor = arRef.GetActorReference() == 0;
    if (!TESContainer::ContainerCanHoldForm(arRef.data.objectReference) || !isNotActor) {
        const TESForm* base = arRef.GetWorkshopBase();
        if (base) {
            const BGSConstructibleObject* recipe = GetRecipe(arRef.GetWorkshopBase()->formID);
            if (recipe && !recipe->IsDeleted() && recipe->pCreatedItem &&
                (!apWorkshop || apWorkshop->HasKeyword(recipe->pBenchKeyword, 0)) &&
                (GetStoredItemCount(*base) || recipe->Conditions.IsTrue(pPlayer_2, pPlayer_2))) {
                const TESForm* createdItem = recipe->pCreatedItem;
                canCreate = base == createdItem;
                if (!canCreate && createdItem && createdItem->formType == kFormList) {
                    canCreate = static_cast<const BGSListForm*>(createdItem)->GetItemIndex(base) >= 0;
                }
            }
        }
    }
    return canCreate;
}
}
}   // namespace ns_Workshop_WorkshopCanCreateRef
#pragma pop_macro("REFERENCE_VIRTUAL_SLOT")
#pragma pop_macro("REFERENCE_VIRTUAL_TEN")

// @f4 0x1401f4dd0
namespace ns_Workshop_CanSelectPlacementRef {
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldReference
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    HandleRefObject handle;
};

struct ReferenceHandle
{
    uint32_t id;
};

extern ReferenceHandle Workshop_hPlacementItem;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, WorldReference** result);
bool Workshop_WorkshopCanSelectRef(WorldReference* reference);

struct ResolvedReference
{
    WorldReference* pointer;

    ResolvedReference() : pointer(0) {}

    bool Matches() const
    {
        return pointer && Workshop_WorkshopCanSelectRef(pointer);
    }

    void Release() const
    {
        if (pointer)
            pointer->handle.Release();
    }
};

bool Workshop_CanSelectPlacementRef()
{
    ResolvedReference reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &reference.pointer);
    ResolvedReference resolved = reference;
    bool result = resolved.Matches();
    resolved.Release();
    return result;
}
}   // namespace ns_Workshop_CanSelectPlacementRef

// @f4 0x1401fa080
namespace ns_hknpClosestPointFuncs_compoundVsShape_Workshop {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void QueryStaticCompoundShapeInstances(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_Workshop

// @f4 0x1401fa3c0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_Workshop {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_Workshop(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_Workshop(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_Workshop

// @f4 0x1401fb040
namespace ns_Workshop_IsTurret_Workshop_2 {
struct Ref
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

bool Actor_IsImmobile(Ref* object);
bool Workshop_IsMannequin(Ref* object);

Ref* Workshop_IsTurret_Workshop_2(Ref* object)
{
    Ref* candidate = 0;

    if (object != 0) {
        candidate = object->formType == 0x41 ? object : 0;
        if (candidate != 0 && Actor_IsImmobile(candidate) && !Workshop_IsMannequin(object))
            return candidate;
    }
    return 0;
}
}   // namespace ns_Workshop_IsTurret_Workshop_2

// @f4 0x1401fb0a0
namespace ns_Workshop_IsDamagedTurret {
struct Data
{
    uint8_t unk00[0xd8];
    void*   key; // 0xd8
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object
{
    uint8_t             unk00[0x58];
    Evaluator evaluator; // 0x58
};

Object* Workshop_IsTurret_Workshop();
Data*   BSTSingletonImplicit_ActorValue_QInstance();

// True when the current object's evaluated value is not positive.
bool Workshop_IsDamagedTurret()
{
    Object* object = Workshop_IsTurret_Workshop();
    if (object)
    {
        Data* data = BSTSingletonImplicit_ActorValue_QInstance();
        if (!(object->evaluator.Evaluate(data->key) > 0.0f))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsDamagedTurret

// @f4 0x1401fb180
namespace ns_Workshop_IsDeadActor {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    template <class T> const T* As() const {
        return formType == T::FORM_ID ? static_cast<const T*>(this) : 0;
    }
};
class BSHandleRefObject : public NiRefObject {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size ? static_cast<const T*>(data) : 0; }
    const T* end() const { return size ? static_cast<const T*>(data) + size : 0; }
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};
class TESObjectCELL;
class TESBoundObject;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList {
public:
    bool HasAlias() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;

    bool HasAliasedObject() const;
    bool IsDead(bool notEssential) const {
        typedef bool (*IsDeadMethod)(const TESObjectREFR*, bool);
        enum { kIsDeadSlot = 0xc0 };
        return (*reinterpret_cast<const IsDeadMethod* const*>(this))[kIsDeadSlot](this, notEssential);
    }
};
class Actor : public TESObjectREFR { public: enum { FORM_ID = 0x41 }; };
namespace Workshop {
const Actor* IsTurret(const TESObjectREFR*);
Actor* GetAshpileActor(TESObjectREFR*);

// src: PC_PDB_2019 0x1401fb180
bool IsDeadActor(const TESObjectREFR* ref)
{
    bool dead = ref && ref->As<Actor>() && ref->IsDead(true) && !IsTurret(ref) &&
        !ref->spExtraList->HasAlias() && !ref->HasAliasedObject();
    if (!dead && ref)
        dead = GetAshpileActor(const_cast<TESObjectREFR*>(ref)) != 0;
    return dead;
}
}
}   // namespace ns_Workshop_IsDeadActor

// @f4 0x1401fb210
namespace ns_Workshop_UpdateAttachRefChildrenTransform {
extern "C" {
void* ExtraDataList_GetAttachRefChildren(void* aExtraList);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* aHandle, void* aSmartPtrOut);
void* NiObjectNET_GetController(void* aObject, const void* aRTTI);
void NiMatrix3_ToEulerAnglesXYZ(const void* aMatrix, float* aX, float* aY, float* aZ);
void TESObjectREFR_SetAngleOnReference(void* aRef, const void* aAngle);
void TESObjectREFR_SetLocationOnReference(void* aRef, const void* aPos);
void NiAVObject_Update(void* aObject, void* aUpdateData);
}
extern "C" { extern unsigned char BSAttachRefController_ms_RTTI[]; }

struct NiAVObject {
    unsigned char pad[0x30];
    float rotation[9];
    unsigned char pad2[0xc];
    float position[3];
};

// src: PDB 1.10.155 (TESObjectREFR: vtable slots before Get3D, then the handle ref object at +0x20)
struct RefCountBase {
    virtual void Slot000();
    virtual void DeleteThis();
    volatile long refCount;

    long Decrement() { return _InterlockedDecrement(&refCount); }
};

class TESObjectREFR {
public:
    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003(); virtual void Slot004(); virtual void Slot005(); virtual void Slot006(); virtual void Slot007(); virtual void Slot008(); virtual void Slot009();
    virtual void Slot010(); virtual void Slot011(); virtual void Slot012(); virtual void Slot013(); virtual void Slot014(); virtual void Slot015(); virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023(); virtual void Slot024(); virtual void Slot025(); virtual void Slot026(); virtual void Slot027(); virtual void Slot028(); virtual void Slot029();
    virtual void Slot030(); virtual void Slot031(); virtual void Slot032(); virtual void Slot033(); virtual void Slot034(); virtual void Slot035(); virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043(); virtual void Slot044(); virtual void Slot045(); virtual void Slot046(); virtual void Slot047(); virtual void Slot048(); virtual void Slot049();
    virtual void Slot050(); virtual void Slot051(); virtual void Slot052(); virtual void Slot053(); virtual void Slot054(); virtual void Slot055(); virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063(); virtual void Slot064(); virtual void Slot065(); virtual void Slot066(); virtual void Slot067(); virtual void Slot068(); virtual void Slot069();
    virtual void Slot070(); virtual void Slot071(); virtual void Slot072(); virtual void Slot073(); virtual void Slot074(); virtual void Slot075(); virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083(); virtual void Slot084(); virtual void Slot085(); virtual void Slot086(); virtual void Slot087(); virtual void Slot088(); virtual void Slot089();
    virtual void Slot090(); virtual void Slot091(); virtual void Slot092(); virtual void Slot093(); virtual void Slot094(); virtual void Slot095(); virtual void Slot096(); virtual void Slot097(); virtual void Slot098(); virtual void Slot099();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103(); virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107(); virtual void Slot108(); virtual void Slot109();
    virtual void Slot110(); virtual void Slot111(); virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115(); virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119();
    virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123(); virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127(); virtual void Slot128(); virtual void Slot129();
    virtual void Slot130(); virtual void Slot131(); virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135(); virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139();
    virtual NiAVObject* Get3D();

    unsigned char pad[0x18];
    RefCountBase handleRef;
    unsigned char pad2[0xd0];
    void* spExtraList;
};

struct RefHandle { void* value; };
typedef BSSimpleList<RefHandle> RefNode;

struct RefSmartPtr { TESObjectREFR* m_pObject; };

struct NiUpdateData {
    float fTime;
    float pad;
    unsigned long long camA;
    unsigned long long camB;
    unsigned int camC;
};

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
}

// src: PC_PDB_2019 0x1401fb210
void Workshop::UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr)
{
    RefNode* children = (RefNode*)ExtraDataList_GetAttachRefChildren(apRefr->spExtraList);
    if (children == nullptr)
        return;

    RefNode* node = children;
    while (node != nullptr) {
        RefSmartPtr spchild;
        spchild.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&node->m_item, &spchild);
        TESObjectREFR* child = spchild.m_pObject;
        if (child != nullptr) {
            NiAVObject* av = child->Get3D();
            if (av != nullptr) {
                NiUpdateData updateData;
                updateData.fTime = 0.0f;
                updateData.camA = 0;
                updateData.camB = 0;
                updateData.camC = 0;
                void* controller = NiObjectNET_GetController(av, BSAttachRefController_ms_RTTI);
                if (controller != nullptr) {
                    void** controllerVtable = *(void***)controller;
                    ((void (*)(void*, NiUpdateData*))controllerVtable[0x150 / 8])(controller, &updateData);
                }
                NiAVObject_Update(av, &updateData);

                NiPoint3 newangle;
                NiMatrix3_ToEulerAnglesXYZ(&av->rotation, &newangle.x, &newangle.y, &newangle.z);
                TESObjectREFR_SetAngleOnReference(child, &newangle);
                TESObjectREFR_SetLocationOnReference(child, &av->position);
                Workshop::UpdateAttachRefChildrenTransform(child);
            }
        }
        node = node->m_pkNext;
        if (child != nullptr) {
            RefCountBase* ref = &child->handleRef;
            if ((ref->Decrement() & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_UpdateAttachRefChildrenTransform

// @f4 0x1401fb340
namespace ns_Workshop_QueueUpdateItemPosition {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_Workshop_2(void* a, void* b);
extern "C" void* Workshop_UpdatePositionAndMakeStaticItemsA;
extern "C" void* Workshop_UpdatePositionItemsA;

extern "C" void Workshop_QueueUpdateItemPosition(void* self, uint8_t flag)
{
    char out;
    if (flag) {
        void* r = TESObjectREFR_GetHandle(self, &out);
        AddUnique_Workshop_2(&Workshop_UpdatePositionAndMakeStaticItemsA, r);
    } else {
        void* r = TESObjectREFR_GetHandle(self, &out);
        AddUnique_Workshop_2(&Workshop_UpdatePositionItemsA, r);
    }
}
}   // namespace ns_Workshop_QueueUpdateItemPosition

// @f4 0x1401fb730
namespace ns_Workshop_ItemNeedsRepair {
struct Actor;
struct ActorValueInfo;

// ActorValueOwner exposes GetActorValue in virtual slot 1. // src: PDB 1.10.155
struct ActorValueOwner
{
    virtual ~ActorValueOwner() {}
    virtual float GetActorValue(const ActorValueInfo* apValue) { return 0.0f; }
};

// ActorValue singleton holds a pointer to each named value. // src: PDB 1.10.155
struct ActorValue
{
    char pad0[0xd8];
    const ActorValueInfo* pHEALTH;
};

// IsDead lives at slot 0x600/8 of the Actor vtable. // src: reasoned
struct ActorVtbl
{
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtbl;                    // 0x00
    char pad8[8];                       // 0x08
    uint32_t iFormFlags;                // 0x10
    char pad14[0x58 - 0x14];            // 0x14
    ActorValueOwner actorValueOwner;    // 0x58
};

extern "C"
{
    ActorValue* BSTSingletonImplicit_ActorValue_QInstance(void);
    Actor* Workshop_IsTurret_Workshop(Actor* apItem);
    bool Workshop_WorkshopCanSelectRef(Actor* apItem);
}

// Workshop::ItemNeedsRepair // src: PDB 1.10.155
bool Workshop_ItemNeedsRepair(Actor* apItem)
{
    Actor* turret = Workshop_IsTurret_Workshop(apItem);
    bool needsRepair;
    if (turret == nullptr)
        goto notNeeded;
    ActorValue* values = BSTSingletonImplicit_ActorValue_QInstance();
    if (turret->actorValueOwner.GetActorValue(values->pHEALTH) > 0.0f)
        goto notNeeded;
    needsRepair = true;
    goto ready;
notNeeded:
    needsRepair = false;
ready:

    return apItem != nullptr
        && (((unsigned char)(apItem->iFormFlags >> 0x17) & 1) != 0
            || apItem->vtbl->IsDead(apItem, false)
            || needsRepair)
        && Workshop_WorkshopCanSelectRef(apItem) != 0;
}
}   // namespace ns_Workshop_ItemNeedsRepair

// @f4 0x14020f640
namespace ns_Workshop_UpdateMovingStackedItems {
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &rhs) { handle = rhs.handle; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetLocationOnReference(const NiPoint3 &);
  void SetAngleOnReferenceZ(float);
  BSPointerHandle<TESObjectREFR> GetHandle();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}
struct RotationMatrix {
  __m128 m_pEntry[4];
  static RotationMatrix MakeZRotation(float angle) {
    RotationMatrix matrix;
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    matrix.m_pEntry[0] = cs;
    matrix.m_pEntry[1] =
        _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX);
    matrix.m_pEntry[2] = DirectX_g_XMIdentityR2;
    matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
class NiMatrix3 {
public:
  struct Row {
    __m128 v;
    Row &operator=(__m128 rhs) {
      v = rhs;
      return *this;
    }
    Row &operator=(const Row &rhs) {
      v = rhs.v;
      return *this;
    }
  };
  Row m_pEntry[3];
  bool ToEulerAnglesZYX(float &, float &, float &) const;
  void Set(const RotationMatrix &r) {
    m_pEntry[0] = r.m_pEntry[0];
    m_pEntry[1] = r.m_pEntry[1];
    m_pEntry[2] = r.m_pEntry[2];
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform operator*(const NiTransform &) const;
};
struct MovingStackedItem {
  NiPoint3 originalLocation, originalRotation;
  NiTransform childTransform;
  BSPointerHandle<TESObjectREFR> handle;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : static_cast<T *>(data); }
  T *end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
extern BSTArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern BSTArray<BSPointerHandle<TESObjectREFR>> Workshop_UpdatePositionItemsA;
extern bool Workshop_StackLocationsValid;
extern unsigned AddUnique_Workshop_2(BSTArray<BSPointerHandle<TESObjectREFR>> &,
                              const BSPointerHandle<TESObjectREFR> &);
namespace Workshop {
bool IsLocationWithinBuildableArea(const TESObjectREFR &, const NiPoint3 &);
// src: PC_PDB_2019 0x14020f640
void UpdateMovingStackedItems(const TESObjectREFR &arWorkshop,
                              const NiPoint3 &arTransl,
                              float aZRotation) throw() {
  auto first = Workshop_MovingStackedItemsA.begin();
  Workshop_StackLocationsValid = true;
  auto last = Workshop_MovingStackedItemsA.end();
  for (; first != last; ++first) {
    auto &item = *first;
    NiPointer<TESObjectREFR> sprefr;
    ReferenceHandles::GetSmartPointer(item.handle, sprefr);
    if (sprefr.ptr) {
      NiTransform parentTransformWS;
      parentTransformWS.m_Translate.x = arTransl.x;
      parentTransformWS.m_Translate.y = arTransl.y;
      parentTransformWS.m_Translate.z = arTransl.z;
      parentTransformWS.m_fScale = 1.0f;
      parentTransformWS.m_Rotate.Set(RotationMatrix::MakeZRotation(aZRotation));
      NiTransform childTransformWS = parentTransformWS * item.childTransform;
      NiPoint3 itemLoc = {childTransformWS.m_Translate.x,
                          childTransformWS.m_Translate.y,
                          childTransformWS.m_Translate.z};
      float itemRot = 0, y = 0, x = 0;
      childTransformWS.m_Rotate.ToEulerAnglesZYX(itemRot, y, x);
      float angle = itemRot;
      sprefr.ptr->SetLocationOnReference(itemLoc);
      sprefr.ptr->SetAngleOnReferenceZ(angle);
      AddUnique_Workshop_2(Workshop_UpdatePositionItemsA, sprefr.ptr->GetHandle());
      if (!IsLocationWithinBuildableArea(arWorkshop, itemLoc))
        Workshop_StackLocationsValid = false;
    }
  }
}
} // namespace Workshop
}   // namespace ns_Workshop_UpdateMovingStackedItems

// @f4 0x14020f8a0
namespace ns_Workshop_PrepareToMoveStackedItem {
extern "C" uint8_t Workshop_StackLocationsValid;
extern "C" void* Workshop_BuildableItemsMap_pTable;
extern "C" uint32_t Workshop_BuildableItemsMap_uiSize;
extern "C" void* Workshop_BuildableItemsMap_pTerminator;

struct FileData
{
    uint8_t unk00[0x14];
    uint32_t index;
};

struct TableEntry
{
    uint32_t key;
    uint32_t unk04;
    TableEntry* next;
};

struct Entity
{
    void** vtable;
    uint8_t unk08[0x12];
    uint8_t tag;
    uint8_t unk1b[0xc5];
    FileData* unkE0;
};

FileData* TESObjectREFR_GetOriginalObjectReference(Entity* object);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t index, int zero);
bool Workshop_ItemHasScrapComponents(Entity* object);
bool TESContainer_ContainerCanHoldForm(FileData* data);
void Workshop_AddMovingStackedItem(Entity* object, void* arg, float value);

void Workshop_PrepareToMoveStackedItem(Entity* object, void* arg, float value)
{
    Workshop_StackLocationsValid = 1;

    Entity* found = object->tag == 0x41 ? object : 0;
    FileData* data;
    if (found != 0)
        data = TESObjectREFR_GetOriginalObjectReference(object);
    else
        data = object->unkE0;
    uint32_t index = data->index;

    uint32_t local;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local, index, 0);

    void* table = Workshop_BuildableItemsMap_pTable;
    if (table != 0)
    {
        uint64_t bucket = (uint64_t)(Workshop_BuildableItemsMap_uiSize - 1) & (uint64_t)local;
        TableEntry* entry = (TableEntry*)((char*)table + (bucket << 4));
        if (entry != 0 && entry->next != 0)
        {
            void* sentinel = Workshop_BuildableItemsMap_pTerminator;
            TableEntry* node = entry;
            do
            {
                if (node->key == index)
                    goto foundPath;
                node = node->next;
            } while (node != 0 && node != sentinel);
        }
    }

    if (Workshop_ItemHasScrapComponents(object))
        goto foundPath;

    bool isNull = ((void* (*)(Entity*))object->vtable[0x5a8 / 8])(object) == 0;
    if (TESContainer_ContainerCanHoldForm(object->unkE0) && isNull)
        goto foundPath;

    ((void (*)(Entity*))object->vtable[0x580 / 8])(object);
    return;

foundPath:
    Workshop_AddMovingStackedItem(object, arg, value);
}
}   // namespace ns_Workshop_PrepareToMoveStackedItem

// @f4 0x14020f9b0
namespace ns_Workshop_PrepareMovingStackedWires {
// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155
template <int Bits, int Shift>
struct BSUntypedPointerHandle
{
    unsigned int m_handle;
};

// src: PDB 1.10.155
template <class T, class Handle>
struct BSPointerHandle : Handle
{
};

// src: PDB 1.10.155
struct BSHandleRefObject : NiRefObject
{
    using NiRefObject::DeleteThis;
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

namespace Workshop
{
    // src: PDB 1.10.155
    struct MovingStackedItem
    {
        NiPoint3 EditItemLoc;
        NiPoint3 EditItemRot;
        __declspec(align(16)) NiTransform ParentOffset;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    };
}

// src: PDB 1.10.155
template <class T>
struct BSTArrayConstIterator
{
    const T* pCurrent;
};

// src: PDB 1.10.155
template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
};

// src: PDB 1.10.155
struct HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
};

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155
template <class Interface>
struct BSPointerHandleSmartPointer : NiPointer<TESObjectREFR>
{
};

// src: PDB 1.10.155
struct EmptySplineFunctor
{
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern "C"
{
    extern BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator> Workshop_MovingStackedItemsA;
    extern BSTArray<unsigned __int64, BSTArrayHeapAllocator> Workshop_MovingStackedWiresA;

    // Q14: The lookup writes only its out pointer; its boolean result is independent.
    __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* handle,
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& object);
    void SplineUtils_ForEachAttachedSpline_lambda_1f28c847(TESObjectREFR* object, const EmptySplineFunctor& functor);
}

namespace Workshop
{
    void PrepareMovingStackedWires();
}

// src: PC_PDB_2019 0x14020f9b0
void Workshop::PrepareMovingStackedWires()
{
    // src: PDB 1.10.155
    const Workshop::MovingStackedItem* v2;
    TESObjectREFR* m_pObject;
    EmptySplineFunctor arFunc;
    BSTArrayIterator<Workshop::MovingStackedItem> _S106;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
    // Q14: Use the iterator's current pointer as the live range cursor.
    const Workshop::MovingStackedItem*& pBuffer = _S106.pCurrent;

    if (Workshop_MovingStackedWiresA.data != nullptr)
    {
        Workshop_MovingStackedWiresA.Deallocate();
        Workshop_MovingStackedWiresA.size = 0;
    }
    pBuffer = Workshop_MovingStackedItemsA.size == 0 ? nullptr : static_cast<const Workshop::MovingStackedItem*>(Workshop_MovingStackedItemsA.data);
    if (Workshop_MovingStackedItemsA.size == 0)
        v2 = nullptr;
    else
        v2 = static_cast<const Workshop::MovingStackedItem*>(Workshop_MovingStackedItemsA.data) + Workshop_MovingStackedItemsA.size;
    for (; pBuffer != v2; ++pBuffer)
    {
        spref.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&pBuffer->hRef, spref);
        m_pObject = spref.m_pObject;
        SplineUtils_ForEachAttachedSpline_lambda_1f28c847(spref.m_pObject, arFunc);
        if (m_pObject != nullptr)
        {
            BSHandleRefObject* handleRef = static_cast<BSHandleRefObject*>(m_pObject);
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&handleRef->m_uiRefCount)) & 0x3FF) == 0)
                handleRef->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_PrepareMovingStackedWires

// @f4 0x14020fa80
namespace ns_lambda_1f28c847_operator_call {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_Workshop_2(void* a, void* b);
extern "C" char Workshop_MovingStackedWiresA;

struct Cls {
    void* vtable;
};

extern "C" uint32_t lambda_1f28c847_operator_call(Cls* self, void* arg)
{
    void* local;
    void* result = TESObjectREFR_GetHandle(arg, &local);
    AddUnique_Workshop_2(&Workshop_MovingStackedWiresA, result);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x580 / 8]);
    fn(arg);
    return 1;
}
}   // namespace ns_lambda_1f28c847_operator_call

// @f4 0x14020fad0
namespace ns_lambda_1f28c847_helper_func_cdecl {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_Workshop_2(void* a, void* b);
extern "C" char Workshop_MovingStackedWiresA;

struct Cls {
    void* vtable;
};

extern "C" uint32_t lambda_1f28c847_helper_func_cdecl(Cls* self)
{
    void* local;
    void* result = TESObjectREFR_GetHandle(self, &local);
    AddUnique_Workshop_2(&Workshop_MovingStackedWiresA, result);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0xB0]);
    fn(self);
    return 1;
}
}   // namespace ns_lambda_1f28c847_helper_func_cdecl

// @f4 0x14020fb20
namespace ns_Workshop_CheckStackItem {
struct RefBase
{
    virtual void Reserved();
    virtual void Destroy();
    uint32_t refCount;          // 0x08
};

struct Object
{
    char pad00[0x20];
    RefBase ref;      // 0x20 (embedded, own vptr)
    char pad30[0xe0 - 0x30];
    void* component;            // 0xe0
};

struct Handle;
struct Manager;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle* handle, Object** out);
bool TESContainer_ContainerCanHoldForm(void* component);
bool Workshop_ItemCanBeMoved(Object* object);
bool HasSnapPoints_TESObjectREFR(Manager* self);
bool TESObjectREFR_IsSpline(Manager* self);
void TESObjectREFR_SetLinkedRef(Manager* self, Object* object, void* data);

extern void* WorkshopStackedItemParentObject_pForm;

static inline void* QueryTarget(Object* object)
{
    // virtual slot 0x5a8 / 8 on the object's primary vtable
    return (*(void* (***)(Object*))object)[0x5a8 / 8](object);
}

struct Manager
{
    void Workshop_CheckStackItem(Handle* handle, bool force);
};

void Manager::Workshop_CheckStackItem(Handle* handle, bool force)
{
    Object* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Object* object = found;
    if (object)
    {
        bool noTarget = QueryTarget(object) == 0;
        if ((!TESContainer_ContainerCanHoldForm(object->component) || !noTarget) && Workshop_ItemCanBeMoved(object)
            && (force || !HasSnapPoints_TESObjectREFR(this)) && !TESObjectREFR_IsSpline(this) && WorkshopStackedItemParentObject_pForm)
        {
            TESObjectREFR_SetLinkedRef(this, object, WorkshopStackedItemParentObject_pForm);
        }
        RefBase* ref = &object->ref;
        if ((_InterlockedExchangeAdd((long*)&ref->refCount, -1) - 1 & 0x3ff) == 0)
            ref->Destroy();
    }
}
}   // namespace ns_Workshop_CheckStackItem

// @f4 0x1402121a0
namespace ns_lambda_251a9a04_operator_call {
// TESDataHandler::ForEachFormOfType<<lambda_cc0c30fc9b1ae766fd9f33bf5711b2fa>>
extern "C" void TESDataHandler_ForEachFormOfType_lambda_cc0c30fc(void* aHandler, int aFormType, void* aFunctor);
// BGSListForm::ForEachInList<<lambda_251a9a0428dea41ea9ddd4e3921f872e>>
extern "C" void BGSListForm_ForEachInList_lambda_251a9a04(void* aList, void* aFunctor);

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_17;

struct TESFormLike {
    void* vftable;
    void* sourceFiles;
    char pad_10[0xa];
    unsigned char formType;  // +0x1a
};

struct LambdaClosure {
    unsigned char* retVal;  // +0x0  the outer result flag
    void* container;        // +0x8  captured array/list container
};

struct FormFunctor {
    void* pElements;       // +0x0  first element of the form array
};

struct RetValFunctor {
    unsigned char* retVal;  // +0x0  local result slot
    void* context;         // +0x8  captured context pointer
};

// <lambda_251a9a0428dea41ea9ddd4e3921f872e>::operator()  // src: PC_PDB_2019 0x1402121a0
bool lambda_251a9a04_operator_call(LambdaClosure* self, TESFormLike* aForm)
{
    if (aForm != nullptr)
    {
        int cFormType = aForm->formType;
        switch (cFormType)
        {
        case 4:
        {
            FormFunctor* container = (FormFunctor*)self->container;
            if (aForm != (TESFormLike*)container->pElements)
            {
                RetValFunctor functor;
                functor.retVal = reinterpret_cast<unsigned char*>(&aForm);
                functor.context = self->retVal;
                TESDataHandler_ForEachFormOfType_lambda_cc0c30fc((void*)BSTSingletonSDMBase_pinstanceS_17, 0x8f, &functor);
            }
            break;
        }
        case 0x5e:
        {
            unsigned char localResult = 0;
            RetValFunctor functor;
            functor.retVal = &localResult;
            functor.context = self->container;
            BGSListForm_ForEachInList_lambda_251a9a04(aForm, &functor);
            *self->retVal |= localResult;
            break;
        }
        }
    }

    return *self->retVal == 0;
}
}   // namespace ns_lambda_251a9a04_operator_call

// @f4 0x140212270
namespace ns_lambda_cc0c30fc_operator_call {
// src: reasoned (a form: flag bit 5 at 0x10 marks it deleted)
struct Form
{
    bool IsDeleted() const { return (flags >> 5) & 1; }

    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
};

// src: reasoned (the player data: the current form at 0xC10)
struct Player
{
    uint8_t         unk000[0xC10];
    Form* current; // 0xC10
};

Player* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool              Workshop_WorkshopCanShowRecipe(void* reference, Form* form);

// src: reasoned (the search: the form looked for, and where to record a hit)
struct Search
{
    int32_t lambda_cc0c30fc_operator_call(void* reference);

    Form** form;  // 0x00
    bool*            found; // 0x08
};

// Records a hit when the reference matches the form (or any form, when it is the player's current one). Always continues.
int32_t Search::lambda_cc0c30fc_operator_call(void* reference)
{
    if (*form && !(*form)->IsDeleted())
    {
        Player* player = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        if (Workshop_WorkshopCanShowRecipe(reference, player->current == *form ? NULL : *form))
            *found = true;
    }
    return 1;
}
}   // namespace ns_lambda_cc0c30fc_operator_call

// @f4 0x140212650
namespace ns_Workshop_GetWorkshopContainer {
class BGSKeyword;
class TESObjectREFR;

struct BaseForm {
    void* vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

class RefCountedPart {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
};

class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    void* vtable;
    void* field08;
    void* field10;
    void* field18;
    RefCountedPart refPart;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    BaseForm* baseForm;
};

struct SmartPtr {
    TESObjectREFR* ptr;
};

extern BGSKeyword* Workshop_WorkshopContainerLinkKeyword_pForm;
bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
const uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* handle);

// Workshop_GetWorkshopContainer: points out at the reference's linked reference, or at its own handle for one form type.
void Workshop_GetWorkshopContainer(TESObjectREFR* self, SmartPtr& out)
{
    if (self->baseForm->formType == 0x1f) {
        uint32_t handle;
        const uint32_t* h = TESObjectREFR_GetHandle(self, &handle);
        ResolveHandle(h, out);
        return;
    }
    TESObjectREFR* linked = self->GetLinkedRef(Workshop_WorkshopContainerLinkKeyword_pForm);
    TESObjectREFR* old = out.ptr;
    if (old != linked) {
        if (linked) _InterlockedIncrement((long*)&linked->refPart.refCount);
        out.ptr = linked;
        if (old) {
            RefCountedPart* part = &old->refPart;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
                part->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_GetWorkshopContainer

// @f4 0x140212850
namespace ns_lambda_9f4fa36a_operator_call {
class BGSKeyword;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x14014f2a0
class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

// src: PC_PDB_2019 0x140243fc0
template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    void* pArray;
    unsigned int uiSize;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class layout: arrayOfForms at +0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;
};

// src: PC_PDB_2019 (class layouts)
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    void* pPickupSound;
    void* pPutdownSound;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int uiDescriptionID;
};

struct BGSConstructibleObjectData
{
    unsigned short usNumConstructed;
    unsigned short usWorkshopPriority;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    void* pRequiredItemA;                                  // +0x50
    void* Conditions;                                      // +0x58
    TESForm* pCreatedItem;                                 // +0x60
    BGSKeyword* pBenchKeyword;                             // +0x68
    BGSConstructibleObjectData Data;                       // +0x70
    BGSTypedKeywordValueArray<9> FilterKeywordA;           // +0x78
};

// The scatter table (BSTHashMap<unsigned int, unsigned int>); src: PC_PDB_2019 (callee names)
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, PreviousValueFunctor& arFunctor);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    __forceinline void SetAt(Key akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

    __forceinline void Insert(const Key& akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>::Table
{
};

// The two created-item -> recipe maps the workshop builds (names unknown).
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_ScrappableItemsMap_at_8;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap_at_8;

// src: reasoned name (form type of BGSListForm)
const unsigned char kFormType_BGSListForm = 0x5e;

// <lambda_2d05d3c4a723e7b941bfcf93fc91bcfe>: compiled out of line at 0x140212a90.
struct lambda_2d05d3c4a723e7b941bfcf93fc91bcfe
{
    bool& scrappable;
    BGSConstructibleObject*& precipe;

    BSContainer::ForEachResult lambda_2d05d3c4_operator_call(TESForm* apForm) const;
};

// <lambda_9f4fa36a795b03867aa439c5b8cce08c> (by-reference capture of the filter keyword)
struct lambda_9f4fa36a795b03867aa439c5b8cce08c
{
    BGSKeyword* const& rpFilterKeyword;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140212850
BSContainer::ForEachResult lambda_9f4fa36a795b03867aa439c5b8cce08c::operator()(TESForm* apForm) const
{
    BGSConstructibleObject* precipe = static_cast<BGSConstructibleObject*>(apForm);
    if (precipe && !static_cast<bool>((precipe->iFormFlags >> 5) & 1))
    {
        TESForm* pCreatedItem = precipe->pCreatedItem;
        if (pCreatedItem)
        {
            bool scrappable = rpFilterKeyword ? precipe->FilterKeywordA.HasKeyword(rpFilterKeyword) : false;
            if (pCreatedItem->cFormType == kFormType_BGSListForm)
            {
                lambda_2d05d3c4a723e7b941bfcf93fc91bcfe kFunctor = { scrappable, precipe };
                BGSListForm* pList = static_cast<BGSListForm*>(pCreatedItem);
                for (TESForm* pForm : pList->arrayOfForms)
                {
                    if (kFunctor.lambda_2d05d3c4_operator_call(pForm) == BSContainer::kStop)
                        break;
                }
            }
            else if (scrappable)
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                Workshop_ScrappableItemsMap_at_8.Insert(uiFormID, uiRecipeID);
            }
            else if (!TESContainer::ContainerCanHoldForm(pCreatedItem))
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                Workshop_BuildableItemsMap_at_8.Insert(uiFormID, uiRecipeID);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_9f4fa36a_operator_call

// @f4 0x140212a90
namespace ns_lambda_2d05d3c4_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern unsigned char Workshop_ScrappableItemsMap_at_8[];
extern unsigned char Workshop_BuildableItemsMap_at_8[];
extern void* Workshop_ScrappableItemsMap_pTable;
extern void* Workshop_BuildableItemsMap_pTable;
unsigned char BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void*);
unsigned char TESContainer_ContainerCanHoldForm(Object3*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

int lambda_2d05d3c4_operator_call(Object* apArg1, Object3* apArg2)
{
    int tmp;
    int tmp2;
    int tmp3;
    char tmp4;
    unsigned __int64 value10 = (unsigned __int64)apArg2;
    if (apArg2 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            Object5* value2 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value3 = apArg2->m14;
            tmp3 = value2->m14;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, value3, 0);
            int value4 = tmp2;
            if ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8, Workshop_ScrappableItemsMap_pTable, tmp2, &tmp, &tmp3, &tmp4)) != 0)
            {
                return 1;
            }
            do
            {
                BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8);
            } while ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8, Workshop_ScrappableItemsMap_pTable, value4, &tmp, &tmp3, &tmp4)) == 0);
            return 1;
        }
        unsigned __int64 value9 = (unsigned __int64)apArg2;
        if (TESContainer_ContainerCanHoldForm(apArg2) == 0)
        {
            Object5* value6 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value7 = apArg2->m14;
            tmp3 = value6->m14;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, value7, 0);
            int value8 = tmp2;
            if ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8, Workshop_BuildableItemsMap_pTable, tmp2, &tmp, &tmp3, &tmp4)) == 0)
            {
                do
                {
                    BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8);
                } while ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8, Workshop_BuildableItemsMap_pTable, value8, &tmp, &tmp3, &tmp4)) == 0);
            }
            value9 = value8;
        }
        value10 = value9;
    }
    return 1;
}
}   // namespace ns_lambda_2d05d3c4_operator_call

// @f4 0x140212c30
namespace ns_Workshop_ClearItemRecipeMaps {
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

struct RecipeMapEntry {
    unsigned int itemID;
    unsigned int recipeID;
    RecipeMapEntry* next;
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>,
    8>> RecipeMapKernel;

struct RecipeMap {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const RecipeMapEntry* endOfChain;
    unsigned char allocatorPadding[8];
    RecipeMapEntry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

extern "C" RecipeMap Workshop_ScrappableItemsMap;
extern "C" RecipeMap Workshop_BuildableItemsMap;

namespace Workshop {
// src: PC_PDB_2019 0x140212c30
void ClearItemRecipeMaps() {
    RecipeMapEntry* entry = Workshop_ScrappableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_ScrappableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_ScrappableItemsMap.capacity = 0;
    }
    Workshop_ScrappableItemsMap.ResetFreeEntries();

    entry = Workshop_BuildableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_BuildableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_BuildableItemsMap.capacity = 0;
    }
    Workshop_BuildableItemsMap.ResetFreeEntries();
}
}
}   // namespace ns_Workshop_ClearItemRecipeMaps

// @f4 0x140212d50
namespace ns_lambda_1ffa9604_operator_call {
struct Context;

extern Context* Workshop_WorkshopKeyword_pForm;

struct Filter
{
    virtual void unk00();
    virtual bool Accepts(Context* context, void* unk) throw(); // slot 1
};

struct Item
{
    uint8_t          unk00[0x50];
    Filter filter; // 0x50
};

struct List;

Item** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(List* list) throw(); // reserves a slot

struct Collector
{
    uint32_t lambda_1ffa9604_operator_call(Item* item);

    List* list; // 0x00
};

// Adds the item to the list when its filter accepts the current context; always returns 1.
uint32_t Collector::lambda_1ffa9604_operator_call(Item* item)
{
    if (Workshop_WorkshopKeyword_pForm && item->filter.Accepts(Workshop_WorkshopKeyword_pForm, NULL))
    {
        Item** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(list);
        if (slot)
        {
            *slot = item;
        }
    }
    return 1;
}
}   // namespace ns_lambda_1ffa9604_operator_call

// @f4 0x140212dc0
namespace ns_lambda_d67039b4_operator_call {
void TESObjectCELL_ForEachReference_lambda_1ffa9604(void*, void*);

int lambda_d67039b4_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_ForEachReference_lambda_1ffa9604(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace ns_lambda_d67039b4_operator_call

// @f4 0x140212e10
namespace ns_lambda_3f2169cc_operator_call {
struct Form;

struct Point3
{
    float x;
    float y;
    float z;
};

// Four floats on a 16-byte boundary, the last one unused.
union AlignedPoint
{
    __m128 quad;
    struct
    {
        float x;
        float y;
        float z;
        float w;
    } lanes;
};

// The interface the reference carries at +0x50.
struct KeywordHolder
{
    virtual ~KeywordHolder();
    virtual bool HasKeyword(Form* keyword, unsigned int data);
};

struct Reference
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    KeywordHolder keywords;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    __m128 position;
};

extern Form* Workshop_WorkshopKeyword_pForm;

bool Workshop_IsReferenceWithinBuildableArea(Reference* reference, void* filter);

// The state a search for the closest matching reference keeps between calls.
struct ClosestReferenceSearch
{
    const Point3* origin;
    float* closestDistanceSquared;
    void* filter;
    Reference** closest;

    int lambda_3f2169cc_operator_call(Reference* reference);
};

// Keeps the reference if it carries the keyword, is closer than the closest so far and passes the filter.
int ClosestReferenceSearch::lambda_3f2169cc_operator_call(Reference* reference)
{
    Form* keyword = Workshop_WorkshopKeyword_pForm;
    if (keyword && reference->keywords.HasKeyword(keyword, 0))
    {
        AlignedPoint point;
        point.lanes.x = origin->x;
        point.lanes.y = origin->y;
        point.lanes.z = origin->z;
        __m128 offset = _mm_sub_ps(reference->position, point.quad);
        offset = _mm_mul_ps(offset, offset);
        __m128 rest = _mm_shuffle_ps(offset, offset, 0x99);
        offset = _mm_add_ss(offset, rest);
        rest = _mm_shuffle_ps(rest, rest, 0x55);
        offset = _mm_add_ss(offset, rest);
        float distanceSquared = _mm_cvtss_f32(offset);
        if (!(distanceSquared >= *closestDistanceSquared) && Workshop_IsReferenceWithinBuildableArea(reference, filter))
        {
            *closestDistanceSquared = distanceSquared;
            *closest = reference;
        }
    }
    return 1;
}
}   // namespace ns_lambda_3f2169cc_operator_call

// @f4 0x140212f10
namespace ns_lambda_1b331e43_operator_call {
struct PackageForm {
    void* GetLinked() const { return (flags & 1) ? 0 : linked; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* linked;
};

void TESObjectCELL_ForEachReference_lambda_3f2169cc(PackageForm* form, void* data);

struct MatchContext {
    PackageForm** target;
    void* data;
};

// Visitor: handles form when it links to the same thing as the target; always continues.
uint32_t lambda_1b331e43_operator_call(MatchContext* context, PackageForm* form) {
    if (form->GetLinked() == (*context->target)->GetLinked()) {
        TESObjectCELL_ForEachReference_lambda_3f2169cc(form, context->data);
    }
    return 1;
}
}   // namespace ns_lambda_1b331e43_operator_call

// @f4 0x140212f80
namespace ns_lambda_36dd993d_operator_call {
struct Arg;
struct Target;
void Workshop_AggregateItemAndCount_TESBoundObject(Target* target);

struct Holder {
    Target* target;
};

// Handles the target when the flag is set; always continues.
int lambda_36dd993d_operator_call(Holder* holder, Arg* arg, int flag)
{
    if (flag)
        Workshop_AggregateItemAndCount_TESBoundObject(holder->target);
    return 1;
}
}   // namespace ns_lambda_36dd993d_operator_call

// @f4 0x140212fb0
namespace ns_Workshop_FindAndRemoveHolotapeFromTerminal {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void* TESObjectREFR_HasContainer(void*);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_36a0db9a(void*, void*);
void TESObjectREFR_AddInventoryItem(void*, void*, void*, uint32_t, void*, void*, void*);
extern void* pPlayer_2;
}

struct ReadLockGuard {
    void* lock;
    ReadLockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormBase {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct InvItem {
    FormBase* object;
    void* stack;
};

struct InvArray {
    InvItem* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    bool empty() const { return size == 0; }
    InvItem* begin() const { return empty() ? 0 : data; }
    InvItem* end() const { return empty() ? 0 : data + size; }
};

struct InvList {
    uint8_t pad0[0x58];
    InvArray items;
    uint8_t pad70[0x8];
    uint64_t rwLock;
};

struct RefrObj {
    uint8_t pad0[0xe0];
    FormBase* baseObj;
    uint8_t padE8[0x10];
    InvList* invList;
};

struct ContainerClosure {
    void* scratch;
    FormBase*** foundPtr;
};

struct SmartPtrArg {
    void* ptr;
    SmartPtrArg() : ptr(0) {}
    SmartPtrArg(const SmartPtrArg& o) : ptr(o.ptr) {}
};

extern "C" void Workshop_FindAndRemoveHolotapeFromTerminal(RefrObj* self) {
    if (self->baseObj->formType != 0x37) {
        return;
    }

    FormBase* found = 0;
    {
        FormBase** foundPtr = &found;
        InvList* inv = self->invList;
        if (inv) {
            ReadLockGuard guard(&inv->rwLock);
            InvItem* it = inv->items.begin();
            InvItem* end = inv->items.end();
            if (it != end) {
                FormBase* obj = it->object;
                if (obj && obj->formType == 0x32) {
                    *foundPtr = obj;
                }
            }
        } else {
            void* cont = TESObjectREFR_HasContainer(self);
            if (cont) {
                void* scratch = BGSInventoryItem_GetScratchItem();
                ContainerClosure closure;
                closure.scratch = scratch;
                closure.foundPtr = &foundPtr;
                TESContainer_ForEachContainerObject_lambda_36a0db9a(cont, &closure);
            }
        }
    }

    if (found) {
        SmartPtrArg extra;
        TESObjectREFR_AddInventoryItem(pPlayer_2, found, &extra, 1, 0, 0, 0);
    }
}
}   // namespace ns_Workshop_FindAndRemoveHolotapeFromTerminal

// @f4 0x1402190a0
namespace ns_lambda_e8f54d4d_operator_call {
struct Target;
void Workshop_HandleUnsupportedItem(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e8f54d4d_operator_call(Target** slot)
{
    Workshop_HandleUnsupportedItem(*slot);
    return 1;
}
}   // namespace ns_lambda_e8f54d4d_operator_call

// @f4 0x1402190d0
namespace ns_lambda_d513ff40_operator_call {
extern "C" void bhkNPCollisionObject_GetAabb(void* self, void* out);

struct Bounds {
    __m128 min;
    __m128 max;
};

extern "C" int32_t lambda_d513ff40_operator_call(void** self, void* arg)
{
    Bounds bounds;
    bhkNPCollisionObject_GetAabb(arg, &bounds);
    Bounds* target = reinterpret_cast<Bounds*>(*self);
    target->min = _mm_min_ps(target->min, bounds.min);
    target->max = _mm_max_ps(target->max, bounds.max);
    return 0;
}
}   // namespace ns_lambda_d513ff40_operator_call

// @f4 0x140219a50
namespace ns_lambda_292d6e88_operator_call {
uint64_t ExtraDataList_IsPowerLink(uint64_t, uint32_t);
uint64_t ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void lambda_292d6e88_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(value131 + 0x14);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value191 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x100);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value241);
            const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value351 + 0x14);
            const uint64_t callResult411 = ExtraDataList_IsPowerLink(value281, value381);
            if (!(static_cast<uint8_t>(callResult411) != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value541 + 0x100);
                ExtraDataList_AddPowerLink(value631, value601, 0);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                reinterpret_cast<DispatchInterface_56*>(value751)->Invoke(0x200);
            }
        }
    }
}
}   // namespace ns_lambda_292d6e88_operator_call

// @f4 0x140219ae0
namespace ns_lambda_f78f5459_operator_call {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int lambda_f78f5459_operator_call(Holder* object, void* source)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(source, object->first, *value);
    return 1;
}
}   // namespace ns_lambda_f78f5459_operator_call

// @f4 0x140219b10
namespace ns_lambda_df449300_operator_call {
// An axis-aligned box.
struct Box
{
    __m128 min;
    __m128 max;
};

extern Box Workshop_EditItemAABB; // the accumulated bounds

void bhkNPCollisionObject_GetAabb(void* object, Box* box);

struct Visitor
{
    int lambda_df449300_operator_call(void* object);
};

// Grows the global bounds by the object's box.
int Visitor::lambda_df449300_operator_call(void* object)
{
    Box box;
    bhkNPCollisionObject_GetAabb(object, &box);
    Workshop_EditItemAABB.min = _mm_min_ps(Workshop_EditItemAABB.min, box.min);
    Workshop_EditItemAABB.max = _mm_max_ps(Workshop_EditItemAABB.max, box.max);
    return 0;
}
}   // namespace ns_lambda_df449300_operator_call

// @f4 0x140219b60
namespace ns_lambda_df449300_helper_func_cdecl {
// The global lower and upper bounds.  src: reasoned name
extern "C" __m128 Workshop_EditItemAABB;
extern "C" __m128 Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;

// The callee that fills the bounds record.  src: traced callee
extern "C" bool bhkNPCollisionObject_GetAabb(void* self, void* pOut);

// Expands the global bounds with the object's bounds.  src: reasoned name
uint32_t lambda_df449300_helper_func_cdecl(void* self)
{
    __m128 local[2];
    bhkNPCollisionObject_GetAabb(self, local);

    __m128 lo = Workshop_EditItemAABB;
    __m128 hi = Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;
    lo = _mm_min_ps(lo, local[0]);
    hi = _mm_max_ps(hi, local[1]);
    Workshop_EditItemAABB = lo;
    Workshop_EditItemAABB_m_max_m_quad_m128_f32_0 = hi;
    return 0;
}
}   // namespace ns_lambda_df449300_helper_func_cdecl

// @f4 0x140219bc0
namespace ns_lambda_fa8d5452_operator_call {
struct EventSource;
struct EventTarget
{
    const void* dispatch;
    EventSource* source;
    uint32_t flags;

    bool NeedsReset() const { return (flags >> 11) & 1; }
};

void TESObjectREFR_Enable(EventTarget* target, bool enabled);

uint32_t lambda_fa8d5452_operator_call(void*, EventTarget* target)
{
    if (target->NeedsReset())
        TESObjectREFR_Enable(target, false);
    return 1;
}
}   // namespace ns_lambda_fa8d5452_operator_call

// @f4 0x140219bf0
namespace ns_lambda_fa8d5452_helper_func_cdecl {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t lambda_fa8d5452_helper_func_cdecl(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    TESObjectREFR_Enable(arg1, 0);
    return 1;
}
}   // namespace ns_lambda_fa8d5452_helper_func_cdecl

// @f4 0x140219c40
namespace ns_lambda_81d1e7e1_operator_call {
uint64_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(uint64_t);

uint32_t lambda_81d1e7e1_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(value2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    return 1;
}
}   // namespace ns_lambda_81d1e7e1_operator_call

// @f4 0x140219c80
namespace ns_lambda_77b646b0_operator_call {
struct lambda_77b646b0_operator_call_Ref
{
    bool IsFlagged() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

void TESObjectREFR_Enable(lambda_77b646b0_operator_call_Ref* ref, void* arg);

// Reasoned: functor; processes flagged references (bit 11 at 0x10); continues.
struct lambda_77b646b0_operator_call_Functor
{
    int32_t lambda_77b646b0_operator_call(lambda_77b646b0_operator_call_Ref* ref);
};

int32_t lambda_77b646b0_operator_call_Functor::lambda_77b646b0_operator_call(lambda_77b646b0_operator_call_Ref* ref)
{
    if (ref->IsFlagged())
        TESObjectREFR_Enable(ref, NULL);
    return 1;
}
}   // namespace ns_lambda_77b646b0_operator_call

// @f4 0x140219cb0
namespace ns_lambda_77b646b0_helper_func_cdecl {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t lambda_77b646b0_helper_func_cdecl(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    TESObjectREFR_Enable(arg1, 0);
    return 1;
}
}   // namespace ns_lambda_77b646b0_helper_func_cdecl

// @f4 0x140219cf0
namespace ns_Workshop_ExpandActiveEdit {
extern unsigned char Workshop_ExpandActiveEditRequested;

void Workshop_ExpandActiveEdit()
{
    Workshop_ExpandActiveEditRequested = 1;
}
}   // namespace ns_Workshop_ExpandActiveEdit

// @f4 0x1402350a0
namespace ns_BSTScrapSet_TESObjectREFR_ctor_u_int {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_TESObjectREFR_ctor_u_int(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ctor_u_int

// @f4 0x140235140
namespace ns_BSTSmallArray_unsigned_int_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_unsigned_int_4_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_unsigned_int_4_ctor

// @f4 0x1402359f0
namespace ns_hkLocalArray_hknpShapeInstance_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpShapeInstance {
    uint8_t data[0x80];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeInstance>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpShapeInstance>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpShapeInstance_ctor

// @f4 0x140235a70
namespace ns_hkLocalArray_hkAabb_ctor {
// Lifo allocator state.  src: PDB 1.10.155
struct hkLifoAllocator
{
    char  pad0[0x10];
    int   m_slabSize;  // +0x10
    char  pad14[4];
    char* m_cur;       // +0x18
    char* m_end;       // +0x20
};

// Array element type (32 bytes).  src: PDB 1.10.155
struct hkAabb
{
    char data[0x20];
};

// Local array with inline storage from the thread's lifo allocator.  src: PDB 1.10.155
struct hkLocalArray_hkAabb
{
    hkAabb* m_data;          // +0x00
    int     m_size;          // +0x08
    int     m_capacityAndFlags; // +0x0c
    hkAabb* m_localMemory;   // +0x10
    int     m_initialCapacity; // +0x18

    hkLocalArray_hkAabb* hkLocalArray_hkAabb_ctor(int capacity);
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID  src: PDB 1.10.155
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

hkAabb* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int sizeInBytes, char* current);  // allocateFromNewSlab  src: PDB 1.10.155

hkLocalArray_hkAabb* hkLocalArray_hkAabb::hkLocalArray_hkAabb_ctor(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = nullptr;
    m_size = 0;

    hkAabb* current = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        current = (hkAabb*)allocator->m_cur;
        int sizeInBytes = (32 * capacity + 127) & 0xFFFFFF80;
        char* newCurrent = (char*)current + sizeInBytes;
        if (sizeInBytes > allocator->m_slabSize || newCurrent > allocator->m_end)
            current = (hkAabb*)hkLifoAllocator_allocateFromNewSlab(allocator, sizeInBytes, newCurrent);
        else
            allocator->m_cur = newCurrent;
    }
    m_data = current;
    m_localMemory = current;
    m_capacityAndFlags = capacity | 0x80000000;
    return this;
}
}   // namespace ns_hkLocalArray_hkAabb_ctor

// @f4 0x140235ba0
namespace ns_Workshop_CheckBuildRadiusCollector_ctor {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    void* m90; // +0x90
    void* m98; // +0x98
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char Workshop_CheckBuildRadiusCollector_vftable[];

Object* Workshop_CheckBuildRadiusCollector_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = hknpCollisionQueryCollector_vftable;
    apArg1->m8 = 0;
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    apArg1->m0 = hknpClosestHitCollector_vftable;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    (&apArg1->m78)[0] = 0;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    (&apArg1->m8)[0] |= 1;
    apArg1->m90 = apArg3;
    (&apArg1->m0)[0] = Workshop_CheckBuildRadiusCollector_vftable;
    (&apArg1->m98)[0] = apArg2;
    return apArg1;
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_ctor

// @f4 0x140235c90
namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_Workshop(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop

// @f4 0x140235ca0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop_2 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_Workshop_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop_2

// @f4 0x140235cb0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop_3 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_Workshop_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_Workshop_3

// @f4 0x140235cc0
namespace ns_Workshop_DeletedItemInfo_ctor {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair* Workshop_DeletedItemInfo_ctor(int a_first, int a_second);
};

// Sets both values and returns the pair.
IntPair* IntPair::Workshop_DeletedItemInfo_ctor(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace ns_Workshop_DeletedItemInfo_ctor

// @f4 0x140235cd0
namespace ns_hknpCollisionFilter_FilterInput_ctor {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* hknpCollisionFilter_FilterInput_ctor(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_hknpCollisionFilter_FilterInput_ctor

// @f4 0x140235cf0
namespace ns_Workshop_FindMagnetismRefrenceAlongLook_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the default value

struct Object
{
    Object* Workshop_FindMagnetismRefrenceAlongLook_ctor();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_FindMagnetismRefrenceAlongLook_ctor()
{
    value = BSUntypedPointerHandle_21_5_hNull;
    return this;
}
}   // namespace ns_Workshop_FindMagnetismRefrenceAlongLook_ctor

// @f4 0x140235d00
namespace ns_SplineUtils_FindOtherEndpointFunc_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
struct DefaultedRecord { uint32_t identifier; uint32_t value; uint32_t flags; };
DefaultedRecord *SplineUtils_FindOtherEndpointFunc_ctor(DefaultedRecord *record, const uint32_t *identifier) {
  record->identifier = *identifier; record->value = BSUntypedPointerHandle_21_5_hNull; uint32_t *f = &record->flags; *f = 0;
  return record;
}
}   // namespace ns_SplineUtils_FindOtherEndpointFunc_ctor

// @f4 0x140235d20
namespace ns_Workshop_ForwardCastCollector_ctor {
// addr: 0x140235d20
// src: public symbol name, PC_PDB_2019 0x140235d20 (Workshop::ForwardCastCollector::ForwardCastCollector, param arWorld)

extern void* hknpCollisionQueryCollector_vftable[];            // hknpCollisionQueryCollector vftable
extern void* hknpClosestHitCollector_vftable[];            // hknpClosestHitCollector vftable
extern void* Workshop_ForwardCastCollector_vftable[];            // Workshop::ForwardCastCollector vftable
extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;   // early out hit fraction reset value

struct hknpBSWorld;

struct hknpBodyInfo
{
    uint32_t bodyId[1];       // 0x00
    uint16_t shapeTag[1];     // 0x04
    uint32_t shapeKey;        // 0x08
    uint32_t filterInfo;      // 0x0c
    void* userData;           // 0x10
};

struct hknpCollisionResult
{
    __m128 position;                      // 0x00
    __m128 normal;                        // 0x10
    float fraction;                       // 0x20
    hknpBodyInfo queryBodyInfo; // 0x28
    hknpBodyInfo hitBodyInfo;   // 0x40
    void* hitResult;                      // 0x58

    void clear()
    {
        hitResult = 0;
        position = _mm_setzero_ps();
        fraction = 3.402820018375656e+38f;
        normal = _mm_setzero_ps();
        queryBodyInfo.bodyId[0] = 0x7fffffff;
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.shapeTag[0] = 0xffff;
        queryBodyInfo.filterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId[0] = 0x7fffffff;
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.shapeTag[0] = 0xffff;
        hitBodyInfo.filterInfo = 0;
        hitBodyInfo.userData = 0;
    }
};

struct hkBool
{
    char value;

    hkBool& operator=(bool aValue)
    {
        value = aValue;
        return *this;
    }
};

struct ForwardCastCollector_140235d20
{
    void* vftable;                              // 0x00
    uint32_t hints;                             // 0x08
    __m128 earlyOutHitFraction;                 // 0x10
    hknpCollisionResult hit;          // 0x20
    hkBool hasHit;                    // 0x80
    uint8_t pad81[0x90 - 0x81];
    const hknpBSWorld* pPhysicsWorld; // 0x90

    void reset()
    {
        earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
        hit.clear();
        hasHit = false;
    }

    ForwardCastCollector_140235d20* Workshop_ForwardCastCollector_ctor(const hknpBSWorld& arWorld);
};

ForwardCastCollector_140235d20* ForwardCastCollector_140235d20::Workshop_ForwardCastCollector_ctor(const hknpBSWorld& arWorld)
{
    vftable = hknpCollisionQueryCollector_vftable;
    hints = 0;
    earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    vftable = hknpClosestHitCollector_vftable;
    hit.clear();
    reset();
    vftable = Workshop_ForwardCastCollector_vftable;
    pPhysicsWorld = &arWorld;
    return this;
}
}   // namespace ns_Workshop_ForwardCastCollector_ctor

// @f4 0x140235e10
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* SplineUtils_GatherDirectlyConnectedSplines_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::SplineUtils_GatherDirectlyConnectedSplines_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_ctor

// @f4 0x140235e80
namespace ns_Workshop_GroundInfo_ctor {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObjectREFR;

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct RefArray {
    RefArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class NiPoint3 {
public:
    NiPoint3() {}

    float x;
    float y;
    float z;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}

    uint32_t m_serialAndIndex;
};

namespace Workshop {

struct GroundInfo {
    GroundInfo();

    RefArray SupportingRefsA;            // 00
    NiPoint3 ForwardClampPosWS;          // 18
    TESObjectREFR* pSettledRef;          // 28
    TESObjectREFR* pCeilingRef;          // 30
    float GroundHeight;                  // 38
    float GroundHeightAtCenter;          // 3C
    float CeilingHeight;                 // 40
    float DepthSunk;                     // 44
    float BoundHeight;                   // 48
    float BoundMaxZ;                     // 4C
    hknpBodyId SettledBody;              // 50
    hknpBodyId CeilingBody;              // 54
    bool SinkValid;                      // 58
    bool IsGround;                       // 59
    bool Unsupported;                    // 5A
    bool Intersects;                     // 5B
};

// src: PC_PDB_2019 0x140235e80
GroundInfo::GroundInfo()
    : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX), CeilingHeight(-FLT_MAX),
      DepthSunk(-FLT_MAX), BoundHeight(0.0f), BoundMaxZ(0.0f), SinkValid(true), IsGround(false), Unsupported(false),
      Intersects(false)
{
}

}
}   // namespace ns_Workshop_GroundInfo_ctor

// @f4 0x140235ee0
namespace ns_Workshop_GroundIntersectCollector_ctor {
struct GroundIntersectCollector;

struct GroundIntersectCollector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    void* m98;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char Workshop_GroundIntersectCollector_vftable[];

GroundIntersectCollector* Workshop_GroundIntersectCollector_ctor(GroundIntersectCollector* apThis, void* arWorld, void* apIgnore)
{
    apThis->m0 = hknpCollisionQueryCollector_vftable;
    apThis->m8 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    apThis->m0 = hknpClosestHitCollector_vftable;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m8)[0] |= 1;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = Workshop_GroundIntersectCollector_vftable;
    (&apThis->m98)[0] = apIgnore;
    return apThis;
}
}   // namespace ns_Workshop_GroundIntersectCollector_ctor

// @f4 0x140235fd0
namespace ns_ExamineConfirmMenu_ICallback_ctor {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char ExamineConfirmMenu_ICallback_vftable;
Obj* ExamineConfirmMenu_ICallback_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &ExamineConfirmMenu_ICallback_vftable; return self; }
}   // namespace ns_ExamineConfirmMenu_ICallback_ctor

// @f4 0x140235ff0
namespace ns_IMessageBoxCallback_ctor {
extern void* IMessageBoxCallback_vftable[];

void** IMessageBoxCallback_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = IMessageBoxCallback_vftable;
	return apThis;
}
}   // namespace ns_IMessageBoxCallback_ctor

// @f4 0x14023a040
namespace ns_hkLocalArray_hknpShapeInstance_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Reference-counted object with a 16-bit count; a zero memory size marks a static object.
class ReferencedObject
{
public:
    virtual ~ReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    union
    {
        struct
        {
            uint16_t referenceCount;
            uint16_t memorySize;
        };
        volatile long countAndSize;
    };

    void RemoveReference()
    {
        if (memorySize != 0)
        {
            long previous;
            long updated;
            do
            {
                previous = countAndSize;
                updated = (previous & 0xffff0000) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&countAndSize, updated, previous) != previous);
            if (static_cast<uint16_t>(updated) == 0)
                DeleteThis();
        }
    }
};

// Array element; only its object reference needs releasing.
struct Element
{
    char unk00[0x50];
    ReferencedObject* object;
    char unk58[0x28];

    void Release()
    {
        if (object)
            object->RemoveReference();
        object = 0;
    }
};

// Thread stack allocator: blocks are freed in reverse order of allocation.
struct StackAllocator
{
    void* unk00;
    void* unk08;
    int32_t slabSize;
    int32_t unk14;
    char* current;
    void* unk20;
    char* firstNonStackEnd;
};

void hkLifoAllocator_slowBlockFree(StackAllocator* allocator, void* block, int32_t size);

inline void FreeStackBlock(StackAllocator* allocator, void* block, int32_t size)
{
    int32_t alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && static_cast<char*>(block) + alignedSize == allocator->current &&
        allocator->firstNonStackEnd != block)
        allocator->current = static_cast<char*>(block);
    else
        hkLifoAllocator_slowBlockFree(allocator, block, alignedSize);
}

// Heap allocator used for array storage.
class HeapAllocator
{
public:
    virtual ~HeapAllocator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void FreeBuffer(void* buffer, int32_t size);
};

extern unsigned long hkMemoryRouter_s_memoryRouter; // thread slot of the memory router
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator* Heap() { return &hkContainerHeapAllocator_s_alloc; }

// Array that starts in a block of the thread stack allocator.
struct LocalElementArray
{
    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
    Element* localMemory;
    int32_t initialCapacity;

    void hkLocalArray_hknpShapeInstance_dtor();
};

// Destroys the array: releases the elements, returns the stack block and frees any heap storage.
void LocalElementArray::hkLocalArray_hknpShapeInstance_dtor()
{
    Element* elements = data;
    if (localMemory == elements)
    {
        for (int32_t index = size - 1; index >= 0; --index)
            elements[index].Release();
        size = 0;
    }
    FreeStackBlock(static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)), localMemory,
                   (initialCapacity * static_cast<int32_t>(sizeof(Element)) + 127) & ~127);
    elements = data;
    for (int32_t index = size - 1; index >= 0; --index)
        elements[index].Release();
    size = 0;
    if (capacityAndFlags >= 0)
        Heap()->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    data = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkLocalArray_hknpShapeInstance_dtor

// @f4 0x14023a1e0
namespace ns_hkLocalArray_hkAabb_dtor {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long slot);
extern "C" void hkLifoAllocator_slowBlockFree(void *pool, char *top, int aligned);

// A dynamic array of 32-byte elements: the buffer, its element count and the block count the buffer was reserved for.
struct ArrayStub
{
    char *data;
    unsigned int unk08;
    int flags;
    char *end;
    int size;

    void hkLocalArray_hkAabb_dtor();
};

// Per-thread scratch pool: the block still on offer and the two addresses that describe the last grant.
struct ScratchStub
{
    void *unk00;
    void *unk08;
    int unk10;
    int unk14;
    char *unk18;
    void *unk20;
    char *unk28;
};

// A global object whose first entry is its function table; the game calls it through that table.
struct MemMgrStub
{
    void (**vft)();
};

typedef void (__fastcall *FreeFn)(MemMgrStub *self, void *block, unsigned int bytes);

extern "C" int hkMemoryRouter_s_memoryRouter;
extern MemMgrStub hkContainerHeapAllocator_s_alloc;

// Drops the array's contents: gives the buffer back to the scratch pool when it is the last thing the pool handed
// out, otherwise to the memory manager, and leaves the array empty with its buffer marked as not owned.
void ArrayStub::hkLocalArray_hkAabb_dtor()
{
    char *end = this->end;

    if (end == this->data)
        this->unk08 = 0;

    // Pool grants are whole 128-byte blocks; the buffer's end is rounded up to a 16-byte boundary.
    int bytes = (this->size * 32 + 127) & ~127;
    ScratchStub *pool = (ScratchStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & ~15;

    if (bytes <= pool->unk10 && end + aligned == pool->unk18 && pool->unk28 != end)
        pool->unk18 = end;
    else
        hkLifoAllocator_slowBlockFree(pool, end, aligned);

    this->unk08 = 0;

    // The block count sits in the low 30 bits of the flags; the sign bit says the buffer is not ours to free.
    if (this->flags >= 0)
        ((FreeFn)hkContainerHeapAllocator_s_alloc.vft[4])(&hkContainerHeapAllocator_s_alloc, this->data, (this->flags & 0x3fffffff) * 32);

    this->data = 0;
    this->flags = (int)0x80000000;
}
}   // namespace ns_hkLocalArray_hkAabb_dtor

// @f4 0x14023a2a0
namespace ns_hkRefPtr_hknpShape_dtor_Workshop {
// A reference-counted game object. Its fourth virtual (vtable +0x18) runs when the shared
// count reaches zero. The count lives in a dword at +0x08 that is really two 16-bit fields:
// the low word counts references, the high word marks the object's sharing state, and the
// atomic updates work on the whole dword while only the low word ever changes.
struct RefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Release();
    union {
        long refCount;   // +0x08 as a dword, for the interlocked update
        struct {
            unsigned short count;   // +0x08
            unsigned short state;   // +0x0A
        };
    };
};

// Releases a held reference: clears the pointer, and when the object is shared, drops one
// from its reference count with an interlocked exchange; the object's Release runs once the
// low word of the count reaches zero.
void hkRefPtr_hknpShape_dtor(RefObj** pp) {
    RefObj* p = *pp;
    if (p != 0 && p->state != 0) {
        long cur;
        long newVal;
        do {
            cur = p->refCount;
            newVal = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
        } while (_InterlockedCompareExchange(&p->refCount, newVal, cur) != cur);
        if ((unsigned short)newVal == 0) {
            p->Release();
        }
    }
    *pp = 0;
}
}   // namespace ns_hkRefPtr_hknpShape_dtor_Workshop

// @f4 0x14023a300
namespace ns_hkRefPtr_hknpBSWorld_dtor_Workshop {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_dtor_Workshop

// @f4 0x14023a360
namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_Workshop {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_Workshop

// @f4 0x14023a3c0
namespace ns_hkRefPtr_hknpTriangleShape_dtor {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpTriangleShape_dtor();
};

// Copies the other pointer, // Drops the reference and clears the pointer.
void PackedRefPointer::hkRefPtr_hknpTriangleShape_dtor()
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = 0;
}
}   // namespace ns_hkRefPtr_hknpTriangleShape_dtor

// @f4 0x14023a4a0
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void SplineUtils_GatherDirectlyConnectedSplines_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::SplineUtils_GatherDirectlyConnectedSplines_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_dtor

// @f4 0x14023a4d0
namespace ns_Workshop_GroundInfo_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void Workshop_GroundInfo_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_Workshop_GroundInfo_dtor

// @f4 0x14023a540
namespace ns_Workshop_ItemDestroyedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemDestroyedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemDestroyedEvent_dtor

// @f4 0x14023a5a0
namespace ns_Workshop_ItemGrabbedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemGrabbedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemGrabbedEvent_dtor

// @f4 0x14023a600
namespace ns_Workshop_ItemMovedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemMovedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemMovedEvent_dtor

// @f4 0x14023a660
namespace ns_Workshop_ItemPlacedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemPlacedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemPlacedEvent_dtor

// @f4 0x14023a6c0
namespace ns_Workshop_ItemRepairedEvent_dtor {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceCount;

    void Release()
    {
        if ((_InterlockedDecrement(&referenceCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ReferencedObject
{
    void* primaryVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    HandleReference reference;
};

struct ReferencePair
{
    ReferencedObject* first;
    ReferencedObject* second;
};

void Workshop_ItemRepairedEvent_dtor(ReferencePair* pair)
{
    if (pair->second)
    {
        pair->second->reference.Release();
    }
    if (pair->first)
    {
        pair->first->reference.Release();
    }
}
}   // namespace ns_Workshop_ItemRepairedEvent_dtor

// @f4 0x14023a730
namespace ns_Workshop_MainStatusHandler_dtor {
extern void* Workshop_MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void Workshop_MainStatusHandler_dtor(void** apThis)
{
	*apThis = Workshop_MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_Workshop_MainStatusHandler_dtor

// @f4 0x14023a760
namespace ns_Workshop_MatchingConnectPoint_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

struct Ref {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release(Ref* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(&ref->unk10);
    BSFixedString_dtor(&ref->unk08);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
}

extern "C" void Workshop_MatchingConnectPoint_dtor(Cls* self)
{
    Release(static_cast<Ref*>(self->ptr10));
    Release(static_cast<Ref*>(self->ptr08));
}
}   // namespace ns_Workshop_MatchingConnectPoint_dtor

// @f4 0x14023a820
namespace ns_Workshop_PlacementItemData_dtor {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object;
struct Type1_50;

struct Member38_Object
{
	char data[0x10];
};

struct Member48_Object
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	BSTArrayHeapAllocator k8;
	unsigned int u18;
	char pad1c[0x4];
	BSTArrayHeapAllocator k20;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	Member48_Object k48;
	Type1_50* p50;
};
#pragma pack(pop)

struct Type1_50
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void Workshop_PlacementItemData_Clear();
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_Clear_Workshop_4(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void Workshop_PlacementItemData_dtor(Object* apThis)
{
	Workshop_PlacementItemData_Clear();
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v0, false);
	}
	}
	BSTArray_Clear_Workshop_4(&apThis->k38, 1);
	BSTArrayBase_dtor(&apThis->k48);
	BSTArrayHeapAllocator_dtor(&apThis->k38);
	if (apThis->k20.data)
	{
	apThis->k20.Deallocate();
	apThis->u30 = 0;
	}
	BSTArrayBase_dtor(&apThis->u30);
	BSTArrayHeapAllocator_dtor(&apThis->k20);
	if (apThis->k8.data)
	{
	apThis->k8.Deallocate();
	apThis->u18 = 0;
	}
	BSTArrayBase_dtor(&apThis->u18);
	BSTArrayHeapAllocator_dtor(&apThis->k8);
}
}   // namespace ns_Workshop_PlacementItemData_dtor

// @f4 0x14023aa60
namespace ns_Workshop_PowerOnEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_PowerOnEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_PowerOnEvent_dtor

// @f4 0x14023aac0
namespace ns_TESObjectREFR_RemoveItemData_dtor {
// TESObjectREFR_RemoveItemData_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void TESObjectREFR_RemoveItemData_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::TESObjectREFR_RemoveItemData_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_TESObjectREFR_RemoveItemData_dtor

// @f4 0x14023ab20
namespace ns_Workshop_RequestStoreCallback_dtor {
extern void* IMessageBoxCallback_vftable[]; // ??_7IMessageBoxCallback@@6B@

// The callback's reference-counted interface (count in the low 10 bits).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Owner
{
    uint8_t              unk00[0x20];
    RefCounted ref; // 0x20
};

struct Callback
{
    void Workshop_RequestStoreCallback_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Owner* owner;  // 0x10
};

void Callback::Workshop_RequestStoreCallback_dtor()
{
    if (owner)
    {
        RefCounted* ref = &owner->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
        {
            ref->DeleteThis();
        }
    }
    vtable = IMessageBoxCallback_vftable;
}
}   // namespace ns_Workshop_RequestStoreCallback_dtor

// @f4 0x14023ab60
namespace ns_SnappedReferencePointStatus_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    uint64_t unk00;
    RefCounted* ptr;
};

extern "C" void SnappedReferencePointStatus_dtor(Holder* self)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_SnappedReferencePointStatus_dtor

// @f4 0x14023abc0
namespace ns_Workshop_WorkshopMenuNode_dtor {
// addr: 0x14023abc0
// src: FUN

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(void* array, bool freeMemory);

struct EntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~EntryArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct EntryOwner
{
    void* unk00;
    void* unk08;
    EntryArray entries;
    void* unk28;
    uint8_t unk30[0x14];
    uint32_t unk44;
    bool unk48;
};

void Workshop_WorkshopMenuNode_dtor(EntryOwner* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk28 = 0;
    self->unk44 = 0;
    self->unk48 = false;
    if (self->entries.base.size > 0)
        ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(&self->entries, true);
    self->entries.~EntryArray();
}
}   // namespace ns_Workshop_WorkshopMenuNode_dtor

// @f4 0x14023acf0
namespace ns_Workshop_hknpCheckShelterHitsCollector_dtor {
struct hkMemoryAllocator {
    void** vftable;
};

typedef void (*BufFreeFn)(hkMemoryAllocator*, void*, unsigned int);

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const unsigned char hknpAllHitsCollector_vftable[];
extern const unsigned char hkBaseObject_vftable[];
extern const __m128 g_vectorfConstants_34_m128_f32_0;

struct hknpHit { char data[0x60]; };

struct Collector {
    const unsigned char* vftable;   // 0x00
    char pad08[8];                  // 0x08
    __m128 earlyOut;                // 0x10
    hknpHit* hits;                  // 0x20
    int hitCount;                   // 0x28
    unsigned int capacityAndFlags;  // 0x2c
    char rest[0x3f0 - 0x30];        // 0x30
    char visitedKeys[0x20];         // 0x3f0
};

void BSTBTreePolicy_dtor_BGSDynamicPersistenceManager(void* member);

void Workshop_hknpCheckShelterHitsCollector_dtor(Collector* self)
{
    BSTBTreePolicy_dtor_BGSDynamicPersistenceManager((char*)self + 0x3f0);
    self->vftable = hknpAllHitsCollector_vftable;
    self->earlyOut = g_vectorfConstants_34_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->hitCount = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    unsigned int capacity = self->capacityAndFlags;
    if ((int)capacity >= 0)
    {
        hknpHit* hits = self->hits;
        BufFreeFn freeFn = (BufFreeFn)hkContainerHeapAllocator_s_alloc.vftable[4];
        freeFn(&hkContainerHeapAllocator_s_alloc, hits, (capacity & 0x3fffffff) * sizeof(hknpHit));
    }
    self->hits = nullptr;
    self->capacityAndFlags = 0x80000000;
    self->vftable = hkBaseObject_vftable;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_dtor

// @f4 0x14023ad70
namespace ns_Workshop_hknpClosestConnectPointCollector_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpClosestConnectPointCollector;
struct Object2;
struct Object3;

struct hknpClosestConnectPointCollector
{
    ~hknpClosestConnectPointCollector();
    void* m0; // +0x0
    uint8_t pad8[0x418];
    unsigned char m420; // +0x420
    uint8_t pad421[0x1f];
    unsigned char m440; // +0x440
    uint8_t pad441[0x6f];
    unsigned char m4b0; // +0x4b0
    uint8_t pad4b1[0xaf];
    Object3* m560; // +0x560
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Workshop_hknpClosestConnectPointCollector_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* Workshop_MatchingConnectPoint_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSFixedString_dtor(void*);
void hknpUniqueBodyIdHitCollector_dtor(hknpClosestConnectPointCollector*);

// src: PC_PDB_2019 0x14023ad70
hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector()
{
    this->m0 = Workshop_hknpClosestConnectPointCollector_vftable;
    Object2* sub = (Object2*)&this->m420;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    void* value8 = this->m560;
    if (this->m560 != 0)
    {
        Object3* value3 = this->m560;
        if (_InterlockedDecrement((long*)&this->m560->m0) == 0)
        {
            BSFixedString_dtor(&value3->m10);
            BSFixedString_dtor(&value3->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        }
        value8 = value3;
    }
    Workshop_MatchingConnectPoint_dtor(&this->m4b0);
    Workshop_MatchingConnectPoint_dtor(&this->m440);
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    hknpUniqueBodyIdHitCollector_dtor(this);
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_dtor

// @f4 0x14023ae60
namespace ns_hknpCollisionQueryContext_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding two reference-counted Havok objects (+0x10, +0x18) and a flag at +0x20.  src: reasoned
struct HavokReferencePairOwner {
    void ReleaseReferences();

    uint8_t unk00[0x10];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t unk20;
};

// src: reasoned name (drops both references unless the flag is set)
void HavokReferencePairOwner::ReleaseReferences()
{
    if (unk20 == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace ns_hknpCollisionQueryContext_dtor

// @f4 0x14023afc0
namespace ns_hknpShapeInstance_dtor {
struct RefCounted {
    void** vtable;
    uint16_t refCount;
    uint16_t unk0a;
};

struct Object {
    uint64_t unk00[10];
    RefCounted* ptr50;
};

extern "C" void hknpShapeInstance_dtor(Object* self)
{
    RefCounted* p = self->ptr50;
    if (p != nullptr && p->unk0a != 0) {
        uint32_t oldVal;
        uint32_t newVal;
        do {
            oldVal = *(uint32_t*)&p->refCount;
            newVal = (oldVal - 1) ^ oldVal;
            newVal = (newVal & 0xFFFF) ^ oldVal;
        } while (_InterlockedCompareExchange((long*)&p->refCount, (long)newVal, (long)oldVal) != (long)oldVal);
        if ((uint16_t)newVal == 0) {
            void** vt = p->vtable;
            typedef void (*Dtor)(RefCounted*);
            ((Dtor)vt[3])(p);
        }
    }
    self->ptr50 = nullptr;
}
}   // namespace ns_hknpShapeInstance_dtor

// @f4 0x14023e050
namespace ns_Workshop_RequestRepairCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Workshop_RequestRepairCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_Workshop_RequestRepairCallback_scalar_deleting_dtor

// @f4 0x14023e0a0
namespace ns_Workshop_RequestScrapCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ExamineConfirmMenu_ICallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Workshop_RequestScrapCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ExamineConfirmMenu_ICallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_Workshop_RequestScrapCallback_scalar_deleting_dtor

// @f4 0x14023e0f0
namespace ns_Workshop_RequestStoreCallback_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IMessageBoxCallback_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* Workshop_RequestStoreCallback_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m10->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = IMessageBoxCallback_vftable;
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
}   // namespace ns_Workshop_RequestStoreCallback_scalar_deleting_dtor

// @f4 0x14023e170
namespace ns_Workshop_WorkshopMenuNode_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Workshop_WorkshopMenuNode_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Workshop_WorkshopMenuNode_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Workshop_WorkshopMenuNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Workshop_WorkshopMenuNode_scalar_deleting_dtor

// @f4 0x14023e1d0
namespace ns_Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);
};

struct WorkshopReferenceEventSink :
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESHarvestEvent::ItemHarvested>,
    BSTEventSink<LocationLinked::Event>,
    BSTEventSink<Bleedout::Event>
{
    WorkshopReferenceEventSink* Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor(uint32_t flags);
};

WorkshopReferenceEventSink* WorkshopReferenceEventSink::Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<Bleedout::Event>::~BSTEventSink();
    this->BSTEventSink<LocationLinked::Event>::~BSTEventSink();
    this->BSTEventSink<TESHarvestEvent::ItemHarvested>::~BSTEventSink();
    this->BSTEventSink<TESDestructionStageChangedEvent>::~BSTEventSink();
    this->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor

// @f4 0x14023e250
namespace ns_hknpAnyHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpAnyHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpAnyHitCollector_scalar_deleting_dtor

// @f4 0x14023e290
namespace ns_hknpCapsuleShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCapsuleShape_scalar_deleting_dtor

// @f4 0x14023e2f0
namespace ns_Workshop_hknpCheckShelterHitsCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCheckShelterHitsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    Workshop_hknpCheckShelterHitsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x410);
    }
    return self;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_scalar_deleting_dtor

// @f4 0x14023e340
namespace ns_Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

namespace Workshop {

class hknpClosestConnectPointCollector {
public:
    virtual ~hknpClosestConnectPointCollector();
};

} // namespace Workshop

// src: PC_PDB_2019 0x14023e340
void* Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor(Workshop::hknpClosestConnectPointCollector* self, unsigned int flags) {
    self->Workshop::hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector();
    if ((flags & 1) != 0 && self != nullptr) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, 0x400);
    }
    return self;
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor

// @f4 0x14023e390
namespace ns_hknpConvexPolytopeShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpShape {
public:
    ~hknpShape();

    void* vftable;
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint8_t pad0C[0x44];
};

// src: PC_PDB_2019 0x14023e390
void* hknpConvexPolytopeShape_scalar_deleting_dtor(hknpShape* self, unsigned int flags) {
    self->~hknpShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x50 : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hknpConvexPolytopeShape_scalar_deleting_dtor

// @f4 0x14023e3f0
namespace ns_Workshop_hknpCountIntersectingRefsCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCountIntersectingRefsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    Workshop_hknpCountIntersectingRefsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace ns_Workshop_hknpCountIntersectingRefsCollector_scalar_deleting_dtor

// @f4 0x14023e440
namespace ns_hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable[];
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct BaseObject
{
    void** vfptr;
};

struct Tracker
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t flags) = 0;
};

struct TlsData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Tracker* tracker;
};

BaseObject* hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor(BaseObject* object, uint8_t flag)
{
    object->vfptr = hkBaseObject_vftable;

    if (flag & 1)
    {
        Tracker* tracker = ((TlsData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))->tracker;
        tracker->unk10(object, 0x40);
    }

    return object;
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor

// @f4 0x14023e480
namespace ns_hknpShapeInstance_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hknpShapeInstance_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace ns_hknpShapeInstance_scalar_deleting_dtor

// @f4 0x14023e510
namespace ns_hknpUniqueBodyIdHitCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpUniqueBodyIdHitCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpUniqueBodyIdHitCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_scalar_deleting_dtor

// @f4 0x14023e560
namespace ns_Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable;
extern void* (*imp_TlsGetValue)(uint32_t);

struct BaseObject
{
    void* vtable;
};

struct HeapManager
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    HeapManager* heapManager;
};

BaseObject* Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor(BaseObject* object, uint8_t flags)
{
    object->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        ThreadData* threadData = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->heapManager->unk10(object, 0xb0);
    }

    return object;
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor

// @f4 0x14023e610
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> allocator;  // 00
    BSTArrayBase base;                        // 18

    uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x14023e690
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add

// @f4 0x14023e6f0
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add(Workshop_MatchingConnectPoint* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t Workshop_MatchingConnectPointPtrArray::BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add(Workshop_MatchingConnectPoint* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(Workshop_MatchingConnectPoint*));
    if (index != (uint32_t)-1) {
        new (&static_cast<Workshop_MatchingConnectPoint**>(data)[index]) Workshop_MatchingConnectPoint*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add

// @f4 0x14023e750
namespace ns_BSTArray_Add_BSTEventSink_Workshop_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(data)[index]) BSTEventSinkWorkshop_BuildableAreaEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_BuildableAreaEvent

// @f4 0x14023e7b0
namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemDestroyedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemDestroyedEvent

// @f4 0x14023e810
namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemGrabbedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemGrabbedEvent

// @f4 0x14023e870
namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemMovedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemMovedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemMovedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023e8d0
namespace ns_BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemPlacedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemPlacedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemPlacedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023e930
namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemRepairedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemRepairedEvent

// @f4 0x14023e990
namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemScrappedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_ItemScrappedEvent

// @f4 0x14023e9f0
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefUpdateEvent**>(data)[index]) BSTEventSinkPickRefUpdateEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023ea50
namespace ns_BSTArray_Add_BSTEventSink_Workshop_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(data)[index]) BSTEventSinkWorkshop_PlacementStatusEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_PlacementStatusEvent

// @f4 0x14023eab0
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOffEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOffEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOffEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023eb10
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOnEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOnEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOnEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023eb70
namespace ns_BSTArray_Add_BSTEventSink_Workshop_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_Workshop_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_Add_BSTEventSink_Workshop_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(data)[index]) BSTEventSinkWorkshop_WorkshopModeEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_Workshop_WorkshopModeEvent

// @f4 0x14023ebd0
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add(PowerUtils_PowerGrid* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PowerUtils_PowerGridPtrArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add(PowerUtils_PowerGrid* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PowerUtils_PowerGrid*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PowerUtils_PowerGrid**>(data)[index]) PowerUtils_PowerGrid*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add

// @f4 0x14023ec30
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add

// @f4 0x14023ec90
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add

// @f4 0x14023ecf0
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop(BhkNPCollisionObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkNPCollisionObjectPtrArray::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop(BhkNPCollisionObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkNPCollisionObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkNPCollisionObject**>(data)[index]) BhkNPCollisionObject*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop

// @f4 0x14023ed50
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_Add {
// BSTTuple<TESBoundObject*,uint>
struct BSTTupleTESBoundObjectUint {
    BSTTupleTESBoundObjectUint(const BSTTupleTESBoundObjectUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESBoundObjectUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESBoundObjectUintArray::Add(const BSTTupleTESBoundObjectUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESBoundObjectUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESBoundObjectUint*>(data)[index]) BSTTupleTESBoundObjectUint(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_Add

// @f4 0x14023edb0
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add

// @f4 0x14023ee10
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add {
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform(const NiTransform& other) : rotate(other.rotate), scale(1.0f)
    {
        _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
    }
};

struct TransformItem
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    NiTransform transform;
    uint32_t unk60;
};

struct TransformItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add(const TransformItem& item);
};

// Appends a copy of item and returns its index, or -1 when the array could not grow.
uint32_t TransformItemArray::BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add(const TransformItem& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(TransformItem));
    if (index != 0xFFFFFFFF)
        new (static_cast<TransformItem*>(data) + index) TransformItem(item);
    return index;
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add

// @f4 0x14023eec0
namespace ns_BSTArray_Add_Workshop_3 {
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Workshop_3

// @f4 0x14023ef20
namespace ns_BSTArray_Add_Workshop_4 {
class TESObjectREFR {
public:
    uint8_t pad00[0x28];
    long refCount;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* ptr = rhs.m_pObject;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        m_pObject = ptr;
    }

    T* m_pObject;
};

template <class Interface>
class BSPointerHandleSmartPointer;

template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs)
        : NiPointer<TESObjectREFR>(rhs) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x14023ef20
template <>
unsigned int BSTArray<
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >,
    BSScrapArrayAllocator>::Add(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aValue) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >));
    if (index != static_cast<unsigned int>(-1)) {
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > Elem;
        Elem* slot = static_cast<Elem*>(data) + index;
        new (slot) Elem(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Workshop_4

// @f4 0x14023ef90
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop

// @f4 0x14023efc0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2

// @f4 0x14023eff0
namespace ns_BSTObjectArena_Add_PowerUtils_GridSaveLoadData {
uint64_t BSTObjectArena_Reserve_Workshop();

uint32_t BSTObjectArena_Add_PowerUtils_GridSaveLoadData(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_Workshop();
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(callResult1) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value8 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace ns_BSTObjectArena_Add_PowerUtils_GridSaveLoadData

// @f4 0x140253090
namespace ns_hknpTriangleShape_createTriangleShape {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpTriangleShape
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);

    static hknpTriangleShape* createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius);
};

// src: PC_PDB_2019 0x140253090
hknpTriangleShape* hknpTriangleShape::createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius)
{
    hknpTriangleShape* shape = createEmptyTriangleShape(radius);
    shape->setVertices(a, b, c);
    return shape;
}
}   // namespace ns_hknpTriangleShape_createTriangleShape

// @f4 0x1402530f0
namespace ns_std_allocator_deallocate_Workshop {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop

// @f4 0x140253130
namespace ns_std_allocator_deallocate_Workshop_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_2(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_2

// @f4 0x140253170
namespace ns_std_allocator_deallocate_Workshop_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_3(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_3

// @f4 0x1402531b0
namespace ns_std_allocator_deallocate_Workshop_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_4(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_4

// @f4 0x1402531f0
namespace ns_std_allocator_deallocate_Workshop_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_5(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_5

// @f4 0x140253230
namespace ns_std_allocator_deallocate_Workshop_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_6(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_6

// @f4 0x140253270
namespace ns_std_allocator_deallocate_Workshop_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_7(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_7

// @f4 0x1402532b0
namespace ns_std_allocator_deallocate_Workshop_8 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_8(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_8

// @f4 0x1402532f0
namespace ns_std_allocator_deallocate_Workshop_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_9(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_9

// @f4 0x140253330
namespace ns_std_allocator_deallocate_Workshop_10 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_10(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_10

// @f4 0x140253370
namespace ns_std_allocator_deallocate_Workshop_11 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_11(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_11

// @f4 0x1402533b0
namespace ns_std_allocator_deallocate_Workshop_12 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_Workshop_12(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_std_allocator_deallocate_Workshop_12

// @f4 0x140253c60
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne {
// addr: 0x140253c60
// src: reasoned from PC_PDB_2019 0x140253c60
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne

struct hknpBodyCinfo_140253c60
{
    uint64_t m_storage[12];
};

struct hkArrayBodyCinfo
{
    hknpBodyCinfo_140253c60* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* allocator, void* array, int sizeElem);
// hknpBodyCinfo constructor
void hknpBodyCinfo_ctor_void(hknpBodyCinfo_140253c60* self);

hknpBodyCinfo_140253c60* hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne(hkArrayBodyCinfo* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpBodyCinfo_140253c60* slot = array->m_data + array->m_size;
    if (slot != 0)
        hknpBodyCinfo_ctor_void(slot);

    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne

// @f4 0x140253cc0
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne {
struct Object
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint64_t unk50;
    uint32_t unk58;
    uint32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);
void hkString_memSet(uint32_t* object, uint32_t a, uint32_t b);

Object* hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (void*)array, 0x80);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        __m128 v0 = g_vectorfConstants_29_m128_f32_0;
        __m128 v1 = g_vectorfConstants_30_m128_f32_0;
        __m128 v2 = g_vectorfConstants_31_m128_f32_0;
        __m128 v3 = g_vectorfConstants_32_m128_f32_0;
        entry->unk00 = v0;
        entry->unk10 = v1;
        entry->unk20 = v2;
        entry->unk30 = v3;
        entry->unk40 = g_vectorfConstants_3_m128_f32_0;
        (&entry->unk50)[0] = 0;
        entry->unk58 = 0xffffffff;
        entry->unk00.m128_u32[3] = 0x3f000040;
        hkString_memSet(&entry->unk5c, 0, 30);
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne

// @f4 0x140254010
namespace ns_hknpWorld_getCollisionFilter {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpCollisionFilter
{
public:
    unsigned char m_pad_0000[24];
};

class hknpModifierManager
{
public:
    unsigned char m_pad_0000[0x5E8];                        // +0x000
    hknpCollisionFilter* m_collisionFilter;                 // +0x5E8
};

class hknpWorld
{
public:
    hknpCollisionFilter const* getCollisionFilter() const;

    unsigned char m_pad_0000[0x150];                        // +0x000
    hknpModifierManager* m_modifierManager;                 // +0x150
    unsigned char m_pad_0158[0x690 - 0x158];                // +0x158
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x140254010
hknpCollisionFilter const* hknpWorld::getCollisionFilter() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_modifierManager->m_collisionFilter;
}
}   // namespace ns_hknpWorld_getCollisionFilter

// @f4 0x140254200
namespace ns_hknpConvexPolytopeShape_getFaceInfo {
// src: PC_PDB_2019 0x140254200

// 16-byte SIMD vector used by the physics shapes (hkVector4f in the original headers).
struct hkVector4f
{
    __m128 m_quad;
};

// A relative array: the two 16-bit header words sit inline, the elements live at
// a byte offset measured from the array's own address (hkRelArray in the original headers).
template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    const T& operator[](int i) const { return getData()[i]; }

    const T* getData() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;    // 0x00
    unsigned short m_offset;  // 0x02
};

// Polymorphic base of the convex shapes; only its size (0x40) matters here.
class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();

private:
    unsigned char m_unused[56];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // One face of the polytope: an index range into m_indices plus the face's
    // smallest edge angle.
    struct Face
    {
        unsigned char m_firstIndex;  // 0x00
        unsigned char m_numIndices;  // 0x01
        unsigned char m_planeIndex;  // 0x02
        unsigned char m_minAngle;    // 0x03
    };

    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;

private:
    hkRelArray<hkVector4f> m_planes;    // 0x40
    hkRelArray<Face> m_faces;           // 0x44
    hkRelArray<unsigned char> m_indices; // 0x48
};

void hknpConvexPolytopeShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
{
    planeOut.m_quad = m_planes[faceId].m_quad;
    minAngleOut = m_faces[faceId].m_minAngle;
}
}   // namespace ns_hknpConvexPolytopeShape_getFaceInfo

// @f4 0x140254230
namespace ns_hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop {
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace ns_hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop

// @f4 0x140254250
namespace ns_hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop_2 {
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop_2(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace ns_hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_Workshop_2

// @f4 0x140254270
namespace ns_hknpClosestPointsQueryResult_getHitBodyId {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpClosestPointsQueryResult_getHitBodyId(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m40;
    return apArg2;
}
}   // namespace ns_hknpClosestPointsQueryResult_getHitBodyId

// @f4 0x140254280
namespace ns_hknpShapeCastQueryResult_getHitShapeKey {
// src: PC_PDB_2019 0x140254280  hknpShapeCastQueryResult::getHitShapeKey
struct hknpShapeCastQueryResult
{
    uint8_t pad0[0x48];      // 0x00
    unsigned int hitShapeKey; // 0x48
    unsigned int getHitShapeKey() const;
};

unsigned int hknpShapeCastQueryResult::getHitShapeKey() const
{
    return hitShapeKey;
}
}   // namespace ns_hknpShapeCastQueryResult_getHitShapeKey

// @f4 0x140254290
namespace ns_hknpFlippedShapeCastQueryCollector_getHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpFlippedShapeCastQueryCollector_getHits(Object* apArg1)
{
    apArg1->m30->vf6();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_getHits

// @f4 0x1402542a0
namespace ns_hkTransformf_getIdentity {
extern unsigned char g_vectorfConstants_29_m128_f32_0[];

void* hkTransformf_getIdentity()
{
    return g_vectorfConstants_29_m128_f32_0;
}
}   // namespace ns_hkTransformf_getIdentity

// @f4 0x1402542b0
namespace ns_hkMonitorStream_getInstancePtr {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMonitorStream_m_instance;  // TLS slot of the per-thread monitor stream

class hkMonitorStream
{
public:
	static hkMonitorStream* getInstancePtr();
};

// src: PC_PDB_2019 0x1402542b0
hkMonitorStream* hkMonitorStream::getInstancePtr()
{
	return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
}
}   // namespace ns_hkMonitorStream_getInstancePtr

// @f4 0x1402542c0
namespace ns_hknpLodShape_getLodSubShape {
struct Table
{
    uint8_t unk00[0xa8];
    void* entries[1];
};

void* hknpLodShape_getLodSubShape(Table* table, int index)
{
    return table->entries[index];
}
}   // namespace ns_hknpLodShape_getLodSubShape

// @f4 0x1402542d0
namespace ns_hknpMaskedShape_getMask {
// Object whose +0x40 slot holds the 64-bit value this accessor returns.
struct SettingsStorage {
    uint64_t reserved[8];   // +0x00 .. +0x3f
    uint64_t value;         // +0x40
};

uint64_t hknpMaskedShape_getMask(const SettingsStorage* self) {
    return self->value;
}
}   // namespace ns_hknpMaskedShape_getMask

// @f4 0x1402542e0
namespace ns_hknpFlippedShapeCastQueryCollector_getNumHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpFlippedShapeCastQueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m30->vf5();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_getNumHits

// @f4 0x1402542f0
namespace ns_hknpConvexPolytopeShape_getNumberOfFaces {
// hknpConvexPolytopeShape, virtual function slot 12.
// Stand-in declaration: only the word field this accessor reads is needed.
struct hknpConvexPolytopeShape
{
    uint8_t  m_reserved[0x44]; // bytes preceding the queried field
    uint16_t m_index;          // word at offset 0x44
};

uint16_t hknpConvexPolytopeShape_getNumberOfFaces(const hknpConvexPolytopeShape *shape)
{
    return shape->m_index;
}
}   // namespace ns_hknpConvexPolytopeShape_getNumberOfFaces

// @f4 0x140254300
namespace ns_hknpScaledConvexShapeBase_getScale {
// src: PC_PDB_2019 0x140254300
class hkVector4f;
class hknpScaledConvexShapeBase {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpScaledConvexShapeBase::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace ns_hknpScaledConvexShapeBase_getScale

// @f4 0x140254310
namespace ns_hkVector4f_getSimdAt {
extern const float hkVector4fComparison_maskToComparison_Workshop[];

__m128* hkVector4f_getSimdAt(const __m128* values, __m128* dest, uint32_t index)
{
    int bit = 1 << index;
    __m128 mask = _mm_load_ps(&hkVector4fComparison_maskToComparison_Workshop[bit * 4]);
    __m128 result = _mm_and_ps(mask, *values);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    *dest = result;
    return dest;
}
}   // namespace ns_hkVector4f_getSimdAt

// @f4 0x140254350
namespace ns_hkArrayBase_hknpShapeInstance_getSize {
// src: PC_PDB_2019 0x140254350  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_getSize

// @f4 0x140254360
namespace ns_hkArrayBase_hkAabb_getSize {
// src: PC_PDB_2019 0x140254360  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkAabb_getSize

// @f4 0x140254370
namespace ns_hkArrayBase_hknpMaterial_getSize {
// src: PC_PDB_2019 0x140254370
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpMaterial_getSize

// @f4 0x140254380
namespace ns_hkRelArray_hknpConvexPolytopeShape_Face_getSize {
// src: PC_PDB_2019 0x140254380  hkRelArray::getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short getSize() const;
};

unsigned short hkRelArray::getSize() const
{
    return size;
}
}   // namespace ns_hkRelArray_hknpConvexPolytopeShape_Face_getSize

// @f4 0x140254400
namespace ns_hknpCapsuleShape_getType {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hknpCapsuleShape_getType()
{
    return 3;
}
}   // namespace ns_hknpCapsuleShape_getType

// @f4 0x140254410
namespace ns_hknpConvexPolytopeShape_getType {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpConvexPolytopeShape_getType()
{
    return 1;
}
}   // namespace ns_hknpConvexPolytopeShape_getType

// @f4 0x140254420
namespace ns_hknpFlippedShapeCastQueryCollector_hasHit {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpFlippedShapeCastQueryCollector_hasHit(Object* apArg1)
{
    apArg1->m30->vf4();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_hasHit

// @f4 0x140254430
namespace ns_hknpShapeQueryInterface_setEOT {
// src: PC_PDB_2019 0x140254430
// The helper has no name in the development build's symbols; it takes the
// component-wise minimum of two four-float vectors in place.

extern "C" void hknpShapeQueryInterface_setEOT_hkSimdFloat32_hkSimdFloat32(const __m128* a, __m128* b)
{
    *b = _mm_min_ps(*b, *a);
}
}   // namespace ns_hknpShapeQueryInterface_setEOT

// @f4 0x140254440
namespace ns_hknpConvexPolytopeShape_init {
struct hkVector4f { float v[4]; };
struct hknpFace { unsigned char d[4]; };

template <typename T>
struct hkRelArray
{
    unsigned short m_size;
    unsigned short m_offset;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    char pad0[8];
    unsigned short m_flags;
    char pad1[46];
};

class hknpConvexShape : public hknpShape
{
public:
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpFace> m_faces;
    hkRelArray<unsigned char> m_indices;
};

static inline unsigned short alignUp16(unsigned short x) { return (unsigned short)((x + 15) & 0xfff0); }

// src: PC_PDB_2019 0x140254440
void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags |= 2;
    if (numFaces < 256)
    {
        m_flags |= 0x100;
    }
    int numPlanes = (numFaces + 3) & ~3;

    unsigned short planesOffset = alignUp16((unsigned short)(alignUp16((unsigned short)sizeOfBaseClass) + numVertices * 16));
    unsigned short facesOffset = alignUp16((unsigned short)(planesOffset + numPlanes * 16));
    unsigned short indicesOffset = alignUp16((unsigned short)(facesOffset + numFaces * 4));

    m_planes.m_offset = planesOffset - 0x40;
    m_planes.m_size = (unsigned short)numPlanes;
    m_faces.m_size = (unsigned short)numFaces;
    m_faces.m_offset = facesOffset - 0x44;
    m_indices.m_size = (unsigned short)numIndices;
    m_indices.m_offset = indicesOffset - 0x48;
}
}   // namespace ns_hknpConvexPolytopeShape_init

// @f4 0x1402545a0
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_pushBack {
struct Object
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_hkAabb_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_pushBack

// @f4 0x140254610
namespace ns_hkArrayBase_hknpShapeInstance_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x140254610
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::removeAt(int index);
}   // namespace ns_hkArrayBase_hknpShapeInstance_removeAt

// @f4 0x1402546d0
namespace ns_Workshop_hknpCheckShelterHitsCollector_reset {
// src: PC_PDB_2019 0x1402546d0

struct __declspec(align(16)) hkVector4f { float m_x; float m_y; float m_z; float m_w; };

struct hknpBodyId
{
    unsigned int m_value;
    operator unsigned int() const { return m_value; }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};

struct BSTObjectArenaScrapAlloc { unsigned int m_unk00; unsigned int m_unk04; };

template <class T> class BSTScrapSet;

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct NoOpFunctor {};
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
private:
    template <class> friend class BSTScrapSet;
    template <class Functor>
    void ClearNode(Node** appNode, Functor& arFunctor, bool abFree);
public:
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline void Clear()
    {
        typename Policy::Node* pNode = m_tree.m_pRoot;
        if (pNode)
        {
            unsigned int uiCount = pNode->m_count;
            if (uiCount != 0)
            {
                typename Policy::NoOpFunctor functor;
                typename Policy::Node** ppChild = pNode->m_children;
                do
                {
                    m_tree.ClearNode(ppChild++, functor, false);
                } while (--uiCount);
                m_tree.ClearNode(ppChild, functor, false);
            }
            pNode->m_children[0] = m_tree.m_pFree;
            pNode->m_count = 0;
            m_tree.m_pFree = pNode;
        }
        m_tree.m_pRoot = 0;
        m_tree.m_size = 0;
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    __m128 m_earlyOutThreshold;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        virtual void reset();
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

extern const __m128 g_vectorfConstants_34_m128_f32_0;

void Workshop::hknpCheckShelterHitsCollector::reset()
{
    VisitedKeys.Clear();
    _mm_store_ps((float*)&m_earlyOutThreshold, g_vectorfConstants_34_m128_f32_0);
    m_numHits = 0;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_reset

// @f4 0x140254780
namespace ns_hknpFlippedShapeCastQueryCollector_reset {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpFlippedShapeCastQueryCollector_reset(Object* apArg1)
{
    apArg1->m30->vf2();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_reset

// @f4 0x140254790
namespace ns_Workshop_hknpWorkshopCastCollector_reset {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    char pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    uint8_t m80; // +0x80
    uint8_t pad81[0x1f];
    void* ma0; // +0xa0
};


extern __m128 g_vectorfConstants_34_m128_f32_0;

int Workshop_hknpWorkshopCastCollector_reset(Object* apArg1)
{
    apArg1->ma0 = 0;
    (&apArg1->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m30)[0] = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    apArg1->m4c = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    apArg1->m64 = 0xffff;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    return 0xffff;
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_reset

// @f4 0x140254800
namespace ns_hknpLodShape_resolveLod {
class hknpShape;

extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

namespace hkMath
{
template <typename T>
inline T min2(T a, T b)
{
    return a < b ? a : b;
}
}

struct hknpShapeKeyPath
{
    uint32_t m_key;
    int m_size;

    void appendSubKey(uint32_t subKey, int subKeySize)
    {
        int oldSize = m_size;
        int newSize = subKeySize + oldSize;
        uint32_t keyBits = ((subKey + 1) << (uint8_t)(32 - newSize)) - 1;
        m_key = keyBits | (hknpShapeKeyPath_usedBitsMaskTable[oldSize] & m_key);
        m_size = newSize;
    }
};

struct hknpShapeQueryInfo
{
    const void* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

class hknpShape
{
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_padding0C;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
};

class hknpCompositeShape : public hknpShape
{
public:
    uint8_t m_compositeData[0x48];
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;
        float m_maxShrink;
    };

    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    uint32_t m_padding0A4;
    const hknpShape* m_shapes[8];

    const hknpShape* resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const;
};

// src: PC_PDB_2019 0x140254800
const hknpShape* hknpLodShape::resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const
{
    int numLods = m_numLevelsOfDetail;
    int numBits = m_numShapeKeyBits;
    int lod = hkMath::min2(levelOfDetail, numLods - 1);
    queryInfo->m_shapeKeyPath.appendSubKey(lod, numBits);
    return m_shapes[lod];
}
}   // namespace ns_hknpLodShape_resolveLod

// @f4 0x1402548b0
namespace ns_hkRefPtr_hknpPhysicsSystemData_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpPhysicsSystemData_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_setAndDontIncrementRefCount

// @f4 0x140254920
namespace ns_hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount
