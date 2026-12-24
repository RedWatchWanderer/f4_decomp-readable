// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <float.h>
#include <atomic>
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140fa9b50
namespace ns_lambda_3917b636_operator_call_Explosion {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Explosion(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Explosion

// @f4 0x140fa9ba0
namespace ns_lambda_4b841932_operator_call_Explosion {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Explosion(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_Explosion

// @f4 0x140fa9c10
namespace ns_lambda_b4f61d57_operator_call_Explosion {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_Explosion(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_Explosion

// @f4 0x140fa9c70
namespace ns_lambda_8070c6ed_operator_call_Explosion {
// lambda_8070c6ed_operator_call_Explosion: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t lambda_8070c6ed_operator_call_Explosion(void* a_key, Item* a_item);
};

uint32_t Callback::lambda_8070c6ed_operator_call_Explosion(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_Explosion

// @f4 0x140fa9cb0
namespace ns_IExplosionFactory_dtor {
// src: RTTI
class IExplosionFactory
{
public:
    IExplosionFactory() {}
    virtual ~IExplosionFactory();

    void IExplosionFactory_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IExplosionFactory::IExplosionFactory_dtor()
{
    this->IExplosionFactory::IExplosionFactory();
}
}   // namespace ns_IExplosionFactory_dtor

// @f4 0x140fa9cd0
namespace ns_IExplosionFactory_GetFactory {
extern uint8_t bExplosionFactoriesInitialized_Explosion;
extern uint64_t pExplosionFactoriesA_Explosion;
extern uint64_t pExplosionFactoriesA_1;

uint64_t IExplosionFactory_GetFactory(uint8_t index)
{
    if (bExplosionFactoriesInitialized_Explosion == 0)
    {
        bExplosionFactoriesInitialized_Explosion = 1;
        pExplosionFactoriesA_Explosion = 0;
        pExplosionFactoriesA_1 = 0;
    }
    if (index < 2)
        return (&pExplosionFactoriesA_Explosion)[index];
    return 0;
}
}   // namespace ns_IExplosionFactory_GetFactory

// @f4 0x140fa9d10
namespace ns_IExplosionFactory_RegisterFactory {
extern uint8_t bExplosionFactoriesInitialized_Explosion;
extern uint64_t pExplosionFactoriesA_Explosion;
extern uint64_t pExplosionFactoriesA_1;

void IExplosionFactory_RegisterFactory(uint8_t index, uint64_t value)
{
    if (bExplosionFactoriesInitialized_Explosion == 0)
    {
        bExplosionFactoriesInitialized_Explosion = 1;
        pExplosionFactoriesA_Explosion = 0;
        pExplosionFactoriesA_1 = 0;
    }

    if (index < 2)
    {
        uint64_t* slots = &pExplosionFactoriesA_Explosion;
        slots[index] = value;
    }
}
}   // namespace ns_IExplosionFactory_RegisterFactory

// @f4 0x140fa9d50
namespace ns_IExplosionFactory_UnregisterFactory {
extern bool bExplosionFactoriesInitialized_Explosion;
extern void* pExplosionFactoriesA_Explosion[2];

void IExplosionFactory_UnregisterFactory(uint8_t index)
{
    if (!bExplosionFactoriesInitialized_Explosion)
    {
        bExplosionFactoriesInitialized_Explosion = true;
        memset(pExplosionFactoriesA_Explosion, 0, sizeof(pExplosionFactoriesA_Explosion));
    }
    if (index < 2)
        pExplosionFactoriesA_Explosion[index] = 0;
}
}   // namespace ns_IExplosionFactory_UnregisterFactory

// @f4 0x140faa0b0
namespace ns_Explosion_Manager_AddTransientRef {
// Under the lock, stores a float value for the reference's handle in the value map.

struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

struct HandleSource
{
	ObjectRefHandle* TESObjectREFR_GetHandle(ObjectRefHandle* a_out) throw();  // the object's handle
};

struct HandleValueMap
{
	void BSTArray_Add_Explosion(const ObjectRefHandle& a_handle, float a_value) throw();
};

struct LockedSpinLock : BSSpinLock
{
	void BSSpinLock_Lock(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->BSSpinLock_Lock(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct HandleValueTable
{
	void Explosion_Manager_AddTransientRef(HandleSource* a_source, float a_value);

	uint32_t unk00;          // 00
	LockedSpinLock lock;     // 04
	uint32_t unk0C;          // 0C
	uint64_t unk10;          // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	HandleValueMap values;   // 28
};

void HandleValueTable::Explosion_Manager_AddTransientRef(HandleSource* a_source, float a_value)
{
	SpinLockGuard guard(&lock);
	ObjectRefHandle handle;
	values.BSTArray_Add_Explosion(*a_source->TESObjectREFR_GetHandle(&handle), a_value);
}
}   // namespace ns_Explosion_Manager_AddTransientRef

// @f4 0x140faa140
namespace ns_Explosion_Manager_Update_void {
extern float appTimer_fDelta;
void Explosion_Manager_Update_float(void*, float);

void Explosion_Manager_Update_void(void* apArg1)
{
    Explosion_Manager_Update_float(apArg1, appTimer_fDelta);
}
}   // namespace ns_Explosion_Manager_Update_void

// @f4 0x140faa620
namespace ns_Explosion_Manager_LoadGame {
struct Record {
    uint32_t first;
    uint32_t second;
};

struct Owner {
    uint8_t unk00[0x28];
    Record* records;
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BSTArray_SetSize_Explosion(Record** array, uint32_t count);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, Record* record);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* destination, uint32_t size, uint32_t count);

void Explosion_Manager_LoadGame(Owner* owner, void* stream)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_SetSize_Explosion(&owner->records, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Record* record = &owner->records[i];
        BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, record);
        BGSLoadGameBuffer_LoadDataEndian(stream, &record->second, 4, 4);
    }
}
}   // namespace ns_Explosion_Manager_LoadGame

// @f4 0x140faa6c0
namespace ns_Explosion_Manager_Revert {
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

// Explosion_Manager_Revert: frees the array at offset 0x28.  src: reasoned name (placeholder kept)
void Explosion_Manager_Revert(char* self)
{
    ((HeapArray*)(self + 0x28))->Clear();
}
}   // namespace ns_Explosion_Manager_Revert

// @f4 0x140faa7d0
namespace ns_operator_eq_Explosion {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_Explosion(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_Explosion

// @f4 0x140faa830
namespace ns_Explosion_ctor_void {
struct Explosion
{
    void* vt0;
    uint8_t pad8[0x18];
    void* __restrict vt20;
    char pad28[0x8];
    void* __restrict vt30;
    void* vt38;
    void* vt40;
    void* vt48;
    void* vt50;
    void* vt58;
    uint8_t Collector[0x410];
    bool pad60[0xb0];
    void* hExplosionDBHandle;
    float fAge;
    float fAudioLifetime;
    float f3dLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* __restrict TargetListHead;
    void* TargetListTail;
    int8_t pad580[0x8];
    uint8_t SoundHandleA[0x28];
    void* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    int32_t hCreatedRef;
    uint8_t pad59c[0x4];
    void* __restrict pCaster;
    void* spActorCause;
    uint8_t WeaponSource[0x10];
    int iFrameCount;
    uint8_t pad5c4[0xc];
    float ClosestPointX;
    float ClosestPointY;
    float ClosestPointZ;
    uint8_t pad5dc[0x4];
    float ClosestPointNormalX;
    float ClosestPointNormalY;
    float ClosestPointNormalZ;
    uint8_t pad5ec[0x4];
    float fCalculatedDamage;
    float fScale;
    uint32_t uiFlags;
};

extern void* Explosion_vftable[];
extern void* Explosion_vftable_2[];
extern void* Explosion_vftable_3[];
extern void* Explosion_vftable_4[];
extern void* Explosion_vftable_5[];
extern void* Explosion_vftable_6[];
extern void* Explosion_vftable_7[];
extern void* Explosion_vftable_8[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void TESObjectREFR_ctor(void*) throw();
void hknpClosestUniqueBodyIdHitCollector_ctor(void*);
void BSTArrayBase_ctor(void*) throw();
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, void*, void*);

Explosion* Explosion_ctor_void(Explosion* apExplosion)
{
    TESObjectREFR_ctor(apExplosion);
    apExplosion->vt0 = (void*)Explosion_vftable;
    (&apExplosion->vt20)[0] = (void*)Explosion_vftable_2;
    apExplosion->vt30 = (void*)Explosion_vftable_3;
    apExplosion->vt38 = (void*)Explosion_vftable_4;
    apExplosion->vt40 = (void*)Explosion_vftable_5;
    (&apExplosion->vt48)[0] = (void*)Explosion_vftable_6;
    apExplosion->vt50 = (void*)Explosion_vftable_7;
    (&apExplosion->vt58)[0] = (void*)Explosion_vftable_8;
    hknpClosestUniqueBodyIdHitCollector_ctor(0x110 + (((((int8_t*)apExplosion)))));
    apExplosion->hExplosionDBHandle = 0;
    apExplosion->fAge = 0;
    apExplosion->f3dLifetime = 0;
    apExplosion->fAudioLifetime = 0;
    (&apExplosion->fInnerRadius)[0] = 0;
    (&apExplosion->fBuildTime)[0] = 0;
    apExplosion->fOuterRadius = 0;
    (&apExplosion->fImageSpaceRadius)[0] = 0;
    (&apExplosion->fDamageMult)[0] = 1.0f;
    apExplosion->TargetListHead = 0;
    (&apExplosion->TargetListTail)[0] = 0;
    *(uint32_t*)(0x558 + ((bool*)apExplosion)) = 0x80000000;
    BSTArrayBase_ctor(0x580 + ((((((uint8_t*)apExplosion))))));
    apExplosion->spLight = 0;
    (&apExplosion->hOwner)[0] = 0;
    (&apExplosion->hCreatedRef)[0] = 0;
    (&apExplosion->hExplodedRef)[0] = 0;
    apExplosion->pCaster = 0;
    (&apExplosion->spActorCause)[0] = 0;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(0x5b0 + (((char*)apExplosion)), (void*)0, (void*)0);
    apExplosion->iFrameCount = 0;
    (&apExplosion->ClosestPointX)[0] = NiPoint3_ZERO_2;
    apExplosion->ClosestPointY = NiPoint3_ZERO_y;
    apExplosion->ClosestPointZ = NiPoint3_ZERO_z;
    (&apExplosion->ClosestPointNormalX)[0] = NiPoint3_ZERO_2;
    apExplosion->ClosestPointNormalY = NiPoint3_ZERO_y;
    apExplosion->ClosestPointNormalZ = NiPoint3_ZERO_z;
    (&apExplosion->fCalculatedDamage)[0] = -1.0f;
    apExplosion->fScale = 1.0f;
    apExplosion->uiFlags = 0;
    return apExplosion;
}
}   // namespace ns_Explosion_ctor_void

// @f4 0x140fac070
namespace ns_Explosion_Kill {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual unsigned int V40(unsigned char);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueSet3DNull(unsigned __int64, Object*);

unsigned int Explosion_Kill(Object* apThis)
{
	if (!((unsigned char)(apThis->u10 >> 5) & 1))
	{
	TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, apThis);
	return apThis->V40(1);

	}
	return apThis->u10 >> 5;
}
}   // namespace ns_Explosion_Kill

// @f4 0x140fac400
namespace ns_Explosion_InitHavok {
extern "C" void Explosion_InitHavok(void* rcx)
{
    struct Source {
        uint64_t unk00[31];
        uintptr_t target_ptr;
    };

    Source* self = (Source*)rcx;
    uintptr_t rax = self->unk00[0x78 / 8];

    uintptr_t* ptr_field = (uintptr_t*)((uint8_t*)rcx + 0xf0);
    uintptr_t rax_val = *ptr_field;

    if (rax_val != 0)
    {
        uint16_t* target = (uint16_t*)rax_val;
        target[0x20 / 2] |= 1;
    }
}
}   // namespace ns_Explosion_InitHavok

// @f4 0x140fac420
namespace ns_Explosion_AttachDistant {
class Object;
class Type;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58(unsigned __int64, unsigned char);
};

extern unsigned __int64 tes_2;
extern Type* BGSTerrainManager_spLODRoot;
unsigned __int64 TES_GetWorldSpace(unsigned __int64);
unsigned __int64 TESWorldSpace_GetTerrainManager(unsigned __int64, unsigned int);

void Explosion_AttachDistant(Object* apThis)
{
	unsigned __int64 r0 = apThis->V140();
	if (r0)
	{
	unsigned __int64 r1 = TES_GetWorldSpace(tes_2);
	if (r1)
	{
	unsigned __int64 r2 = TES_GetWorldSpace(tes_2);
	unsigned __int64 r3 = TESWorldSpace_GetTerrainManager(r2, 0);
	if (r3)
	{
	Type* v0 = BGSTerrainManager_spLODRoot;
	if (v0)
	{
	v0->V58(r0, 1);
	return;
	}
	}
	}
	}
}
}   // namespace ns_Explosion_AttachDistant

// @f4 0x140fac490
namespace ns_Explosion_Update {
struct VTable
{
    void* slots[0x650 / 8];
};

struct RefFlags
{
    unsigned int b0to4 : 5;
    unsigned int b5 : 1;
    unsigned int rest : 26;
    bool bit5() const { return b5 ? true : false; }
};

struct ExplFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2to8 : 7;
    unsigned int b9 : 1;
    unsigned int rest : 22;
    bool bit1() const { return b1 ? true : false; }
    bool bit9() const { return b9 ? true : false; }
};

class Explosion
{
public:
    char unused00[8];
    RefFlags refrFlags;
    char unused14[0x528 - 0x14];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    char unused538[0x588 - 0x538];
    void* spLight;
    char unused590[0x5c0 - 0x590];
    int iFrameCount;
    char unused5c4[0x5f8 - 0x5c4];
    ExplFlags uiFlags;

    // src: PC_PDB_2019 0x140fac490
    virtual void Update(float afDelta);
};

extern char TaskQueueInterface_pInstance[];
extern char real_3f800000[];

bool Explosion_CheckInit3D(Explosion* self);
void Explosion_UpdateAudioLifetime(Explosion* self);
void TaskQueueInterface_QueueSet3DNull(void* queue, Explosion* ref);
void Explosion_ApplyImpactDecals(Explosion* self);

// src: PC_PDB_2019 0x140fac490
void Explosion::Update(float afDelta)
{
    if (!Explosion_CheckInit3D(this))
        return;

    if (fAge >= fBuildTime && !uiFlags.bit1())
    {
        VTable* vt = *(VTable**)this;
        ((void(__cdecl*)(Explosion*))vt->slots[0x640 / 8])(this);
    }

    void* light = spLight;
    ++iFrameCount;
    if (light)
    {
        void* holder = *(void**)((char*)this + 0xe0);
        void* data = *(void**)((char*)holder + 0xd8);
        float value = fAge * 2.0f / f3dLifetime;
        value = *(float*)real_3f800000 - value;
        value *= *(float*)((char*)data + 0x180);
        float stored = 0.0f;
        if (value >= 0.0f)
            stored = value;
        *(float*)((char*)light + 0x144) = stored;
    }

    if (!uiFlags.bit9())
        Explosion_UpdateAudioLifetime(this);

    float age = fAge;
    float audio = fAudioLifetime;
    float limit = f3dLifetime > audio ? f3dLifetime : audio;
    if (age > limit)
    {
        if (!refrFlags.bit5())
        {
            TaskQueueInterface_QueueSet3DNull(*(void**)TaskQueueInterface_pInstance, this);
            VTable* vt = *(VTable**)this;
            ((void(__cdecl*)(Explosion*, bool))vt->slots[0x140 / 8])(this, true);
        }
    }
    else
    {
        Explosion_ApplyImpactDecals(this);
    }
    fAge += afDelta;
}
}   // namespace ns_Explosion_Update

// @f4 0x140fac5d0
namespace ns_Explosion_GetExplosionBase {
// Explosion_GetExplosionBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetExplosionBase(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace ns_Explosion_GetExplosionBase

// @f4 0x140fac5e0
namespace ns_Explosion_GetAllowPromoteToPersistent {
class ChainExplosion;

bool Explosion_GetAllowPromoteToPersistent(const ChainExplosion*)
{
    return false;
}
}   // namespace ns_Explosion_GetAllowPromoteToPersistent

// @f4 0x140fac5f0
namespace ns_Explosion_IsExplosion_Explosion {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion_Explosion(ChainExplosion* self)
{
    return self;
}
}   // namespace ns_Explosion_IsExplosion_Explosion

// @f4 0x140fac600
namespace ns_Explosion_IsExplosion_Explosion_2 {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion_Explosion_2(ChainExplosion* self)
{
    return self;
}
}   // namespace ns_Explosion_IsExplosion_Explosion_2

// @f4 0x140fac610
namespace ns_Explosion_IsDistant {
struct Explosion_IsDistant_Data
{
    uint8_t  unk00[0x10];
    uint32_t unkLow : 13; // 0x10
    uint32_t bit13 : 1;
    uint32_t unkHigh : 18;
    bool IsBit13() const { return bit13 ? true : false; }
};

// Reasoned: whether there is no data (0xb8) or its bit 13 is set.
struct Explosion_IsDistant_Owner
{
    bool Explosion_IsDistant() const;

    uint8_t             unk00[0xb8];
    Explosion_IsDistant_Data* data; // 0xb8
};

bool Explosion_IsDistant_Owner::Explosion_IsDistant() const
{
    if (!data || data->IsBit13())
        return true;
    return false;
}
}   // namespace ns_Explosion_IsDistant

// @f4 0x140fac640
namespace ns_Explosion_SaveGame {
class BGSSaveFormBuffer;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad30[0x110 - 0x30];
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class __declspec(align(16)) NiPoint3A
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveData(const NiPoint3A* apData, uint32_t auiSize, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (MagicCaster; vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, writes the caster to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
};

// src: PC_PDB_2019 (ActorCause; layout from the code)
class ActorCause
{
public:
    uint8_t pad00[0x10];
    uint32_t uiActorCauseID;    // 10  src: reasoned name
};

// src: symbol map (BSTSmartPointerGamebryoRefCount)
struct BSTSmartPointerGamebryoRefCount
{
};

// src: symbol map (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

class TESObjectWEAP;

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, ObjectRefHandle ahOwner) const;

    TESForm* pObject;           // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019
class Explosion : public TESObjectREFR
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Collector[0x520 - 0x110];                                           // 110
    void* hExplosionDBHandle;                                                   // 520
    float fAge;                                                                 // 528
    float f3dLifetime;                                                          // 52c
    float fAudioLifetime;                                                       // 530
    float fBuildTime;                                                           // 534
    float fInnerRadius;                                                         // 538
    float fOuterRadius;                                                         // 53c
    float fImageSpaceRadius;                                                    // 540
    float fDamageMult;                                                          // 544
    uint8_t TargetList[0x10];                                                   // 548
    uint8_t SoundHandleA[0x588 - 0x558];                                        // 558
    void* spLight;                                                              // 588
    ObjectRefHandle hOwner;                                                     // 590
    ObjectRefHandle hExplodedRef;                                               // 594
    ObjectRefHandle hCreatedRef;                                                // 598
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;  // 5a0
    NonActorMagicCaster* pCaster;                                               // 5a8
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;                             // 5b0
    int32_t iFrameCount;                                                        // 5c0
    NiPoint3A ClosestPoint;                                                     // 5d0
    NiPoint3A ClosestPointNormal;                                               // 5e0
    float fCalculatedDamage;                                                    // 5f0
    float fScale;                                                               // 5f4
    uint32_t uiFlags;                                                           // 5f8
};

// src: PC_PDB_2019 0x140fac640
void Explosion::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESObjectREFR::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAge);
    apSaveGameBuffer->Write(f3dLifetime);
    apSaveGameBuffer->Write(fInnerRadius);
    apSaveGameBuffer->Write(fOuterRadius);
    apSaveGameBuffer->Write(fImageSpaceRadius);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(iFrameCount);
    apSaveGameBuffer->Write(fBuildTime);
    apSaveGameBuffer->Write(fDamageMult);
    apSaveGameBuffer->SaveData(&ClosestPoint, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->SaveData(&ClosestPointNormal, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(fCalculatedDamage);
    HandlePointer<TESObjectREFR> spowner = LookupHandle(hOwner);
    apSaveGameBuffer->SaveFormID(spowner.m_pointer, 0);
    if (spowner.m_pointer)
        spowner.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spexplodedRef = LookupHandle(hExplodedRef);
    apSaveGameBuffer->SaveFormID(spexplodedRef.m_pointer, 0);
    if (spexplodedRef.m_pointer)
        spexplodedRef.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spcreatedRef = LookupHandle(hCreatedRef);
    apSaveGameBuffer->SaveFormID(spcreatedRef.m_pointer, 0);
    if (spcreatedRef.m_pointer)
        spcreatedRef.m_pointer->DecRefHandle();
    WeaponSource.SaveGame(apSaveGameBuffer, hOwner);
    apSaveGameBuffer->Write(fScale);
    const int32_t iactorCauseID = spActorCause.m_pointer ? spActorCause.m_pointer->uiActorCauseID : -1;
    apSaveGameBuffer->Write(iactorCauseID);
    const bool bhasCaster = pCaster != 0;
    apSaveGameBuffer->Write(bhasCaster);
    if (bhasCaster)
        pCaster->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_Explosion_SaveGame

// @f4 0x140facd20
namespace ns_Explosion_InitLoadGame {
// The object queried for the flag word at +0x10.  src: reasoned name
struct FlagSource {
    char pad00[0x10];
    uint32_t m_uiFlags;   // +0x10
};

// The step object: a flag source at +0xb8 and the tail dispatch at vtable
// slot 0x630.  src: reasoned name
class StepBase;

class StepVtable
{
public:
    void* m_apSlots[0xc6];                    // 0x000..0x62f
    void (*m_pfnDispatch)(StepBase* pSelf);   // 0x630
};

class StepBase
{
public:
    StepVtable* m_pVtable;                    // +0x00
    char pad08[0xb0];                         // +0x08
    FlagSource* m_pFlags;                     // +0xb8
};

// The step's per-frame update.  src: reasoned name
extern "C" void TESObjectREFR_InitLoadGame(StepBase* pSelf);

// Runs the base update, then dispatches unless the object's bit 13 is clear.
// src: reasoned name
void Explosion_InitLoadGame(StepBase* pSelf)
{
    TESObjectREFR_InitLoadGame(pSelf);

    FlagSource* pFlags = pSelf->m_pFlags;
    if (pFlags != NULL)
    {
        uint8_t uiBit = (uint8_t)(pFlags->m_uiFlags >> 0x0d) & 1;
        if (uiBit == 0)
            return;
    }

    pSelf->m_pVtable->m_pfnDispatch(pSelf);
}
}   // namespace ns_Explosion_InitLoadGame

// @f4 0x140facd70
namespace ns_Explosion_FinishLoadGame {
extern void* BSTSingletonSDMBase_pinstanceS_262;
void TESObjectREFR_FinishLoadGame(void*);
void Explosion_Manager_Add(void*, void*);

void Explosion_FinishLoadGame(void* apArg1)
{
    TESObjectREFR_FinishLoadGame(apArg1);
    Explosion_Manager_Add(BSTSingletonSDMBase_pinstanceS_262, apArg1);
}
}   // namespace ns_Explosion_FinishLoadGame

// @f4 0x140facda0
namespace ns_Explosion_Revert {
extern __declspec(thread) uint32_t etMemContextS_2;
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
  ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
  uint32_t saved;
};

struct NiPoint3 {
  float x, y, z;
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern NiPoint3 NiPoint3_ZERO_2;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, uint32_t *apuiInitFence) throw();
inline void MemoryFree(void *apMem) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
}

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();
extern void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void *self, void *apDeallocateFn, void *apArg) throw();

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (data) {
      BSTArrayHeapAllocator::Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};

class ActorCause {
public:
  void DecRefCount() throw();
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  void reset() throw() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      old->DecRefCount();
    }
  }
};

class BGSLoadFormBuffer;

class TESObjectREFR {
public:
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  char refData[0x110 - 8];
};

class Explosion : public TESObjectREFR {
public:
  class ExplodedLimb;
  class ExplosionTarget {
  public:
    uint32_t hRef;
    uint32_t uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
  };

  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);

  char explosionData[0x544 - 0x110];
  float fDamageMult;
  BSSimpleList<ExplosionTarget *> TargetList;
  char sounds[0x5a0 - 0x558];
  BSTSmartPointer<ActorCause> spActorCause;
  char sourceData[0x5d0 - 0x5a8];
  NiPoint3A ClosestPoint;
  NiPoint3A ClosestPointNormal;
  float fCalculatedDamage;
  float fScale;
  uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140facda0
void Explosion::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x5d);
  TESObjectREFR::Revert(apLoadGameBuffer);
  uiFlags = 0;
  spActorCause.reset();
  fDamageMult = 1.0f;
  ClosestPoint = NiPoint3_ZERO_2;
  ClosestPointNormal = NiPoint3_ZERO_2;
  while (TargetList.m_pkNext || TargetList.m_item) {
    delete TargetList.m_item;
    BSSimpleList<ExplosionTarget *> *pNext = TargetList.m_pkNext;
    if (pNext) {
      TargetList.m_pkNext = pNext->m_pkNext;
      TargetList.m_item = pNext->m_item;
      pNext->m_pkNext = 0;
      BSSimpleList_Explosion_ExplosionTarget_RemoveAll(pNext, 0, 0);
      MemoryFree(pNext);
    } else {
      TargetList.m_item = 0;
    }
  }
}
}   // namespace ns_Explosion_Revert

// @f4 0x140fad0d0
namespace ns_Explosion_GetOwnerActor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x590];
    unsigned char m590; // +0x590
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


extern "C" void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);

// src: PC_PDB_2019 0x140fad0d0
void* Explosion_GetOwnerActor(Object* apArg1)
{
    Object2* tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&apArg1->m590, &tmp);
    Object2* value6;
    if (tmp != 0)
    {
        Object3* sub = (Object3*)&tmp->m20;
        value6 = (tmp->m1a == 0x41 ? tmp : 0);
        long result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    else
    {
        value6 = 0;
    }
    return value6;
}
}   // namespace ns_Explosion_GetOwnerActor

// @f4 0x140fad130
namespace ns_Explosion_GetActorCause {
// Explosion_GetActorCause: qword field getter at far offset 0x5a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetActorCause(void* self) { return *(long long*)((char*)self + 0x5a0); }
}   // namespace ns_Explosion_GetActorCause

// @f4 0x140faf910
namespace ns_Explosion_PushActor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void AIProcess_KnockExplosion(unsigned __int64, Arg1*, void*, float);

void Explosion_PushActor(Object* apThis, Arg1* apArg1, float afArg2)
{
	if (apArg1)
	{
	unsigned __int64 v0 = apArg1->u300;
	if (v0)
	{
	if (afArg2 > 0.15f)
	{
	AIProcess_KnockExplosion(v0, apArg1, &apThis->kd0, 0.0f);
	return;
	}
	}
	}
}
}   // namespace ns_Explosion_PushActor

// @f4 0x140faf950
namespace ns_Explosion_AddSound {
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

struct NiAVObject {
    char pad[0xa0];
    NiPoint3 position;  // 0xa0
};
struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// A sound handle: id, assumed-success flag and state.  src: PDB 1.10.155
struct BSSoundHandle {
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct TESObjectREFR {
    char vftable[8];
};

// The 31-bit allocation size and the internal-buffer flag.  src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback handed to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable), allocator(a) {}
};

// BSTSmallArray<BSSoundHandle, 4> as embedded in an Explosion.  src: PDB 1.10.155
struct SoundHandleArray {
    SmallArrayCore core;   // 0x00
    char pad0[4];          // 0x04
    void* buffer;          // 0x08
    char pad1[0x18];       // 0x10
    BSTArrayBase base;     // 0x28
};

struct Explosion : TESObjectREFR {
    char pad[0x550];
    SoundHandleArray SoundHandleA;  // 0x558
};

extern "C" void* TESObjectREFR_Get3D_void(void* object);
extern "C" void* BSAudioManager_QInstance();
extern "C" float BSAudioManager_GetListenerDistance(void* manager, const void* point);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);
extern "C" void BSAudioManager_GetSoundHandle(void* manager, void* handle, const void* descriptor, float distance, unsigned int flags, void* extra);
extern "C" bool BSSoundHandle_IsValid(void* handle);
extern "C" void BSSoundHandle_SetObjectToFollow(void* handle, void* object);
extern "C" void BSSoundHandle_Play(void* handle);

// Explosion::AddSound  // src: PC_PDB_2019 0x140faf950
bool Explosion_AddSound(Explosion* self, const BGSSoundDescriptorForm& arSound)
{
    NiAVObject* object3D = (NiAVObject*)TESObjectREFR_Get3D_void(self);
    float listenerDistance;
    if (object3D != nullptr) {
        const NiPoint3* point = &object3D->position;
        listenerDistance = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), point);
    } else {
        listenerDistance = 0.0f;
    }

    BSSoundHandle newHandle;
    newHandle.iSoundID = 0xFFFFFFFF;
    newHandle.bAssumeSuccess = false;
    newHandle.eState = 0;

    const BGSSoundDescriptorForm* sound = &arSound;
    if (sound != nullptr)
        sound = (const BGSSoundDescriptorForm*)((const char*)sound + 0x20);

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &newHandle, sound, listenerDistance, 0x10, nullptr);

    bool isValid = BSSoundHandle_IsValid(&newHandle);
    if (isValid) {
        if (object3D != nullptr)
            BSSoundHandle_SetObjectToFollow(&newHandle, object3D);
        BSSoundHandle_Play(&newHandle);

        SoundHandleArray* array = &self->SoundHandleA;
        AllocatorFunctor functor(array);
        unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->core.uiAllocSize, 8);
        if (index != 0xFFFFFFFFu) {
            BSSoundHandle* buffer;
            if (array->core.uiUsingInternalBuffer)
                buffer = (BSSoundHandle*)&array->buffer;
            else
                buffer = (BSSoundHandle*)array->buffer;
            BSSoundHandle* slot = buffer + (unsigned __int64)index;
            if (slot != nullptr)
                *slot = newHandle;
        }
    }
    return isValid;
}
}   // namespace ns_Explosion_AddSound

// @f4 0x140fafa90
namespace ns_Explosion_StartSounds {
struct Unk_Object;

struct Unk_Pair
{
    void* first;   // 0xE0
    void* second;  // 0xE8
};

struct Unk_Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk_Pair pair;  // 0xE0
};

extern Unk_Owner* pWaterExplosion;

void Explosion_StopSounds(Unk_Object* self);
bool Explosion_AddSound(Unk_Object* self, void* entry);

struct Unk_Object
{
    bool Explosion_StartSounds();

    bool HasFlag20() const { return (flags >> 5) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    void* unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk_Owner* owner;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint32_t flags;
};

bool Unk_Object::Explosion_StartSounds()
{
    Explosion_StopSounds(this);
    bool found = false;
    if (owner)
    {
        void* first = owner->pair.first;
        void* second = owner->pair.second;
        found = first && Explosion_AddSound(this, first);
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    if (unkB8 && HasFlag20() && pWaterExplosion)
    {
        void* first = pWaterExplosion->pair.first;
        void* second = pWaterExplosion->pair.second;
        found = (first && Explosion_AddSound(this, first)) || found;
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    return found;
}
}   // namespace ns_Explosion_StartSounds

// @f4 0x140fafba0
namespace ns_Explosion_StopSounds {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Stop(void* self);

struct Cls {
    uint8_t unk00[0x558];
    uint32_t flags;
    uint8_t unk55c[4];
    void* data;
    uint8_t unk568[0x18];
    uint32_t count;
};

extern "C" void Explosion_StopSounds(Cls* self)
{
    uint32_t eax = self->count;
    void* rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->flags & 0x80000000U) {
        rbx = &self->data;
    } else {
        rbx = self->data;
    }
    void* rdi = nullptr;
    if (eax != 0) {
        void* rcx;
        if (self->flags & 0x80000000U) {
            rcx = &self->data;
        } else {
            rcx = self->data;
        }
        rdi = reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(eax) * 8;
    }
    if (rbx != rdi) {
        do {
            if (BSSoundHandle_IsValid(rbx)) {
                BSSoundHandle_Stop(rbx);
            }
            rbx = reinterpret_cast<uint8_t*>(rbx) + 8;
        } while (rbx != rdi);
    }
}
}   // namespace ns_Explosion_StopSounds

// @f4 0x140fafc30
namespace ns_Explosion_UpdateAudioLifetime {
struct TrackedItem;

// Small array of item pointers: up to four inline (flag bit 31 set), otherwise on the heap.
struct ItemSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        TrackedItem** heapItems;
        TrackedItem* localItems[4];
    };                  // 0x08
    uint32_t size;      // 0x28

    TrackedItem** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
    TrackedItem** begin() { return size == 0 ? 0 : data(); }
    TrackedItem** end() { return size == 0 ? 0 : data() + size; }
};

// Visitor that clears allValid when an item fails.
struct ValidityVisitor
{
    bool* allValid;
};

// Owner of the tracked items and the timing derived from them.
struct ItemTracker
{
    uint8_t headerData[0x528];
    float baseDelay;          // 0x528
    uint8_t pad52c[4];
    float delay;              // 0x530
    uint8_t pad534[0x24];
    ItemSmallArray items;     // 0x558
    uint8_t pad588[0x70];
    uint32_t flags;           // 0x5f8
};

void BSTArray_ForEach_lambda_6b8bcab9(ItemSmallArray* items, ValidityVisitor* visitor);
uint64_t BSSoundHandle_GetDuration(TrackedItem* const* item);

// When every item is valid, marks the tracker ready and sets the delay from the longest item time (in ms).
void Explosion_UpdateAudioLifetime(ItemTracker* tracker)
{
    bool allValid = true;
    ValidityVisitor visitor = { &allValid };
    BSTArray_ForEach_lambda_6b8bcab9(&tracker->items, &visitor);
    if (allValid)
    {
        tracker->flags |= 0x200;
        uint64_t longest = 0;
        TrackedItem** item = tracker->items.begin();
        TrackedItem** end = tracker->items.end();
        for (; item != end; ++item)
        {
            if (BSSoundHandle_GetDuration(item) > longest)
                longest = BSSoundHandle_GetDuration(item);
        }
        tracker->delay = (float)longest * 0.001f + tracker->baseDelay;
    }
}
}   // namespace ns_Explosion_UpdateAudioLifetime

// @f4 0x140fafe70
namespace ns_Explosion_DetachLight {
// A reference-counted scene object (refcount after the vtable, deleted through DeleteThis).
class SharedSceneObject
{
public:
    virtual ~SharedSceneObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SceneObjectOwner {
    uint8_t unknown000[0x588];
    SharedSceneObject* attachedObject;
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(void* manager, SharedSceneObject* object);

// src: reasoned name (unregisters the attached object from its manager and drops the owner's reference)
void Explosion_DetachLight(SceneObjectOwner* owner)
{
    if (owner->attachedObject) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, owner->attachedObject);
        SharedSceneObject* object = owner->attachedObject;
        if (object) {
            owner->attachedObject = nullptr;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                object->DeleteThis();
            }
        }
    }
}
}   // namespace ns_Explosion_DetachLight

// @f4 0x140fafed0
namespace ns_Explosion_GetAffectedLimbArray {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSPointerHandle {
    uint32_t iBits;
};

extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* ahTarget, TESObjectREFR* apTarget);
}

class Explosion {
public:
    struct ExplodedLimb {
        uint8_t pad00[0x10];
    };

    struct ExplosionTarget {
        BSPointerHandle hRef;
        uint8_t pad04[0x0c];
        BSTArray<ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
    };

    uint8_t pad00[0x548];
    BSSimpleList<ExplosionTarget*> TargetList;

    BSTArray<ExplodedLimb, BSTArrayHeapAllocator> const* GetAffectedLimbArray(TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x140fafed0
BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const* Explosion::GetAffectedLimbArray(TESObjectREFR* apTarget)
{
    BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* p_LimbArray = 0;
    BSPointerHandle hTarget;
    if (apTarget != 0 && (apTarget->m_uiRefCount & 0x3FF) == 0) {
        hTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle ahTarget;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&ahTarget, apTarget);
        hTarget = ahTarget;
    }

    BSSimpleList<ExplosionTarget*>* p_TargetList = &TargetList;
    do {
        if (p_TargetList == 0 || (p_TargetList->m_pkNext == 0 && p_TargetList->m_item == 0))
            break;
        ExplosionTarget* m_item = p_TargetList->m_item;
        if (m_item != 0 && m_item->hRef.iBits == hTarget.iBits)
            p_LimbArray = &m_item->LimbArray;
        p_TargetList = p_TargetList->m_pkNext;
    } while (p_LimbArray == 0);

    return p_LimbArray;
}
}   // namespace ns_Explosion_GetAffectedLimbArray

// @f4 0x140faff50
namespace ns_Explosion_GetMagicCaster {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct Part {
    char unknown000[0x18];
    Member member;
};

// An object with an optional part at +0x5a8.  src: reasoned name
struct Owner {
    char unknown000[0x5a8];
    Part* part;

    Member* Explosion_GetMagicCaster() const;
};

// The part's member, or the default when there is no part.
Member* Owner::Explosion_GetMagicCaster() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_Explosion_GetMagicCaster

// @f4 0x140faff70
namespace ns_Explosion_Release3DRelatedData {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct Counted {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;
};

struct ExplosionRef {
    void** vtable;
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
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* cell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    Counted* held;
};

extern void* BSShaderManager_St;
void TESObjectREFR_Release3DRelatedData(ExplosionRef* self);
bool TESObjectREFR_HasAddonFlags(void* p);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* p);
void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);
void Explosion_StopSounds(ExplosionRef* self);
void* TESObjectCELL_GetPortalGraph(TESObjectCELL* cell);
void BSPortalGraph_DetachAlwaysRenderChild(void* a, void* b);
void bhkWorld_RemoveObjects(void* p, bool a, uint32_t b);

void Explosion_Release3DRelatedData(ExplosionRef* self)
{
    TESObjectREFR_Release3DRelatedData(self);
    void* target = ((void* (*)(ExplosionRef*))self->vtable[0x460 / 8])(self);
    if (target) {
        ContextSave context(0x5d);
        void* part = ((void* (*)(void*))(*(void***)target)[4])(target);
        if (part && TESObjectREFR_HasAddonFlags(part))
            TESObjectREFR_RemoveMasterParticleAddonNodes(part);
        if (self->held) {
            ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, self->held);
            if (self->held) {
                Counted* old = self->held;
                self->held = 0;
                uint32_t n = _InterlockedDecrement((long*)&old->refCount);
                if (n == 0)
                    old->Destroy();
            }
        }
        Explosion_StopSounds(self);
        TESObjectCELL* cell = self->cell;
        if (cell) {
            void* thing = TESObjectCELL_GetPortalGraph(cell);
            if (thing)
                BSPortalGraph_DetachAlwaysRenderChild(thing, target);
            if (cell->GetHavokWorld())
                bhkWorld_RemoveObjects(target, true, 0);
        }
        context.Restore();
    }
}
}   // namespace ns_Explosion_Release3DRelatedData

// @f4 0x140fb0510
namespace ns_Explosion_OnAddCellPerformQueueReference {
class ChainExplosion;

bool Explosion_OnAddCellPerformQueueReference(const ChainExplosion*)
{
    return false;
}
}   // namespace ns_Explosion_OnAddCellPerformQueueReference

// @f4 0x140fb2260
namespace ns_hknpClosestPointFuncs_compoundVsCompound_Explosion {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Explosion(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Explosion(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_Explosion(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_Explosion

// @f4 0x140fb34c0
namespace ns_lambda_78e2b824_operator_call {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t lambda_78e2b824_operator_call(void*, void* object)
{
    if (BSSoundHandle_IsValid(object) != 0) {
        BSSoundHandle_Stop(object);
    }
    return 1;
}
}   // namespace ns_lambda_78e2b824_operator_call

// @f4 0x140fb34f0
namespace ns_lambda_78e2b824_helper_func_cdecl {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t lambda_78e2b824_helper_func_cdecl(void* object)
{
    if (BSSoundHandle_IsValid(object) != 0) {
        BSSoundHandle_Stop(object);
    }
    return 1;
}
}   // namespace ns_lambda_78e2b824_helper_func_cdecl

// @f4 0x140fb3540
namespace ns_lambda_6b8bcab9_operator_call {
bool BSSoundHandle_IsValid(void* o);
bool BSSoundHandle_IsPlaying(void* o);

struct Closure
{
    char* flag;
    bool lambda_6b8bcab9_operator_call(void* o);
};

bool Closure::lambda_6b8bcab9_operator_call(void* o)
{
    if (BSSoundHandle_IsValid(o) && !BSSoundHandle_IsPlaying(o))
        *flag = 0;
    return *flag != 0;
}
}   // namespace ns_lambda_6b8bcab9_operator_call

// @f4 0x140fb35a0
namespace ns_lambda_6e39fe28_operator_call {
extern "C" uint64_t BSSoundHandle_GetDuration(void* self);

extern "C" uint32_t lambda_6e39fe28_operator_call(void** self, void* arg)
{
    uint64_t v = BSSoundHandle_GetDuration(arg);
    uint64_t* p = static_cast<uint64_t*>(*self);
    if (v > *p) {
        uint64_t v2 = BSSoundHandle_GetDuration(arg);
        *static_cast<uint64_t*>(*self) = v2;
    }
    return 1;
}
}   // namespace ns_lambda_6e39fe28_operator_call

// @f4 0x140fb35f0
namespace ns_LimbSortFunction {
struct ExplodedLimb
{
    uint64_t unk00, unk08;
    float sortValue;        // 0x10
};

// Sort comparison of the limbs hit by an explosion: smallest value first.
int LimbSortFunction(const ExplodedLimb& left, const ExplodedLimb& right)
{
    if (left.sortValue > right.sortValue)
        return 1;
    return right.sortValue > left.sortValue ? -1 : 0;
}
}   // namespace ns_LimbSortFunction

// @f4 0x140fb3680
namespace ns_lambda_392ac1f4_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_392ac1f4_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_392ac1f4_operator_call

// @f4 0x140fb3700
namespace ns_lambda_36d8fdf2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_36d8fdf2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_36d8fdf2_operator_call

// @f4 0x140fb3780
namespace ns_lambda_e42b8485_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e42b8485_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e42b8485_operator_call

// @f4 0x140fb3810
namespace ns_lambda_072d4706_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_072d4706_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_072d4706_operator_call

// @f4 0x140fb3860
namespace ns_lambda_072d4706_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_072d4706_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_072d4706_helper_func_cdecl

// @f4 0x140fb38e0
namespace ns_lambda_1d098455_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_1d098455_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_1d098455_operator_call

// @f4 0x140fb3900
namespace ns_lambda_1d098455_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_1d098455_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_1d098455_helper_func_cdecl

// @f4 0x140fb3950
namespace ns_lambda_adc9ff7d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_adc9ff7d_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_adc9ff7d_operator_call

// @f4 0x140fb39a0
namespace ns_lambda_adc9ff7d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adc9ff7d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_adc9ff7d_helper_func_cdecl

// @f4 0x140fb3a60
namespace ns_lambda_17004079_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_17004079_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_17004079_operator_call

// @f4 0x140fb3aa0
namespace ns_lambda_6c9791ba_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_6c9791ba_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_6c9791ba_operator_call

// @f4 0x140fb3ae0
namespace ns_lambda_4249ffbd_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_4249ffbd_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_4249ffbd_operator_call

// @f4 0x140fb3b10
namespace ns_BSTArray_Add_Explosion {
// twin propagate: copied from matched 0x140ec9fb0 (byte-identical normalised body), references renamed positionally

// BSTArray_Add_Explosion: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t BSTArray_Add_Explosion(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Explosion

// @f4 0x140fb3ba0
namespace ns_BSTBTreePolicy_ClearEachImpl_Explosion {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode_Explosion(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl_Explosion(NodeContainer* container, void* context, bool releaseNodes)
{
	BSTBTreePolicy_ClearNode_Explosion(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_Explosion

// @f4 0x140fb3c00
namespace ns_BSTBTreePolicy_ClearNode_Explosion {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode_Explosion(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode_Explosion(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode_Explosion(pool, cursor, context, release);
    }
    if (release) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_Explosion

// @f4 0x140fb3d90
namespace ns_BSTArray_ConstructItems_Explosion {
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : Handle(arRhs) {}
};

namespace Explosion
{
    struct Manager
    {
        struct TransientRefData
        {
            BSPointerHandle<TESObjectREFR> hRef;  // 00
            float fTime;                          // 04

            TransientRefData(const BSPointerHandle<TESObjectREFR>& ahRef, float afTime) : hRef(ahRef), fTime(afTime) {}
        };
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
    {
        T* pItem = GetData() + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
            new (pItem) T(aP0, aP1);
    }
};

// src: PC_PDB_2019 0x140fb3d90
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR>, float>(
    unsigned int aiStartIndex, unsigned int aiCount, BSPointerHandle<TESObjectREFR> aP0, float aP1);
}   // namespace ns_BSTArray_ConstructItems_Explosion

// @f4 0x140fb3e50
namespace ns_Find_Explosion {
struct Entry { uint8_t unknown0[8]; void* f8; uint8_t unknown10[8]; };
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
struct Key { void* f0; void* f8; };
// Finds the first entry at or after start whose key matches, returning its index or -1.
int Find_Explosion(Arr* arr, Key* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        Entry* e = (Entry*)((char*)arr->data + (size_t)i * 24);
        if (e->f8 == key->f8)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Explosion

// @f4 0x140fb3ea0
namespace ns_Find_Explosion_2 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Explosion : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21,5> > ExplosionHandle;
extern ExplosionHandle BSUntypedPointerHandle_21_5_hNull;
extern ExplosionHandle BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(Explosion* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline ExplosionHandle GetHandle(Explosion* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_21_5_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<ExplosionHandle, Explosion*> ExplosionEqual;
template<>
// src: PC_PDB_2019 0x140fb3ea0
unsigned Find<ExplosionHandle, ExplosionEqual, BSTArrayHeapAllocator, Explosion*>(
    const BSTArray<ExplosionHandle,BSTArrayHeapAllocator>& arArray, Explosion* const& arValue,
    unsigned aiStartIndex, const ExplosionEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const ExplosionHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace ns_Find_Explosion_2

// @f4 0x140fb3f60
namespace ns_Find_Explosion_3 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_Explosion_3

// @f4 0x140fb3fc0
namespace ns_FindFirstGreaterEqualSorted_Explosion {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x140fb3fc0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Explosion

// @f4 0x140fb50a0
namespace ns_Explosion_ExplosionTarget_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class BSTArray_140fb50a0 : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray_140fb50a0() throw() {}
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};
class TESObjectREFR;

class Explosion
{
public:
    struct ExplodedLimb { char pad[0x10]; };
    class ExplosionTarget
    {
    public:
        ExplosionTarget();

        BSPointerHandle<TESObjectREFR> hRef;                    // 0x00
        uint32_t uiFlags;                                       // 0x04
        float fHitFromExplosionSqrLen;                          // 0x08
        BSTArray_140fb50a0<ExplodedLimb> LimbArray;             // 0x10
    };
};

// src: PC_PDB_2019 0x140fb50a0
Explosion::ExplosionTarget::ExplosionTarget()
: uiFlags(0), fHitFromExplosionSqrLen(FLT_MAX)
{
}
}   // namespace ns_Explosion_ExplosionTarget_ctor

// @f4 0x140fb5110
namespace ns_BSSimpleList_Explosion_ExplosionTarget_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Explosion_ExplosionTarget_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Explosion_ExplosionTarget_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_dtor

// @f4 0x140fb51b0
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_ExplodedLimbArray::BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor

// @f4 0x140fb51f0
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x140fb5240
namespace ns_BSTBTreePolicy_dtor_Explosion {
struct Node {
    uint8_t unk00[0x20];
    union {
        void* children[9];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_Explosion(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_Explosion();
};

void Tree::BSTBTreePolicy_dtor_Explosion() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_Explosion(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_Explosion(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 8;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_Explosion

// @f4 0x140fb5320
namespace ns_BSTSmallArray_BSSoundHandle_4_dtor {
// BSTSmallArray_BSSoundHandle_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSSoundHandle_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_BSSoundHandle_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSSoundHandle_4_dtor

// @f4 0x140fb53e0
namespace ns_Explosion_ExplosionTarget_dtor {
struct Array {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct Object {
    char pad00[0x10];
    Array array;  // 10
};
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray(Array* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Destroys the array at +0x10.
void Explosion_ExplosionTarget_dtor(Object* object)
{
    DestroyArray(&object->array);
}
}   // namespace ns_Explosion_ExplosionTarget_dtor

// @f4 0x140fb5430
namespace ns_BSTSmartPointer_operator_assign_ActorCause {
// A reference-counted object with its count at +0x14; ActorCause_DecRefCount drops one reference to it.
struct CountedObject
{
	void*         m_unk00;     // 00
	unsigned int  m_unk08;     // 08
	unsigned int  m_unk0C;     // 0C
	unsigned int  m_unk10;     // 10
	volatile long m_refCount;  // 14
};

void ActorCause_DecRefCount(CountedObject* a_object);

// A counted pointer to such an object.
struct CountedPointer
{
	CountedObject* m_object;  // 00

	CountedPointer& BSTSmartPointer_operator_assign_ActorCause(CountedObject* a_object);
};

// Assigns a new object: takes a reference to it, stores it and drops the reference to the old one.
CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_ActorCause(CountedObject* a_object)
{
	CountedObject* old = m_object;
	if (a_object != old) {
		if (a_object) {
			_InterlockedIncrement(&a_object->m_refCount);
		}
		m_object = a_object;
		if (old) {
			ActorCause_DecRefCount(old);
		}
	}
	return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ActorCause

// @f4 0x140fb5550
namespace ns_ArrayEqualFunctor_operator_call_Explosion {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull_address;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
// ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion * __ptr64>::operator() in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >)
bool ArrayEqualFunctor_operator_call_Explosion(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull_address;
        else
            BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_21_5_hNull_address) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_Explosion

// @f4 0x140fb55c4
namespace ns_Explosion_vector_deleting_dtor {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x18];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55c4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor

// @f4 0x140fb55d0
namespace ns_Explosion_vector_deleting_dtor_2 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x28];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55d0
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_2

// @f4 0x140fb55dc
namespace ns_Explosion_vector_deleting_dtor_3 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x30];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55dc
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_3

// @f4 0x140fb55e8
namespace ns_Explosion_vector_deleting_dtor_4 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x38];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55e8
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_4

// @f4 0x140fb55f4
namespace ns_Explosion_vector_deleting_dtor_5 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x40];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55f4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_5

// @f4 0x140fb5600
namespace ns_Explosion_vector_deleting_dtor_6 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x48];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb5600
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_6

// @f4 0x140fb560c
namespace ns_Explosion_vector_deleting_dtor_7 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x50];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb560c
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_7

// @f4 0x140fb5620
namespace ns_BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_Explosion_ExplosionTarget_RemoveAll(apArg1, 0, 0);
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
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor

// @f4 0x140fb5680
namespace ns_ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140fb5680
// Game/AI/Combat/Explosion.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Explosion;
class IExplosionFactory;

// In Explosion.cpp these two are file statics; they are declared here by their placeholders so the
// relocations resolve. A file static cannot be aliased by a store through the object pointer, which
// the __restrict on the destructor's object pointer below stands in for.
extern bool bExplosionFactoriesInitialized_Explosion;                   // bExplosionFactoriesInitialized
extern IExplosionFactory* pExplosionFactoriesA_Explosion[2];  // pExplosionFactoriesA (0 Explosion, 1 ChainExplosion)

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}

    static void InitFactories()
    {
        if (!bExplosionFactoriesInitialized_Explosion)
        {
            bExplosionFactoriesInitialized_Explosion = true;
            memset(pExplosionFactoriesA_Explosion, 0, sizeof(pExplosionFactoriesA_Explosion));
        }
    }

    static void UnregisterFactory(unsigned char cType)
    {
        InitFactories();
        pExplosionFactoriesA_Explosion[cType] = 0;
    }
};

template <class T, unsigned char TYPE>
class ConcreteExplosionFactory : public IExplosionFactory
{
public:
    virtual ~ConcreteExplosionFactory() { UnregisterFactory(TYPE); }
};

// ConcreteExplosionFactory<Explosion,0>::`scalar deleting destructor'
void* ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor(ConcreteExplosionFactory<Explosion, 0>* __restrict p, unsigned int uiFlags)
{
    p->ConcreteExplosionFactory<Explosion, 0>::~ConcreteExplosionFactory();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor

// @f4 0x140fb5710
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_Explosion {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_Explosion(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_Explosion

// @f4 0x140fb5760
namespace ns_Explosion_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Explosion;

void Explosion_dtor(Explosion* object);  // Explosion's destructor

// src: RTTI (slot 0 of Explosion's vtable, .?AVExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Explosion* object, unsigned int flags)
{
    Explosion_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Explosion_scalar_deleting_dtor

// @f4 0x140fb57c0
namespace ns_ExplosionClosestHitCollector_scalar_deleting_dtor {
// Target: the hkBaseObject constructor at 0x140fb57c0 (ExplosionClosestHitCollector's
// base subobject).  src: RTTI (??_7hkBaseObject@@6B@) and the Havok hkBaseObject
// construction pattern.  The constructor installs its vtable, then registers this
// object with the thread-local memory tracker when the finish-loaded flag is set.

extern "C" {
extern int hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// Thread-local memory tracker reached through TlsGetValue's slot.
struct HavokMemoryTracker {
    virtual void trackerSlot0();
    virtual void trackerSlot1();
    virtual void registerObject(void* object, unsigned long long size);
};

struct HavokThreadMemory {
    unsigned char gap00[0x58];
    HavokMemoryTracker* tracker;
};

// src: RTTI
struct hkBaseObject {
    virtual void hkBaseVirtual();

    hkBaseObject(bool registerWithTracker);
};

hkBaseObject::hkBaseObject(bool registerWithTracker)
{
    if (registerWithTracker & 1) {
        HavokThreadMemory* threadMemory = (HavokThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadMemory->tracker->registerObject(this, 0x90);
    }
}
}   // namespace ns_ExplosionClosestHitCollector_scalar_deleting_dtor

// @f4 0x140fb5800
namespace ns_Explosion_ExplosionTarget_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    ItemArray items;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Object* Explosion_ExplosionTarget_scalar_deleting_dtor(Object* object, int flags)
{
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_Explosion_ExplosionTarget_scalar_deleting_dtor

// @f4 0x140fb58a0
namespace ns_BSTArray_Add_BSPointerHandle_Explosion_BSUntypedPointerHandle_21_5 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_BSPointerHandle_Explosion_BSUntypedPointerHandle_21_5(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_Explosion_BSUntypedPointerHandle_21_5

// @f4 0x140fb5900
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x140fb5990
namespace ns_BSSimpleList_Explosion_ExplosionTarget_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_Explosion_ExplosionTarget_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_AddHead

// @f4 0x140fb5a30
namespace ns_BSTArray_AddUninitialized_Explosion {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Explosion_Manager_TransientRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Explosion

// @f4 0x140fb5a70
namespace ns_BSTArray_AddUninitialized_Explosion_2 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleExplosionBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Explosion_2

// @f4 0x140fb5ab0
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x140fb5af0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion {
struct StateResource;

struct IndexedState
{
    uint32_t values[8];
    StateResource* resources[9];
};

struct SelectedState
{
    uint32_t value;
    StateResource* resource;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion(SelectedState* destination, const IndexedState* source, uint32_t index)
{
    memcpy_s(&destination->value, sizeof(destination->value),
             &source->values[index], sizeof(source->values[index]));
    destination->resource = source->resources[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion

// @f4 0x140fb5b50
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Clear {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_ExplodedLimbArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Clear

// @f4 0x140fb5b80
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear {
// BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x140fb5bc0
namespace ns_BSTBTreePolicy_ClearImpl_Explosion {
extern void BSTBTreePolicy_ClearNode_Explosion(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_Explosion(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_Explosion(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_Explosion

// @f4 0x140fb5c20
namespace ns_BSTArray_ConstructDefaultItems_Explosion {
class TESObjectREFR;
extern const uint32_t BSUntypedPointerHandle_21_5_hNull_address;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull_address) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class Explosion {
public:
    class Manager {
    public:
        struct TransientRefData {
            TransientRefData() : remainingTime(0.0f) {}

            BSPointerHandle<TESObjectREFR> reference;
            float remainingTime;
        };
    };
};

static_assert(sizeof(Explosion::Manager::TransientRefData) == 8, "transient reference stride");

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140fb5c20
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConstructDefaultItems(uint32_t first, uint32_t count)
{
    T* item = static_cast<T*>(this->data) + first;
    for (uint32_t i = 0; i < count; ++i, ++item)
        ::new (item) T;
}

template void BSTArray<Explosion::Manager::TransientRefData>::ConstructDefaultItems(uint32_t, uint32_t);
}   // namespace ns_BSTArray_ConstructDefaultItems_Explosion

// @f4 0x140fb5c50
namespace ns_ConcreteExplosionFactory_Explosion_0_Create {
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* Explosion_ctor_SpawnExplosionData(void* object, void* source);

// Factory method (the creator itself is unused): allocates a 0x600-byte, 16-aligned object from the memory manager
// and constructs it from source.
void* ConcreteExplosionFactory_Explosion_0_Create(void* creator, void* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x600, 0x10, true);
    if (memory)
        return Explosion_ctor_SpawnExplosionData(memory, source);
    return 0;
}
}   // namespace ns_ConcreteExplosionFactory_Explosion_0_Create

// @f4 0x140fb5cb0
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle {
struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Object* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140fb5cb0
BSPointerHandle __fastcall CreateHandle(Object* apObject) {
    BSPointerHandle outHandle;
    if (apObject) {
        outHandle = GetHandle(apObject);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apObject);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle

// @f4 0x140fb5e30
namespace ns_BSTBTreePolicy_DeleteNode_Explosion {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node* head;
};

extern "C" void BSTBTreePolicy_DeleteNode_Explosion(List* self, Node* node, uint8_t flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_Explosion

// @f4 0x140fb5e70
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct RefObj {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj();
    virtual void Destroy();
};

struct PoolEntry {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj* obj;
};

struct Handle {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead_address;
extern "C" volatile uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address;
extern "C" uint64_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address;
extern "C" PoolEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address == 0xffffffffu) {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead_address = idx;
            } else {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address);
    }
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy

// @f4 0x140fb5fd0
namespace ns_TESImageSpaceModifier_GetExplosionInFace {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint64_t TESImageSpaceModifier_pExplosionInFace;
extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESImageSpaceModifier_GetExplosionInFace()
{
    const uint64_t value1 = TESImageSpaceModifier_pExplosionInFace;
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = TESForm_GetFormByNumericID(0x166);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESImageSpaceModifier_RTTI_Type_Descriptor), 0);
    TESImageSpaceModifier_pExplosionInFace = callResult2;
    return callResult2;
}
}   // namespace ns_TESImageSpaceModifier_GetExplosionInFace

// @f4 0x140fb6020
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(void* self);

struct Param {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle(uint32_t* self, Param* param)
{
    if (param != nullptr && (param->unk28 & 0x3FF) == 0) {
        *self = BSUntypedPointerHandle_21_5_hNull;
        return self;
    }
    BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(self);
    return self;
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle

// @f4 0x140fb6150
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert

// @f4 0x140fb61e0
namespace ns_BSTArray_InsertUninitialized_Explosion {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_Explosion(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_Explosion(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace ns_BSTArray_InsertUninitialized_Explosion

// @f4 0x140fb6240
namespace ns_BSTArray_MoveItems_Explosion {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Explosion_Manager_TransientRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace ns_BSTArray_MoveItems_Explosion

// @f4 0x140fb6270
namespace ns_BSTArray_MoveItems_Explosion_2 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Explosion_2

// @f4 0x140fb62a0
namespace ns_BSTBTreePolicy_MoveToNode_Explosion {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode_Explosion(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_Explosion

// @f4 0x140fb6330
namespace ns_BSTBTreePolicy_NewNode_Explosion {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_Explosion(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_Explosion

// @f4 0x140fb63a0
namespace ns_BSTBTreePolicy_QContainsKeyImpl_hknpBodyId {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl_hknpBodyId(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_hknpBodyId

// @f4 0x140fb6580
namespace ns_Explosion_QWeaponSource {
struct Object;

struct Member5b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x5b0];
	Member5b0_Object k5b0;
};

void BGSObjectInstance_ctor_BGSObjectInstance(unsigned __int64, void*);

unsigned __int64 Explosion_QWeaponSource(Object* apThis, unsigned __int64 auiArg1)
{
	BGSObjectInstance_ctor_BGSObjectInstance(auiArg1, &apThis->k5b0);
	return auiArg1;
}
}   // namespace ns_Explosion_QWeaponSource

// @f4 0x140fb65c0
namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_Explosion_ExplosionTarget_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveAll

// @f4 0x140fb66a0
namespace ns_BSTArray_RemoveFast_Explosion {
void BSTArray_RemoveFast_Explosion(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Explosion

// @f4 0x140fb6700
namespace ns_BSTArray_RemoveFast_Explosion_2 {
void BSTArray_RemoveFast_Explosion_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Explosion_2

// @f4 0x140fb6760
namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_Explosion_ExplosionTarget_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_Explosion_ExplosionTarget_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveHead

// @f4 0x140fb6830
namespace ns_BSTBTreePolicy_SetAtImpl_hknpBodyId_hknpBodyId {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_Explosion(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_hknpBodyId_hknpBodyId(Object* apArg1, void* apArg2, void* apArg3)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_Explosion(apArg1, value5, &tmp4, &tmp3, apArg2, apArg3, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_hknpBodyId_hknpBodyId

// @f4 0x140fb6a30
namespace ns_BSTArray_SetSize_Explosion {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_Explosion(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Explosion_Manager_TransientRefDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_Explosion(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_Explosion(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_Explosion

// @f4 0x140fb6ae0
namespace ns_BSTBTreePolicy_ShiftRight_Explosion {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight_Explosion(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_Explosion

// @f4 0x140fb6b50
namespace ns_ExplosionClosestHitCollector_addHit {
// src: reasoned layout from this function: a ray hit (its fraction at +0x20, the hit body's ID at +0x40)
struct ExplosionRayHit {
    uint8_t unk00[0x20];
    float hitFraction;  // 20
    uint8_t unk24[0x1c];
    uint32_t bodyID;    // 40
};

void* bhkUtilFunctions_GetAVObjectFromBodyID(void* world, uint32_t bodyID);  // the world's body for an ID
void* TESObjectREFR_FindReferenceFor3D(void* body);                    // the reference that owns a body

// src: RTTI (.?AVExplosionClosestHitCollector@@, a closest-hit ray collector); fields from this function
struct ExplosionClosestHitCollectorView {
    uint8_t unk00[0x40];
    float earlyOutHitFraction;  // 40
    uint32_t unk44;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* ignoredA;             // 90
    void* ignoredB;             // 98
    void* world;                // A0
};

void hknpClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit);  // the base collector's addition

// src: RTTI (slot 3 of ExplosionClosestHitCollector's vtable); the function's name is not known. Takes a closer hit
// unless it belongs to one of the two references the explosion ignores.
void ExplosionClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit)
{
    if (collector->earlyOutHitFraction > hit.hitFraction) {
        if (!collector->ignoredA) {
            hknpClosestHitCollector_addHit(collector, hit);
        } else {
            void* owner = TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions_GetAVObjectFromBodyID(collector->world, hit.bodyID));
            if (owner != collector->ignoredA && owner != collector->ignoredB) {
                hknpClosestHitCollector_addHit(collector, hit);
            }
        }
    }
}
}   // namespace ns_ExplosionClosestHitCollector_addHit

// @f4 0x142ab4c50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion

// @f4 0x142ab4c80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion

// @f4 0x142ab4c90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion

// @f4 0x142ab4ca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_2();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_2

// @f4 0x142ab4cb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_3();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_3

// @f4 0x142ab4cc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_4();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_4

// @f4 0x142ab4cd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_5();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_5

// @f4 0x142ab4ce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_6();

void init_BSResource_StreamerTraits_MaxKeyValue_Explosion_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Explosion_6

// @f4 0x142ab4cf0
namespace ns_init_DEG_15_Explosion {
extern float DEG_1_Explosion;
extern float DEG_15_Explosion;

// Derives one global setting from another at startup.
void init_DEG_15_Explosion()
{
    DEG_15_Explosion = DEG_1_Explosion * 15.0f;
}
}   // namespace ns_init_DEG_15_Explosion

// @f4 0x142ab4d10
namespace ns_init_DEG_1_Explosion {
extern float DEG_TO_RAD_Explosion;
extern float DEG_1_Explosion;

void init_DEG_1_Explosion()
{
    DEG_1_Explosion = DEG_TO_RAD_Explosion;
}
}   // namespace ns_init_DEG_1_Explosion

// @f4 0x142ab4d30
namespace ns_init_DEG_360_Explosion {
extern float DEG_1_Explosion;
extern float DEG_360_Explosion;

// Derives one global setting from another at startup.
void init_DEG_360_Explosion()
{
    DEG_360_Explosion = DEG_1_Explosion * 360.0f;
}
}   // namespace ns_init_DEG_360_Explosion

// @f4 0x142ab4d50
namespace ns_init_DEG_90_Explosion {
extern float DEG_1_Explosion;
extern float DEG_90_Explosion;

// Derives one global setting from another at startup.
void init_DEG_90_Explosion()
{
    DEG_90_Explosion = DEG_1_Explosion * 90.0f;
}
}   // namespace ns_init_DEG_90_Explosion

// @f4 0x142ab4d70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Explosion {
extern unsigned char EmptyIdentifierSC_Explosion[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Explosion()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Explosion, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Explosion

// @f4 0x142ab4d80
namespace ns_init_bhkConvert_fBS2HkScaleSC_Explosion {
extern float fHk2BSScaleSC_Explosion;
extern float fBS2HkScaleSC_Explosion;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Explosion()
{
    fBS2HkScaleSC_Explosion = 1.0f / fHk2BSScaleSC_Explosion;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Explosion

// @f4 0x142ab4e10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion {
extern float DEG_15_Explosion;
extern float fMaxAngleToConsiderForwardC_Explosion;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion()
{
    fMaxAngleToConsiderForwardC_Explosion = DEG_15_Explosion;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion

// @f4 0x142ab4e30
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion {
extern float DEG_15_Explosion;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion = DEG_15_Explosion;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion

// @f4 0x142ab4ec0
namespace ns_init_Movement_Constants_fSmallAngleS_Explosion {
extern float DEG_1_Explosion;
extern float fSmallAngleS_Explosion;

void init_Movement_Constants_fSmallAngleS_Explosion()
{
    fSmallAngleS_Explosion = DEG_1_Explosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Explosion

// @f4 0x142ab4ee0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Explosion {
extern float DEG_1_Explosion;
extern float fSmallAngleSpeedS_Explosion;

void init_Movement_Constants_fSmallAngleSpeedS_Explosion()
{
    fSmallAngleSpeedS_Explosion = DEG_1_Explosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Explosion

// @f4 0x142ab4f60
namespace ns_init_sDefaultExplosionFactory {
class IExplosionFactory;

struct ExplosionFactoryLink
{
    const void* first;
    const void* last;
};

extern bool bExplosionFactoriesInitialized_Explosion;
extern ExplosionFactoryLink pExplosionFactoriesA_Explosion;
extern IExplosionFactory sDefaultExplosionFactory;
extern "C" void atexit_sDefaultExplosionFactory();

// src: reasoned from the explosion factory storage and its exit handler
void RegisterDefaultExplosionFactory()
{
    if (!bExplosionFactoriesInitialized_Explosion)
    {
        bExplosionFactoriesInitialized_Explosion = true;
        std::memset(&pExplosionFactoriesA_Explosion, 0, sizeof pExplosionFactoriesA_Explosion);
    }
    pExplosionFactoriesA_Explosion.first = &sDefaultExplosionFactory;
    std::atexit(atexit_sDefaultExplosionFactory);
}
}   // namespace ns_init_sDefaultExplosionFactory

// @f4 0x142ab4fa0
namespace ns_init_bhkConvert_vBS2HkScaleSC_Explosion {
extern float fBS2HkScaleSC_Explosion;
extern float vBS2HkScaleSC_Explosion;
extern float vBS2HkScaleSC_m128_f32_1_Explosion;
extern float vBS2HkScaleSC_m128_f32_2_Explosion;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Explosion()
{
    vBS2HkScaleSC_Explosion = fBS2HkScaleSC_Explosion;
    vBS2HkScaleSC_m128_f32_1_Explosion = fBS2HkScaleSC_Explosion;
    vBS2HkScaleSC_m128_f32_2_Explosion = fBS2HkScaleSC_Explosion;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Explosion

// @f4 0x142ab4fd0
namespace ns_init_bhkConvert_vHk2BSScaleSC_Explosion {
extern const float fHk2BSScaleSC_Explosion;
extern float vHk2BSScaleSC_Explosion;
extern float vHk2BSScaleSC_m128_f32_1_Explosion;
extern float vHk2BSScaleSC_m128_f32_2_Explosion;

// Static initialiser: sets the three components of a vector to the same value.
void init_bhkConvert_vHk2BSScaleSC_Explosion()
{
    float value = fHk2BSScaleSC_Explosion;
    vHk2BSScaleSC_Explosion = value;
    vHk2BSScaleSC_m128_f32_1_Explosion = value;
    vHk2BSScaleSC_m128_f32_2_Explosion = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Explosion

// @f4 0x142be8560
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion

// @f4 0x142be85c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion

// @f4 0x142be85d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_2

// @f4 0x142be85e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_3

// @f4 0x142be85f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_4

// @f4 0x142be8600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_5

// @f4 0x142be8610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Explosion_6

// @f4 0x142be8620
namespace ns_atexit_fDebrisDecalTimer {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDebrisDecalTimer_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDebrisDecalTimer:Decals" (the key of the setting at fDebrisDecalTimer_2)
void DestroyINISetting_fDebrisDecalTimer_Decals()
{
	fDebrisDecalTimer_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDebrisDecalTimer_2));
	Setting_dtor(&fDebrisDecalTimer_2);
}
}   // namespace ns_atexit_fDebrisDecalTimer

// @f4 0x142be8660
namespace ns_atexit_fMaxLinearSpeedAfterExplosion {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxLinearSpeedAfterExplosion_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxLinearSpeedAfterExplosion:Explosion" (the key of the setting at fMaxLinearSpeedAfterExplosion_2)
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion()
{
	fMaxLinearSpeedAfterExplosion_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxLinearSpeedAfterExplosion_2));
	Setting_dtor(&fMaxLinearSpeedAfterExplosion_2);
}
}   // namespace ns_atexit_fMaxLinearSpeedAfterExplosion

// @f4 0x142be86e0
namespace ns_atexit_sDefaultExplosionFactory {
class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}
};

// Keeps the factory that makes the explosions.
class ExplosionManager
{
public:
    ExplosionManager() { memset(this, 0, sizeof(*this)); }
    void SetFactory(IExplosionFactory* factory) { pFactory = factory; }

    IExplosionFactory* pFactory;
    IExplosionFactory* pDefault;
};
extern bool bExplosionFactoriesInitialized_Explosion;          // set once the manager exists
extern ExplosionManager pExplosionFactoriesA_Explosion;

inline ExplosionManager& GetExplosionManager()
{
    if (!bExplosionFactoriesInitialized_Explosion)
    {
        bExplosionFactoriesInitialized_Explosion = true;
        new (&pExplosionFactoriesA_Explosion) ExplosionManager;
    }
    return pExplosionFactoriesA_Explosion;
}

class DefaultExplosionFactory : public IExplosionFactory
{
public:
    virtual ~DefaultExplosionFactory() { GetExplosionManager().SetFactory(0); }
};
extern DefaultExplosionFactory sDefaultExplosionFactory;

// Exit-time destructor of the default explosion factory: takes it out of the manager.
void atexit_sDefaultExplosionFactory()
{
    sDefaultExplosionFactory.DefaultExplosionFactory::~DefaultExplosionFactory();
}
}   // namespace ns_atexit_sDefaultExplosionFactory
