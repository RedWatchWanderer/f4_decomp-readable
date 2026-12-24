// Functions of game/magic/bhkTelekinesisListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142a94740
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener

// @f4 0x142a94770
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_bhkTelekinesisListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_bhkTelekinesisListener()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_bhkTelekinesisListener

// @f4 0x142a94780
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener

// @f4 0x142a94790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2

// @f4 0x142a947a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3

// @f4 0x142a947b0
namespace ns_init_DEG_15_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float real_41700000;
extern float DEG_15_bhkTelekinesisListener;

void init_DEG_15_bhkTelekinesisListener()
{
	DEG_15_bhkTelekinesisListener = real_41700000 * DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_DEG_15_bhkTelekinesisListener

// @f4 0x142a947d0
namespace ns_init_DEG_1_bhkTelekinesisListener {
extern float DEG_TO_RAD_bhkTelekinesisListener;
extern float DEG_1_bhkTelekinesisListener;

void init_DEG_1_bhkTelekinesisListener()
{
    DEG_1_bhkTelekinesisListener = DEG_TO_RAD_bhkTelekinesisListener;
}
}   // namespace ns_init_DEG_1_bhkTelekinesisListener

// @f4 0x142a947f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_bhkTelekinesisListener {
extern unsigned char EmptyIdentifierSC_bhkTelekinesisListener[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_bhkTelekinesisListener()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_bhkTelekinesisListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_bhkTelekinesisListener

// @f4 0x142a94800
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener {
extern float fHk2BSScaleSC_bhkTelekinesisListener;
extern float fBS2HkScaleSC_bhkTelekinesisListener;

float init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener()
{
    fBS2HkScaleSC_bhkTelekinesisListener = 1.0f / fHk2BSScaleSC_bhkTelekinesisListener;
    return 1.0f / fHk2BSScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener

// @f4 0x142a94820
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener {
extern float DEG_15_bhkTelekinesisListener;
extern float fMaxAngleToConsiderForwardC_bhkTelekinesisListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener()
{
    fMaxAngleToConsiderForwardC_bhkTelekinesisListener = DEG_15_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener

// @f4 0x142a94840
namespace ns_init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float fSmallAngleS_bhkTelekinesisListener;

void init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener()
{
    fSmallAngleS_bhkTelekinesisListener = DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener

// @f4 0x142a94860
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float fSmallAngleSpeedS_bhkTelekinesisListener;

void init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener()
{
    fSmallAngleSpeedS_bhkTelekinesisListener = DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener

// @f4 0x142a94880
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener {
extern float fBS2HkScaleSC_bhkTelekinesisListener;
extern float vBS2HkScaleSC_bhkTelekinesisListener;
extern float vBS2HkScaleSC_m128_f32_1_bhkTelekinesisListener;
extern float vBS2HkScaleSC_m128_f32_2_bhkTelekinesisListener;

void init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener()
{
	vBS2HkScaleSC_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
	vBS2HkScaleSC_m128_f32_1_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
	vBS2HkScaleSC_m128_f32_2_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener

// @f4 0x142a948b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener {
extern float fHk2BSScaleSC_bhkTelekinesisListener;
extern float vHk2BSScaleSC_bhkTelekinesisListener;
extern float vHk2BSScaleSC_m128_f32_1_bhkTelekinesisListener;
extern float vHk2BSScaleSC_m128_f32_2_bhkTelekinesisListener;

void init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener()
{
	vHk2BSScaleSC_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
	vHk2BSScaleSC_m128_f32_1_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
	vHk2BSScaleSC_m128_f32_2_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener

// @f4 0x142bd4980
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener

// @f4 0x142bd49e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener

// @f4 0x142bd49f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_2

// @f4 0x142bd4a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_bhkTelekinesisListener_3
