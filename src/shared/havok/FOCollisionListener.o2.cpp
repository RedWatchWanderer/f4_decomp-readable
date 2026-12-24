// Functions of shared/havok/FOCollisionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140630aa0
namespace ns_lambda_3763db3e_ctor_FOCollisionListener {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_FOCollisionListener(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_FOCollisionListener

// @f4 0x140630ac0
namespace ns_lambda_3763db3e_operator_call_FOCollisionListener {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_FOCollisionListener(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_FOCollisionListener(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_FOCollisionListener

// @f4 0x140630b00
namespace ns_hkMath_quadReciprocal_FOCollisionListener {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_FOCollisionListener(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_FOCollisionListener

// @f4 0x140630b20
namespace ns_lambda_3917b636_ctor_FOCollisionListener {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_FOCollisionListener(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_FOCollisionListener

// @f4 0x140630b30
namespace ns_lambda_3917b636_operator_call_FOCollisionListener {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_FOCollisionListener(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_FOCollisionListener

// @f4 0x140630b80
namespace ns_lambda_4b841932_operator_call_FOCollisionListener {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_FOCollisionListener(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_FOCollisionListener

// @f4 0x140630bd0
namespace ns_FOCollisionListener_ctor {
// src: PC_PDB_2019 0x140630bd0

class FOCollisionListener;

extern "C" FOCollisionListener* BSTSingletonSDMBase_pinstanceS_36;
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* p);

struct SingletonStandIn {
    char pad[8];

    SingletonStandIn(FOCollisionListener* self);
};

struct DamageStandIn {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    DamageStandIn() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class FOCollisionListener : public SingletonStandIn {
public:
    FOCollisionListener();

    virtual void update() {}

    DamageStandIn damage;
};

FOCollisionListener::FOCollisionListener() : SingletonStandIn(this) {}

inline SingletonStandIn::SingletonStandIn(FOCollisionListener* self) {
    SingletonStandIn* base = reinterpret_cast<SingletonStandIn*>(reinterpret_cast<char*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_36 = static_cast<FOCollisionListener*>(base);
}
}   // namespace ns_FOCollisionListener_ctor

// @f4 0x140630c30
namespace ns_FOCollisionListener_dtor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_36;
extern void* FOCollisionListener_vftable[];
unsigned __int64 FOCollisionListener_ClearDamageImpacts();
unsigned __int64 BSTArray_dtor_FOCollisionListener(void*);

void FOCollisionListener_dtor(Object* apThis)
{
	apThis->pVtable = FOCollisionListener_vftable;
	unsigned __int64 r0 = FOCollisionListener_ClearDamageImpacts();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTArray_dtor_FOCollisionListener(&apThis->k10);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_36 = 0;
}
}   // namespace ns_FOCollisionListener_dtor

// @f4 0x1429d9020
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOCollisionListener {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOCollisionListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOCollisionListener

// @f4 0x1429d9030
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener

// @f4 0x1429d9040
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_2

// @f4 0x1429d9050
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOCollisionListener_3

// @f4 0x1429d9060
namespace ns_init_DEG_15_FOCollisionListener {
extern float DEG_1_FOCollisionListener;
extern float real_41700000;
extern float DEG_15_FOCollisionListener;

void init_DEG_15_FOCollisionListener()
{
	DEG_15_FOCollisionListener = real_41700000 * DEG_1_FOCollisionListener;
}
}   // namespace ns_init_DEG_15_FOCollisionListener

// @f4 0x1429d9080
namespace ns_init_DEG_1_FOCollisionListener {
extern float DEG_TO_RAD_FOCollisionListener;
extern float DEG_1_FOCollisionListener;

void init_DEG_1_FOCollisionListener()
{
    DEG_1_FOCollisionListener = DEG_TO_RAD_FOCollisionListener;
}
}   // namespace ns_init_DEG_1_FOCollisionListener

// @f4 0x1429d90a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FOCollisionListener {
extern char EmptyIdentifierSC_FOCollisionListener;
extern void SubgraphIdentifier_ctor_u_int64(void*, int);

void init_SubgraphDataUtils_EmptyIdentifierSC_FOCollisionListener()
{
    SubgraphIdentifier_ctor_u_int64(&EmptyIdentifierSC_FOCollisionListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FOCollisionListener

// @f4 0x1429d90b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_FOCollisionListener {
extern float fHk2BSScaleSC_FOCollisionListener;
extern float fBS2HkScaleSC_FOCollisionListener;

float init_bhkConvert_fBS2HkScaleSC_FOCollisionListener()
{
    fBS2HkScaleSC_FOCollisionListener = 1.0f / fHk2BSScaleSC_FOCollisionListener;
    return 1.0f / fHk2BSScaleSC_FOCollisionListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FOCollisionListener

// @f4 0x1429d90d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOCollisionListener {
extern float DEG_15_FOCollisionListener;
extern float fMaxAngleToConsiderForwardC_FOCollisionListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FOCollisionListener()
{
    fMaxAngleToConsiderForwardC_FOCollisionListener = DEG_15_FOCollisionListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOCollisionListener

// @f4 0x1429d9160
namespace ns_init_Movement_Constants_fSmallAngleS_FOCollisionListener {
extern float DEG_1_FOCollisionListener;
extern float fSmallAngleS_FOCollisionListener;

void init_Movement_Constants_fSmallAngleS_FOCollisionListener()
{
    fSmallAngleS_FOCollisionListener = DEG_1_FOCollisionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FOCollisionListener

// @f4 0x1429d9180
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener {
extern float DEG_1_FOCollisionListener;
extern float fSmallAngleSpeedS_FOCollisionListener;

void init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener()
{
    fSmallAngleSpeedS_FOCollisionListener = DEG_1_FOCollisionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener

// @f4 0x1429d91a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_FOCollisionListener {
extern float fBS2HkScaleSC_FOCollisionListener;
extern float vBS2HkScaleSC_FOCollisionListener;
extern float vBS2HkScaleSC_m128_f32_1_FOCollisionListener;
extern float vBS2HkScaleSC_m128_f32_2_FOCollisionListener;

void init_bhkConvert_vBS2HkScaleSC_FOCollisionListener()
{
	vBS2HkScaleSC_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
	vBS2HkScaleSC_m128_f32_1_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
	vBS2HkScaleSC_m128_f32_2_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FOCollisionListener

// @f4 0x1429d91d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_FOCollisionListener {
extern float fHk2BSScaleSC_FOCollisionListener;
extern float vHk2BSScaleSC_FOCollisionListener;
extern float vHk2BSScaleSC_m128_f32_1_FOCollisionListener;
extern float vHk2BSScaleSC_m128_f32_2_FOCollisionListener;

void init_bhkConvert_vHk2BSScaleSC_FOCollisionListener()
{
	vHk2BSScaleSC_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
	vHk2BSScaleSC_m128_f32_1_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
	vHk2BSScaleSC_m128_f32_2_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FOCollisionListener
