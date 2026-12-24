// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <atomic>
#include <math.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include <new>
#include "MemoryManager.h"

// @f4 0x140fc9120
namespace ns_Projectile_Manager_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
void BSTArray_dtor_Projectile_2(void*) throw();
void BSTEventSource_ProjectileBeginUpdateEvent_dtor(void*) throw();
void BSClonePools_dtor(void*) throw();
void Projectile_FreeCachedCollisionShapes() throw();

extern void* BSTSingletonSDMBase_pinstanceS_51;
extern void* BSTSingletonSDMBase_pinstanceS_42;

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Part {
    unsigned char data[0x18];
    ~Part() throw() { BSTArray_dtor_Projectile_2(this); }
};

struct Tail {
    unsigned char data[0x10];
    ~Tail() throw() { BSTEventSource_ProjectileBeginUpdateEvent_dtor(this); }
};

struct Owner {
    unsigned char pad[8];
    Part a;               // 0x08
    Part b;               // 0x20
    Part c;               // 0x38
    unsigned char pad50[8];
    StoredArray array;    // 0x58
    Tail tail;            // 0x70

    void Projectile_Manager_dtor();
};

void Owner::Projectile_Manager_dtor()
{
    if (BSTSingletonSDMBase_pinstanceS_51) {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_51);
        BSTSingletonSDMBase_pinstanceS_51 = 0;
    }
    Projectile_FreeCachedCollisionShapes();
    tail.~Tail();
    array.~StoredArray();
    c.~Part();
    b.~Part();
    a.~Part();
    BSTSingletonSDMBase_pinstanceS_42 = 0;
}
}   // namespace ns_Projectile_Manager_dtor

// @f4 0x140fc91c0
namespace ns_Projectile_Manager_IsProjectileCellAttached {
struct Object;
struct Type1_0;
struct Type2_b8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xb8];
	Type2_b8* pb8;
};

struct Type2_b8
{
	char pad00[0x44];
	unsigned char u44;
};

unsigned char Projectile_Manager_IsProjectileCellAttached(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	Type2_b8* v1 = v0->pb8;
	if (v1)
	{
	if (v1->u44 == 8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Projectile_Manager_IsProjectileCellAttached

// @f4 0x140fc92f0
namespace ns_Projectile_Manager_Update_float {
struct Params { float value; float extra; void* p1; void* p2; };
void Projectile_Manager_Update_RunAnimationsParams(void*, Params*);
void Projectile_Manager_Update_float(void* self, float value) {
    Params p;
    p.value = value;
    p.extra = 0.0f;
    p.p1 = 0;
    p.p2 = 0;
    Projectile_Manager_Update_RunAnimationsParams(self, &p);
}
}   // namespace ns_Projectile_Manager_Update_float

// @f4 0x140fc9700
namespace ns_Projectile_Manager_AddWobbleControl {
struct Object {
    char pad00[0x58];
    char member[1];  // 58
};
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile(void* member, void* argument);

// Calls BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile on the member at +0x58 when an argument is given.
void Projectile_Manager_AddWobbleControl(Object* object, void* argument)
{
    if (argument) {
        BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile(object->member, argument);
    }
}
}   // namespace ns_Projectile_Manager_AddWobbleControl

// @f4 0x140fc9720
namespace ns_Projectile_Manager_RegisterForProjectileCreated {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink(void*);

void Projectile_Manager_RegisterForProjectileCreated(Object* apArg1)
{
    BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink(&apArg1->m70);
}
}   // namespace ns_Projectile_Manager_RegisterForProjectileCreated

// @f4 0x140fc9730
namespace ns_Projectile_Manager_UnregisterForProjectileCreated {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(void*);

void Projectile_Manager_UnregisterForProjectileCreated(Object* apArg1)
{
    BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(&apArg1->m70);
}
}   // namespace ns_Projectile_Manager_UnregisterForProjectileCreated

// @f4 0x140fc98a0
namespace ns_Projectile_Manager_DeleteProjectile {
struct Mgr;
struct Tmp { void* p; };

struct Obj
{
    char pad00[0x14];
    uint32_t id;            // 0x14
    char pad18[0xb8 - 0x18];
    void* child;            // 0xb8
};

extern Mgr* BSTSingletonSDMBase_pinstanceS_17;
extern void* TaskQueueInterface_pInstance;

bool TESDataHandler_IsFormIDCreated(Mgr* mgr, uint32_t id);
bool TESObjectREFR_GetRefPersists(Obj* obj);
void TESObjectCELL_RemoveReference_TESObjectREFR(void* child, Obj* obj);
void TaskQueueInterface_QueueSet3DNull(void* mgr, Obj* obj);
void* TESObjectREFR_GetHandle(Obj* obj, Tmp* tmp);
void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* p);

void Projectile_Manager_DeleteProjectile(void* unused, Obj* obj)
{
    if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, obj->id) && !TESObjectREFR_GetRefPersists(obj))
    {
        if (obj->child)
            TESObjectCELL_RemoveReference_TESObjectREFR(obj->child, obj);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, obj);
        Tmp tmp;
        DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TESObjectREFR_GetHandle(obj, &tmp));
    }
}
}   // namespace ns_Projectile_Manager_DeleteProjectile

// @f4 0x140fc9910
namespace ns_Projectile_KillAllFunctor_operator_call {
void Projectile_Kill(void* ptr);

int32_t Projectile_KillAllFunctor_operator_call(void* unused, const void** value)
{
    if (*value != nullptr)
        Projectile_Kill(const_cast<void*>(*value));
    return 1;
}
}   // namespace ns_Projectile_KillAllFunctor_operator_call

// @f4 0x140fc9940
namespace ns_operator_eq_Projectile {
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
void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_Projectile(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_Projectile

// @f4 0x140fca200
namespace ns_Projectile_IsMissileProjectile {
class BarrierProjectile;

bool Projectile_IsMissileProjectile(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsMissileProjectile

// @f4 0x140fca210
namespace ns_Projectile_IsGrenadeProjectile {
class ArrowProjectile;

bool Projectile_IsGrenadeProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsGrenadeProjectile

// @f4 0x140fca220
namespace ns_Projectile_IsFlameProjectile {
class ArrowProjectile;

bool Projectile_IsFlameProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsFlameProjectile

// @f4 0x140fca230
namespace ns_Projectile_IsBeamProjectile {
class ArrowProjectile;

bool Projectile_IsBeamProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsBeamProjectile

// @f4 0x140fca240
namespace ns_Projectile_IsFogProjectile {
class ArrowProjectile;

bool Projectile_IsFogProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsFogProjectile

// @f4 0x140fca250
namespace ns_Projectile_IsBarrierProjectile {
class ArrowProjectile;

bool Projectile_IsBarrierProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsBarrierProjectile

// @f4 0x140fcb600
namespace ns_Projectile_Kill {
struct Node { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };
struct Inner { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };

void BSSoundHandle_ClearFollowedObject(void* p);
bool TESObjectREFR_HasAddonFlags(Node* n);
void TESObjectREFR_RemoveMasterParticleAddonNodes(Node* n);
bool TESDataHandler_IsFormIDCreated(void* mgr, uint32_t id);
extern void* BSTSingletonSDMBase_pinstanceS_17;

struct Obj
{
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
    virtual void Func140(bool b);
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
    virtual Inner* Get460();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V580();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void Fin660();
    char pad[0x14 - 8];
    uint32_t id;
    char pad18[0x1b0 - 0x18];
    char sub[0xb0];
    uint64_t flags;
};

void Projectile_Kill(Obj* self)
{
    bool b = (self->flags >> 25) & 1;
    if (!b)
    {
        BSSoundHandle_ClearFollowedObject(self->sub);
        Inner* inner = self->Get460();
        if (inner)
        {
            Node* n = inner->Get20();
            if (n && TESObjectREFR_HasAddonFlags(n))
                TESObjectREFR_RemoveMasterParticleAddonNodes(n);
        }
        self->Func140(true);
        if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, self->id))
            self->V580();
        self->flags |= 0x2000000;
        self->Fin660();
    }
}
}   // namespace ns_Projectile_Kill

// @f4 0x140fcb6c0
namespace ns_Projectile_OnKill {
class ArrowProjectile;

// src: RTTI (slot 204 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnKill(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_OnKill

// @f4 0x140fcbe90
namespace ns_Projectile_MoveHavok {
class ArrowProjectile;

// src: RTTI (slot 171 of ArrowProjectile's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_MoveHavok(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_MoveHavok

// @f4 0x140fcbea0
namespace ns_Projectile_DetachHavok {
struct Object;
class Type1_170;

struct Object
{
	char pad00[0x170];
	Type1_170* p170;
	unsigned __int64 u178;
};

class Type1_170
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
};

void Projectile_DropRef();
void TESObjectREFR_DetachHavok(Object*, unsigned __int64);

void Projectile_DetachHavok(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->p170)
	{
	if (apThis->u178)
	{
	Projectile_DropRef();
	}
	}
	Type1_170* v0 = apThis->p170;
	if (v0)
	{
	v0->V47();
	}
	TESObjectREFR_DetachHavok(apThis, auiArg1);
}
}   // namespace ns_Projectile_DetachHavok

// @f4 0x140fcc100
namespace ns_Projectile_IsProjectile_Projectile {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile_Projectile(ArrowProjectile* self)
{
    return self;
}
}   // namespace ns_Projectile_IsProjectile_Projectile

// @f4 0x140fcc110
namespace ns_Projectile_IsProjectile_Projectile_2 {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile_Projectile_2(ArrowProjectile* self)
{
    return self;
}
}   // namespace ns_Projectile_IsProjectile_Projectile_2

// @f4 0x140fcc120
namespace ns_Projectile_OnAddCellPerformQueueReference {
class ArrowProjectile;

bool Projectile_OnAddCellPerformQueueReference(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_OnAddCellPerformQueueReference

// @f4 0x140fcc130
namespace ns_Projectile_GetAllowPromoteToPersistent {
class ArrowProjectile;

bool Projectile_GetAllowPromoteToPersistent(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_GetAllowPromoteToPersistent

// @f4 0x140fcc140
namespace ns_Projectile_HasKeyword {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(uint32_t value, void* pointer);
};

struct Node
{
    uint8_t unknown000[0x80];
    Interface unknown080;
};

struct Object
{
    uint8_t unknown000[0x178];
    Node* unknown178;
};

bool Projectile_HasKeyword(Object* object, uint32_t value)
{
    Node* node = object->unknown178;
    if (node != NULL && node->unknown080.unknown008(value, NULL))
        return true;
    return false;
}
}   // namespace ns_Projectile_HasKeyword

// @f4 0x140fcc180
namespace ns_Projectile_GetTESModel {
struct Object;
class Type1_178;

struct Object
{
	char pad00[0x178];
	Type1_178* p178;
};

class Type1_178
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
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
};

void TESObjectREFR_GetTESModel(Object*);

void Projectile_GetTESModel(Object* apThis)
{
	Type1_178* v0 = apThis->p178;
	if (v0)
	{
	v0->V144();
	return;
	}
	TESObjectREFR_GetTESModel(apThis);
}
}   // namespace ns_Projectile_GetTESModel

// @f4 0x140fcc1b0
namespace ns_Projectile_HavokDetached {
__int64 TESObjectCELL_GetbhkWorld(__int64);
unsigned char bhkWorld_IsBodyAdded(__int64, int);
__int64 bhkNPCollisionObject_GetBody(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);

unsigned char Projectile_HavokDetached(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value = *(__int64*)((char*)obj + 0x170);
    if (value != 0) {
        if (*(__int64*)((char*)obj + 0xb8) != 0) {
            bhkNPCollisionObject_GetBodyId(value, (__int64)&value2);
            if ((int)value2 != 2147483647) {
                value3 = bhkNPCollisionObject_GetBody(*(__int64*)((char*)obj + 0x170));
            } else {
                value3 = 0;
            }
            value4 = TESObjectCELL_GetbhkWorld(*(__int64*)((char*)obj + 0xb8));
            value5 = value4;
            if (value3 != 0) {
                if (value4 != 0) {
                    value4 = bhkWorld_IsBodyAdded(value5, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(*(__int64*)((char*)obj + 0x170), (__int64)&value6));
                    if ((unsigned char)value4 == 0) goto done;
                }
                return 0;
            }
            done:
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_Projectile_HavokDetached

// @f4 0x140fcc270
namespace ns_Projectile_Process3D {
class BarrierProjectile;

// src: RTTI (slot 205 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Process3D(BarrierProjectile* object)
{
}
}   // namespace ns_Projectile_Process3D

// @f4 0x140fcc280
namespace ns_Projectile_PostLoad3D {
class NiPoint4
{
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o)
    {
        x = o.x; y = o.y; z = o.z; w = o.w;
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    __declspec(noalias) void FromEulerAnglesZXY(float fZ, float fX, float fY);
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3  m_Translate;
    float     m_fScale;
};

class NiAVObject
{
public:
    uint8_t     pad00[0x30];
    NiTransform m_kLocal;
};

class BGSExplosion;
class TESBoundObject
{
public:
    uint8_t       pad00[0xe8];
    BGSExplosion* pExplosion;
};

struct OBJ_REFR
{
    NiPoint3        Angle;
    uint32_t        pad0C;
    NiPoint3        Location;
    uint32_t        pad1C;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Vf141();
    virtual void Vf142();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146();
    virtual void Vf147();
    virtual void Vf148();
    virtual void Vf149();
    virtual void Vf150();
    virtual void Vf151();
    virtual void Vf152();
    virtual void Vf153();
    virtual void Vf154();
    virtual void Vf155();
    virtual void Vf156();
    virtual void Vf157();
    virtual void Vf158();
    virtual void Vf159();
    virtual void Vf160();
    virtual void Vf161();
    virtual void Vf162();
    virtual void Vf163();
    virtual void Vf164();
    virtual void Vf165();
    virtual void Vf166();
    virtual void Vf167();
    virtual void Vf168();
    virtual void Vf169();
    virtual void Vf170();
    virtual void Vf171();
    virtual void Vf172();
    virtual void Vf173();
    virtual void Vf174();
    virtual void Vf175();
    virtual void Vf176();
    virtual void Vf177();
    virtual void Vf178();
    virtual void Vf179();
    virtual void Vf180();
    virtual void Vf181();
    virtual void Vf182();
    virtual void Vf183();
    virtual void Vf184();
    virtual void Vf185();
    virtual void Vf186();
    virtual void Vf187();
    virtual void Vf188();
    virtual void Vf189();
    virtual void Vf190();
    virtual void Vf191();
    virtual void Vf192();
    virtual void Vf193();
    virtual void Vf194();
    virtual void Vf195();
    virtual void Vf196();
    virtual void Vf197();
    virtual void Vf198();
    virtual void Vf199();
    virtual void Vf200();
    virtual void Vf201();
    virtual void Vf202();
    virtual void Vf203();
    virtual void Vf204();
    virtual void Vf205();
    virtual void Vf206();
    virtual void Vf207();
    virtual void Vf208();
    virtual void Vf209();
    virtual void Vf210();
    virtual void Vf211();
    virtual void Vf212();
    virtual void Vf213();
    virtual void Vf214();
    virtual void Vf215();
    virtual bool IsExplosionUpdatable() const;   // 0x6c0

    uint8_t  pad08[0xc0 - 8];
    OBJ_REFR data;
};

class Projectile : public TESObjectREFR
{
public:
    void PostLoad3D(NiAVObject* ap3D);

    uint8_t       padE8[0x1c0 - 0xe8];
    BGSExplosion* pExplosion;
};

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

// src: PC_PDB_2019 0x140fcc280
void Projectile::PostLoad3D(NiAVObject* ap3D)
{
    if (IsExplosionUpdatable())
        pExplosion = data.pObjectReference->pExplosion;
    NiAVObject* p3D = ap3D ? ap3D : Get3D();
    if (!p3D)
        return;
    p3D->m_kLocal.m_Translate = data.Location;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    p3D->m_kLocal.m_Rotate = kRotate;
}
}   // namespace ns_Projectile_PostLoad3D

// @f4 0x140fcd330
namespace ns_Projectile_UpdateInstant {
struct Vtable {
    void* pad0[219];
    void (*unk6d8)(void* self);
};

struct Object {
    Vtable* vtable;
    uint8_t pad1[0x258];
    uint8_t flag;
};

void Projectile_UpdateInstant(Object* self) {
    if (self->flag & 1)
        self->vtable->unk6d8(self);
}
}   // namespace ns_Projectile_UpdateInstant

// @f4 0x140fcd4a0
namespace ns_Projectile_Update3D {
class NiCamera;

// Gamebryo's update parameters.  src: PC_PDB_2019 (class key); field names from the modding community
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                          // 0x00
    NiCamera* pCamera;                    // 0x08
    unsigned int uiFlags;                 // 0x10
    unsigned int uiRenderObjects;         // 0x14
    unsigned int uiFadeNodeDepth;         // 0x18
};

// src: PC_PDB_2019 (class key); only what this function needs
class NiAVObject {
public:
    void Update(NiUpdateData& arData);                                                    // 0x141ba3be0
    void UpdateSelected(NiUpdateData& arData);                                            // 0x141ba3c40
};

NiCamera* Main_WorldRootCamera();                                                                // Main::MenuRootCamera

namespace CELLJobs {
    // src: PC_PDB_2019 (class key); only what this function needs
    struct AnimatedRefJobData {
        char acUnknown[0x10];
        unsigned int uiUpdateFlags;       // 0x10
        bool bSelectedOnly;               // 0x14 (reasoned)
    };
}

extern float fCellAppTime_2;       // the current update time

// src: RTTI; the slots after TESForm's are placeholders up to Get3D (slot 140, +0x460)
class Projectile : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
};

// src: PC_PDB_2019 0x140fcd4a0
void Projectile::Update3D(CELLJobs::AnimatedRefJobData& arData)
{
    NiAVObject* p3D = Get3D();
    if (p3D) {
        if (arData.bSelectedOnly) {
            NiUpdateData updatedata(fCellAppTime_2, 0x203);
            p3D->UpdateSelected(updatedata);
            arData.uiUpdateFlags = updatedata.uiFlags & 0x30000;
        } else {
            NiUpdateData updatedata(fCellAppTime_2, 0x201);
            updatedata.pCamera = Main_WorldRootCamera();
            p3D->Update(updatedata);
        }
    }
}
}   // namespace ns_Projectile_Update3D

// @f4 0x140fcd540
namespace ns_Projectile_Reset {
struct Obj { uint8_t unknown0[0x230]; uint32_t f230; uint8_t unknown234[0x2c]; uint64_t f260; };
// Clears the flag bits and resets the limit field.
void Projectile_Reset(Obj* self)
{
    self->f260 &= 0xfffffffffdfffdffULL;
    self->f230 = 0x7f7fffff;
}
}   // namespace ns_Projectile_Reset

// @f4 0x140fcd560
namespace ns_Projectile_IsMine {
class ArrowProjectile;

bool Projectile_IsMine(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsMine

// @f4 0x140fcd570
namespace ns_Projectile_Load {
void TESObjectREFR_Load_TESFile();

void Projectile_Load(void)
{
    TESObjectREFR_Load_TESFile();
    return;
}
}   // namespace ns_Projectile_Load

// @f4 0x140fcdf10
namespace ns_Projectile_InitLoadGame {
struct Object;
struct Type1_f0;

struct Object
{
	char pad00[0xf0];
	Type1_f0* pf0;
	char padf8[0xd0];
	unsigned __int64 u1c8;
	char pad1d0[0x8];
	unsigned __int64 u1d8;
};

struct Type1_f0
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned __int64 TESObjectREFR_InitLoadGame(Object*);
unsigned __int64 MagicItem_GetAVEffect(unsigned __int64);

void Projectile_InitLoadGame(Object* apThis)
{
	Type1_f0* v0 = apThis->pf0;
	if (v0)
	{
	v0->u20 = v0->u20 & 0xfffe;
	}
	unsigned __int64 r0 = TESObjectREFR_InitLoadGame(apThis);
	unsigned __int64 v1 = apThis->u1c8;
	if (v1)
	{
	unsigned __int64 r1 = MagicItem_GetAVEffect(v1);
	unsigned __int64 v2 = r1;
	apThis->u1d8 = v2;
	return;
	}
	unsigned __int64 v3 = r0;
	apThis->u1d8 = 0;
}
}   // namespace ns_Projectile_InitLoadGame

// @f4 0x140fcdf70
namespace ns_Projectile_FinishLoadGame {
struct Entry { char pad[0x60]; };
struct Manager;

class Projectile;
void TESObjectREFR_FinishLoadGame(Projectile* self, void* arg);
void Projectile_ImpactData_FinishLoadGame(Entry* entry, void* arg);
bool Projectile_Manager_ContainsProjectile(Manager* mgr, Projectile* p);
void Projectile_Manager_Add(Manager* mgr, Projectile* p);
extern Manager* BSTSingletonSDMBase_pinstanceS_42;

class Projectile
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void FinishLoadGame(void* arg);
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* Slot140();

    char pad08[0x110 - 0x08];
    Entry* entries;   // 0x110
    char pad118[8];
    uint32_t count;             // 0x120
    char pad124[0x260 - 0x124];
    uint64_t flags;             // 0x260
    Entry* begin() const { return count == 0 ? 0 : entries; }
    Entry* end() const { return count == 0 ? 0 : entries + count; }
    bool IsBit16() const { return (flags >> 16) & 1; }
};

void Projectile::FinishLoadGame(void* arg)
{
    TESObjectREFR_FinishLoadGame(this, arg);
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
        Projectile_ImpactData_FinishLoadGame(it, arg);
    if (!Slot140())
        flags &= ~0x100ull;
    if (!IsBit16()) {
        Manager* mgr = BSTSingletonSDMBase_pinstanceS_42;
        if (!Projectile_Manager_ContainsProjectile(mgr, this))
            Projectile_Manager_Add(mgr, this);
    }
}
}   // namespace ns_Projectile_FinishLoadGame

// @f4 0x140fce280
namespace ns_Projectile_GetProjectileBase {
// Projectile_GetProjectileBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetProjectileBase(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace ns_Projectile_GetProjectileBase

// @f4 0x140fce5e0
namespace ns_Projectile_GetTotalDamage {
class TESDamageType;

struct DamageTypeEntry {
    TESDamageType* type;
    uint32_t amount;
    uint32_t unk0c;
};

template <class T>
class BSTArray_140fce5e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct Iterator {
        T* ptr;
        Iterator(T* p) : ptr(p) {}
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };
    Iterator begin() const { T* p = 0; if (size) p = (T*)data; return Iterator(p); }
    Iterator end() const { T* p = 0; if (size) p = (T*)data + size; return Iterator(p); }
};

struct TBO_InstanceData {
    uint64_t unk00[22];
    BSTArray_140fce5e0<DamageTypeEntry>* pDamageTypes;
};

class TESObjectWEAP {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual TBO_InstanceData* GetBaseInstanceData() const;
};

struct WeaponSource_140fce5e0 {
    TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;
};

class Projectile {
public:
    uint64_t unk00[67];
    float fPower;
    uint32_t unk21c;
    uint64_t unk220;
    float fDamage;
    uint32_t unk22c;
    uint64_t unk230;
    WeaponSource_140fce5e0 WeaponSource;

    float GetTotalDamage() const;
};

// src: PC_PDB_2019 0x140fce5e0
float Projectile::GetTotalDamage() const
{
    TBO_InstanceData* instanceData = WeaponSource.instanceData;
    float total = fDamage;
    if (!instanceData) {
        TESObjectWEAP* weapon = WeaponSource.weapon;
        if (weapon) {
            instanceData = weapon->GetBaseInstanceData();
        }
    }
    if (instanceData) {
        BSTArray_140fce5e0<DamageTypeEntry>* damageTypes = instanceData->pDamageTypes;
        if (damageTypes) {
            BSTArray_140fce5e0<DamageTypeEntry>::Iterator it = damageTypes->begin();
            BSTArray_140fce5e0<DamageTypeEntry>::Iterator end = damageTypes->end();
            for (; it != end; ++it) {
                total += (float)it->amount;
            }
        }
    }
    return total * fPower;
}
}   // namespace ns_Projectile_GetTotalDamage

// @f4 0x140fce7d0
namespace ns_Projectile_GetSpeed {
struct ScaleSource
{
    uint8_t unk00[0xc8];
    float scale;
};

struct ScaledObject
{
    void** vtable;
    uint8_t unk08[0xe0 - 0x08];
    ScaleSource* source;
    uint8_t unkE8[0x21c - 0xe8];
    float multiplier;
};

float Projectile_GetSpeed(ScaledObject* object)
{
    float sourceScale = object->source->scale;
    typedef float (*GetBaseScaleFn)(ScaledObject*);
    float baseScale = ((GetBaseScaleFn)object->vtable[0x6a0 / sizeof(void*)])(object);
    return baseScale * sourceScale * object->multiplier;
}
}   // namespace ns_Projectile_GetSpeed

// @f4 0x140fce820
namespace ns_Projectile_GetPowerSpeedMult {
// The speed multiplier a projectile's power gives: a spell's projectile always flies at full speed (1.0), any other
// takes its power.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class MagicItem;

// Private stand-in until include/ has the type; fields after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float GetPowerSpeedMult() const;

    unsigned char unknown008[0x1C0];
    MagicItem* spell;
    unsigned char unknown1D0[0x48];
    float power;
};

float Projectile::GetPowerSpeedMult() const
{
    if (spell)
        return 1.0f;
    return power;
}
}   // namespace ns_Projectile_GetPowerSpeedMult

// @f4 0x140fce850
namespace ns_Projectile_GetWeaponSpeedMult {
extern "C" float real_3f800000;

// src: reasoned - getter for a global float
float Projectile_GetWeaponSpeedMult()
{
    return real_3f800000;
}
}   // namespace ns_Projectile_GetWeaponSpeedMult

// @f4 0x140fce860
namespace ns_Projectile_SetCollisionController {
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;

    void* unk168;
    void* next;
};


extern "C" void Projectile_SetCollisionController(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject**)((uint8_t*)self + 0x170);

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}
}   // namespace ns_Projectile_SetCollisionController

// @f4 0x140fce8a0
namespace ns_Projectile_QCollisionController {
// Projectile_QCollisionController: qword field getter at far offset 0x170.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_QCollisionController(void* self) { return *(long long*)((char*)self + 0x170); }
}   // namespace ns_Projectile_QCollisionController

// @f4 0x140fce8b0
namespace ns_Projectile_SetActorCause {
// Sets the projectile's actor cause: takes a reference to the new cause, stores it and releases the old one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActorCause); the reference count is named in our own words
class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();   // releases a reference

    unsigned char unknown000[0x14];
    long refCount;   // 014
};

// src: RTTI (Projectile); actorCause after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();
    void SetActorCause(ActorCause* cause);   // Projectile's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)

    unsigned char unknown008[0x198];
    ActorCause* actorCause;   // 1A0
};

void Projectile::SetActorCause(ActorCause* cause)
{
    ActorCause* previous = actorCause;
    if (previous != cause)
    {
        if (cause)
            cause->IncRefCount();
        actorCause = cause;
        if (previous)
            previous->DecRefCount();
    }
}
}   // namespace ns_Projectile_SetActorCause

// @f4 0x140fce8e0
namespace ns_Projectile_GetActorCause {
// Projectile_GetActorCause: qword field getter at far offset 0x1a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetActorCause(void* self) { return *(long long*)((char*)self + 0x1a0); }
}   // namespace ns_Projectile_GetActorCause

// @f4 0x140fce8f0
namespace ns_Projectile_GetImpactData_TESObjectREFR {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

class bhkNPCollisionObject;
class BGSMaterialType;
class NiNode;

// src: Gamebryo (NiPointer; only its layout is needed here)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes; GetHandle)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();

    char cReferenceData[0x110];
};

// src: PC_PDB_2019 (Projectile, 624 bytes: ImpactsA at 0x110; Projectile::ImpactData, 96 bytes)
class Projectile : public TESObjectREFR
{
public:
    struct ImpactData
    {
        NiPoint3 kLocation;                       // 0x00
        NiPoint3 kNormal;                         // 0x0c
        uint64_t hImpactDecalQuery;               // 0x18 bhkCollisionQueryResultHandle
        ObjectRefHandle hCollidee;                // 0x20
        NiPointer<bhkNPCollisionObject> spColObj; // 0x28
        BGSMaterialType* pMaterialType;           // 0x30
        int eDamageLimb;                          // 0x38 BGSBodyPartDefs::LIMB_ENUM
        int eCollisionLayer;                      // 0x3c COL_LAYER
        NiPointer<NiNode> spClosestBone;          // 0x40
        int eResultOverride;                      // 0x48 ImpactResult
        float fDecalSize;                         // 0x4c
        unsigned int iCollisionShapeKey;          // 0x50
        char cImpactData[0x60 - 0x54];
    };

    ImpactData* GetImpactData(TESObjectREFR* apRef);

    BSTArray<ImpactData> ImpactsA;   // 0x110
};

// The impact recorded against a reference (the one this projectile hit), or null.
// src: PC_PDB_2019 0x140fce8f0
Projectile::ImpactData* Projectile::GetImpactData(TESObjectREFR* apRef)
{
    const ObjectRefHandle hRef = apRef ? ObjectRefHandle(apRef->GetHandle()) : BSUntypedPointerHandle_21_5_hNull;
    const BSTArray<ImpactData>& rImpacts = ImpactsA;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < rImpacts.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (rImpacts[i].hCollidee == hRef)
            uiIndex = i;
    }
    return uiIndex != (uint32_t)-1 ? &ImpactsA[uiIndex] : 0;
}
}   // namespace ns_Projectile_GetImpactData_TESObjectREFR

// @f4 0x140fce990
namespace ns_Projectile_GetStopMainSoundAfterImpact {
class BarrierProjectile;

bool Projectile_GetStopMainSoundAfterImpact(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_GetStopMainSoundAfterImpact

// @f4 0x140fce9a0
namespace ns_Projectile_AttachLight {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject;
class BSLight;
template <class T> class NiPointer;

class NiLight
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0xd0];
    TESObjectLIGH* pLight;          // 0xd0
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();    // 0x460

    bool IsDeleted() const { return (flags >> 5) & 1; }

    char pad08[8];
    uint32_t flags;                 // 0x10
};

class Projectile : public TESObjectREFR
{
public:
    void AttachLight();

    char pad18[0xe0 - 0x18];
    TESBoundObject* pBaseObject;    // 0xe0
    char padE8[0x198 - 0xe8];
    NiLight* spLight;               // 0x198
};

// src: PC_PDB_2019 0x140fce9a0
void Projectile::AttachLight()
{
    if (Get3D())
    {
        TESObjectLIGH* light = pBaseObject->pLight;
        if (light && !IsDeleted())
        {
            NiLight* newLight = light->GenDynamic(this, Get3D(), true, false, false, 0, 0.0f, false);
            NiLight* old = spLight;
            if (old != newLight)
            {
                if (newLight)
                    _InterlockedIncrement(&newLight->refCount);
                spLight = newLight;
                if (old && AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
}
}   // namespace ns_Projectile_AttachLight

// @f4 0x140fceab0
namespace ns_Projectile_DetachLight {
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void Projectile_DetachLight(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight_NiLight(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_46*>(value4)->Invoke();
    return;
}
}   // namespace ns_Projectile_DetachLight

// @f4 0x140fceb10
namespace ns_Projectile_TurnOffTracer {
// Stand-in for the flag-bearing object with virtual dispatch at slot 0x668.
class FlagOwner {
public:
    virtual void vm000();
    virtual void vm001();
    virtual void vm002();
    virtual void vm003();
    virtual void vm004();
    virtual void vm005();
    virtual void vm006();
    virtual void vm007();
    virtual void vm008();
    virtual void vm009();
    virtual void vm010();
    virtual void vm011();
    virtual void vm012();
    virtual void vm013();
    virtual void vm014();
    virtual void vm015();
    virtual void vm016();
    virtual void vm017();
    virtual void vm018();
    virtual void vm019();
    virtual void vm020();
    virtual void vm021();
    virtual void vm022();
    virtual void vm023();
    virtual void vm024();
    virtual void vm025();
    virtual void vm026();
    virtual void vm027();
    virtual void vm028();
    virtual void vm029();
    virtual void vm030();
    virtual void vm031();
    virtual void vm032();
    virtual void vm033();
    virtual void vm034();
    virtual void vm035();
    virtual void vm036();
    virtual void vm037();
    virtual void vm038();
    virtual void vm039();
    virtual void vm040();
    virtual void vm041();
    virtual void vm042();
    virtual void vm043();
    virtual void vm044();
    virtual void vm045();
    virtual void vm046();
    virtual void vm047();
    virtual void vm048();
    virtual void vm049();
    virtual void vm050();
    virtual void vm051();
    virtual void vm052();
    virtual void vm053();
    virtual void vm054();
    virtual void vm055();
    virtual void vm056();
    virtual void vm057();
    virtual void vm058();
    virtual void vm059();
    virtual void vm060();
    virtual void vm061();
    virtual void vm062();
    virtual void vm063();
    virtual void vm064();
    virtual void vm065();
    virtual void vm066();
    virtual void vm067();
    virtual void vm068();
    virtual void vm069();
    virtual void vm070();
    virtual void vm071();
    virtual void vm072();
    virtual void vm073();
    virtual void vm074();
    virtual void vm075();
    virtual void vm076();
    virtual void vm077();
    virtual void vm078();
    virtual void vm079();
    virtual void vm080();
    virtual void vm081();
    virtual void vm082();
    virtual void vm083();
    virtual void vm084();
    virtual void vm085();
    virtual void vm086();
    virtual void vm087();
    virtual void vm088();
    virtual void vm089();
    virtual void vm090();
    virtual void vm091();
    virtual void vm092();
    virtual void vm093();
    virtual void vm094();
    virtual void vm095();
    virtual void vm096();
    virtual void vm097();
    virtual void vm098();
    virtual void vm099();
    virtual void vm100();
    virtual void vm101();
    virtual void vm102();
    virtual void vm103();
    virtual void vm104();
    virtual void vm105();
    virtual void vm106();
    virtual void vm107();
    virtual void vm108();
    virtual void vm109();
    virtual void vm110();
    virtual void vm111();
    virtual void vm112();
    virtual void vm113();
    virtual void vm114();
    virtual void vm115();
    virtual void vm116();
    virtual void vm117();
    virtual void vm118();
    virtual void vm119();
    virtual void vm120();
    virtual void vm121();
    virtual void vm122();
    virtual void vm123();
    virtual void vm124();
    virtual void vm125();
    virtual void vm126();
    virtual void vm127();
    virtual void vm128();
    virtual void vm129();
    virtual void vm130();
    virtual void vm131();
    virtual void vm132();
    virtual void vm133();
    virtual void vm134();
    virtual void vm135();
    virtual void vm136();
    virtual void vm137();
    virtual void vm138();
    virtual void vm139();
    virtual void vm140();
    virtual void vm141();
    virtual void vm142();
    virtual void vm143();
    virtual void vm144();
    virtual void vm145();
    virtual void vm146();
    virtual void vm147();
    virtual void vm148();
    virtual void vm149();
    virtual void vm150();
    virtual void vm151();
    virtual void vm152();
    virtual void vm153();
    virtual void vm154();
    virtual void vm155();
    virtual void vm156();
    virtual void vm157();
    virtual void vm158();
    virtual void vm159();
    virtual void vm160();
    virtual void vm161();
    virtual void vm162();
    virtual void vm163();
    virtual void vm164();
    virtual void vm165();
    virtual void vm166();
    virtual void vm167();
    virtual void vm168();
    virtual void vm169();
    virtual void vm170();
    virtual void vm171();
    virtual void vm172();
    virtual void vm173();
    virtual void vm174();
    virtual void vm175();
    virtual void vm176();
    virtual void vm177();
    virtual void vm178();
    virtual void vm179();
    virtual void vm180();
    virtual void vm181();
    virtual void vm182();
    virtual void vm183();
    virtual void vm184();
    virtual void vm185();
    virtual void vm186();
    virtual void vm187();
    virtual void vm188();
    virtual void vm189();
    virtual void vm190();
    virtual void vm191();
    virtual void vm192();
    virtual void vm193();
    virtual void vm194();
    virtual void vm195();
    virtual void vm196();
    virtual void vm197();
    virtual void vm198();
    virtual void vm199();
    virtual void vm200();
    virtual void vm201();
    virtual void vm202();
    virtual void vm203();
    virtual void vm204();
    virtual void vm205();
    unsigned char reserved[600];
    unsigned long long flags;
};

// Clears the flag bit tested by the low-byte nibble and forwards through the virtual slot.
void Projectile_TurnOffTracer(FlagOwner* self)
{
    unsigned long long f = self->flags;
    unsigned char c = static_cast<unsigned char>(f >> 4);
    if ((c & 1) != 0) {
        self->flags = f & ~0x10ULL;
        self->vm205();
    }
}
}   // namespace ns_Projectile_TurnOffTracer

// @f4 0x140fceb40
namespace ns_Projectile_TurnOffParticles {
struct Inner;

struct Outer
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual Inner* unk460();
};

struct Inner
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Inner* unk20();
};

bool TESObjectREFR_HasAddonFlags(Inner* object);
void TESObjectREFR_DetachAddonNodes(Inner* object);
void TESObjectREFR_RemoveMasterParticleAddonNodes(Inner* object);

void Projectile_TurnOffParticles(Outer* owner, bool flag)
{
    Inner* outer = owner->unk460();
    if (outer)
    {
        Inner* inner = outer->unk20();
        if (inner && TESObjectREFR_HasAddonFlags(inner))
        {
            if (flag)
                TESObjectREFR_DetachAddonNodes(inner);
            else
                TESObjectREFR_RemoveMasterParticleAddonNodes(inner);
        }
    }
}
}   // namespace ns_Projectile_TurnOffParticles

// @f4 0x140fcebb0
namespace ns_Projectile_ReportHavokDeactivation {
class ArrowProjectile;

// src: RTTI (slot 214 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_ReportHavokDeactivation(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_ReportHavokDeactivation

// @f4 0x140fcebc0
namespace ns_Projectile_TurnOff {
struct Data {
	uint8_t unk00[0xc0];
	uint32_t flags; // c0
	uint8_t unkc4[0x4c];
	void* target;   // 110
};

struct Object {
	uint8_t unk000[0xd0];
	uint8_t unkd0[0x10];
	Data* data; // e0
	uint8_t unke8[0xd0];
	uint8_t unk1b8[0xa8];
	uint64_t state;       // 260
};

extern void* TESObjectREFR_pPlayerRefr;

void BSSoundHandle_Stop(void* member);
void BGSAudio_PlayOneShot_BGSSoundDescriptorForm_u_int_NiPoint3_NiAVObject(void* target, uint32_t a, void* b, uint32_t c);
void TESObjectREFR_SetOwner(Object* object, uint32_t arg);
void MineDisarmed_NotifyOfMineDisarmed();

bool Projectile_TurnOff(Object* self, void* other, uint8_t skip)
{
	uint8_t deathBit = (uint8_t)(self->data->flags >> 5);
	uint8_t stateBit = (uint8_t)(self->state >> 9);
	if ((deathBit & 1) && !(stateBit & 1)) {
		BSSoundHandle_Stop(self->unk1b8);
		if (!skip) {
			void* target = self->data->target;
			if (target)
				BGSAudio_PlayOneShot_BGSSoundDescriptorForm_u_int_NiPoint3_NiAVObject(target, 0, self->unkd0, 0);
		}
		self->state |= 0x200;
		TESObjectREFR_SetOwner(self, 0);
		if (other && other == TESObjectREFR_pPlayerRefr)
			MineDisarmed_NotifyOfMineDisarmed();
		return true;
	}
	return false;
}
}   // namespace ns_Projectile_TurnOff

// @f4 0x140fcec90
namespace ns_Projectile_IsEditorCreated {
extern uint64_t BSTSingletonSDMBase_pinstanceS_17;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Projectile_IsEditorCreated(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_17, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace ns_Projectile_IsEditorCreated

// @f4 0x140fcecc0
namespace ns_Projectile_IsPermanent {
// True when the projectile's form ID is not one the data handler hands out for temporary forms.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_17; }   // src: CommonLibF4 TESDataHandler.h
    bool TESDataHandler_IsFormIDCreated(uint32_t formID);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    bool IsPermanent() const;

    unsigned char unknown000[0x14];
    uint32_t formID;                     // src: CommonLibF4 TESForms.h
};

bool Projectile::IsPermanent() const
{
    return !TESDataHandler::GetSingleton()->TESDataHandler_IsFormIDCreated(formID);
}
}   // namespace ns_Projectile_IsPermanent

// @f4 0x140fcecf0
namespace ns_Projectile_GetConeEndpoints {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator*(float afScale) const { return NiPoint3(x * afScale, y * afScale, z * afScale); }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    float x, y, z;
};

extern const float TWOPI_Projectile;

class Projectile {
public:
    static void GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset);
};

// src: PC_PDB_2019 0x140fcecf0
void Projectile::GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset) {
    for (int i = 0; i < aiNumPoints; ++i) {
        float fStep = 1.0f / aiNumPoints;
        float fAngle = i * fStep * TWOPI_Projectile + afAngleOffset;
        float fPitch = sinf(fAngle) * afSpread + afLooking;
        float fYaw = cosf(fAngle) * afSpread + afHeading;
        float fCosPitch = cosf(fPitch);
        NiPoint3 kDirection(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, -sinf(fPitch));
        NiPoint3 kPoint = kDirection * afRange + arOrigin;
        apPoints[i].x = kPoint.x;
        apPoints[i].y = kPoint.y;
        apPoints[i].z = kPoint.z;
    }
}
}   // namespace ns_Projectile_GetConeEndpoints

// @f4 0x140fceec0
namespace ns_Projectile_GetGravity {
// The projectile's gravity: 1 when bit 17 of its base object's flags is set, otherwise the base object's gravity.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BGSProjectileData after CommonLibF4 TESBoundObjects.h, with a bit test of our own.
struct BGSProjectileData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 00
    float gravity;    // 04
};

// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI (BGSProjectile); data after CommonLibF4 TESBoundObjects.h
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;   // 0C0
};

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

// src: RTTI (Projectile)
class Projectile : public TESObjectREFR
{
public:
    float GetGravity() const;   // Projectile's GetGravity (src: CommonLibF4 Projectiles.h, slot D9)
};

float Projectile::GetGravity() const
{
    BGSProjectile* projectile = static_cast<BGSProjectile*>(objectReference);
    if (projectile->data.IsFlagSet(17))
        return 1.0f;
    return projectile->data.gravity;
}
}   // namespace ns_Projectile_GetGravity

// @f4 0x140fceef0
namespace ns_Projectile_PickSceneGraph_bhkPickData_NiAVObject_bool_bool {
struct SceneNode;

struct VisitContext {
    bool* force;
    SceneNode* node;
    bool* changed;
};

struct NodeList;
void BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NodeList* list, VisitContext* context);
void bhkPickData_SortAllCollectorHits(SceneNode* node);

struct SceneNode {
    bool Projectile_PickSceneGraph(NodeList* list, bool force, bool update);
};

// Visits the list with this node; updates afterwards when asked. Returns whether anything changed.
bool SceneNode::Projectile_PickSceneGraph(NodeList* list, bool force, bool update) {
    bool changed = false;
    VisitContext context = { &force, this, &changed };
    BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(list, &context);
    if (update) {
        bhkPickData_SortAllCollectorHits(this);
    }
    return changed;
}
}   // namespace ns_Projectile_PickSceneGraph_bhkPickData_NiAVObject_bool_bool

// @f4 0x140fcf5a0
namespace ns_Projectile_FindBlastNodes {
// src: PC_PDB_2019 0x140fcf5a0

struct NiPoint3 {
	float x, y, z;
	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};

struct NiMatrix3 {
	float m_pEntry[3][3];
};

struct NiTransform {
	NiMatrix3 m_Rotate;
	char _pad24[12];
	NiPoint3 m_Translate;
	float m_fScale;
};

struct NiRTTI {
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

class NiAVObject;
class NiNode;

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
	void* __vftable;
	T* m_pBase;
	unsigned short m_usAlloced;
	unsigned short m_usSize;
	unsigned short m_usGrowDelta;
	unsigned short _pad;
};

class NiObject {
public:
	virtual void* DeleteThis(unsigned int);
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI() const;
	virtual void Unk03();
	virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
	char _pad08[40 - 8];
};

class NiAVObject : public NiObjectNET {
public:
	NiNode* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	char _pad_rest[288 - 176];
};

class NiNode : public NiAVObject {
public:
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
	char _pad[320 - 312];
};

extern const NiRTTI BSBlastNode_ms_RTTI;

class Projectile {
public:
	bool FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition);
};

bool Projectile::FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition)
{
	if (!apRoot) {
		return false;
	}

	bool bblastNodeFound = false;
	const NiRTTI* pk = apRoot->GetRTTI();
	while (pk) {
		if (pk == &BSBlastNode_ms_RTTI) {
			bblastNodeFound = true;
			arBlastPosition.x = apRoot->m_kWorld.m_Translate.x;
			arBlastPosition.y = apRoot->m_kWorld.m_Translate.y;
			arBlastPosition.z = apRoot->m_kWorld.m_Translate.z;
			break;
		}
		pk = pk->m_pkBaseRTTI;
	}

	NiNode* pnode = apRoot->IsNode();
	if (pnode) {
		for (unsigned int i = 0; !bblastNodeFound && i < pnode->m_kChildren.m_usSize; ++i) {
			NiAVObject* pChild = pnode->m_kChildren.m_pBase[i].m_pObject;
			bblastNodeFound |= FindBlastNodes(pChild, arBlastPosition);
		}
	}

	return bblastNodeFound;
}
}   // namespace ns_Projectile_FindBlastNodes

// @f4 0x140fcf7e0
namespace ns_Projectile_CleanUpPointersOnDisable {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle::hNull.iBits

// Thread-local marker at .tls + 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS_2;

void Projectile_RemoveImpacts(void* self);  // Projectile::RemoveImpacts  // src: PDB 1.10.155
void ActorCause_DecRefCount(void* cause);  // ActorCause::DecRefCount  // src: PDB 1.10.155

// src: PDB 1.10.155
struct Projectile
{
    char pad0[0x1a0];
    void* actorCause;       // 0x1a0
    unsigned shooter;       // 0x1a8
    unsigned desiredTarget; // 0x1ac
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS_2) { etMemContextS_2 = 0x6a; }
};

// Projectile::CleanUpPointersOnDisable  // src: PDB 1.10.155
void Projectile_CleanUpPointersOnDisable(Projectile* self)
{
    Marker marker;

    Projectile_RemoveImpacts(self);

    void* cause = self->actorCause;
    if (cause)
    {
        self->actorCause = nullptr;
        ActorCause_DecRefCount(cause);
    }

    self->desiredTarget = BSUntypedPointerHandle_21_5_hNull;
    etMemContextS_2 = marker.saved;
}
}   // namespace ns_Projectile_CleanUpPointersOnDisable

// @f4 0x140fd0840
namespace ns_Projectile_GetMagicCaster {
void Projectile_DetermineMagicCaster();

void Projectile_GetMagicCaster(void)
{
    Projectile_DetermineMagicCaster();
    return;
}
}   // namespace ns_Projectile_GetMagicCaster

// @f4 0x140fd0a10
namespace ns_Projectile_GetPosition {
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" __m128 vHk2BSScaleSC_Projectile;

struct Cls {
    uint8_t unk00[0x170];
    void* ptr170;
};

extern "C" void Projectile_GetPosition(Cls* self, __m128* out)
{
    void* p = self->ptr170;
    if (p != nullptr) {
        void* r = bhkNPCollisionObject_GetBody(p);
        if (r != nullptr) {
            void* r2 = bhkNPCollisionObject_GetBody(self->ptr170);
            __m128 v = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(r2) + 0x30));
            v = _mm_mul_ps(v, vHk2BSScaleSC_Projectile);
            _mm_store_ps(reinterpret_cast<float*>(out), v);
        }
    }
}
}   // namespace ns_Projectile_GetPosition

// @f4 0x140fd0a70
namespace ns_Projectile_SetHeading {
void TESObjectREFR_SetAngleOnReferenceZ();

void Projectile_SetHeading(void)
{
    TESObjectREFR_SetAngleOnReferenceZ();
    return;
}
}   // namespace ns_Projectile_SetHeading

// @f4 0x140fd0c20
namespace ns_Projectile_HandleNew3D {
class DispatchInterface_13 {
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
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkWorld_EnableCollision(uint64_t, uint32_t, uint8_t, uint32_t);
uint64_t bhkWorld_SetMotion(uint64_t, uint32_t, uint8_t, uint32_t, uint8_t);

uint64_t Projectile_HandleNew3D(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    reinterpret_cast<DispatchInterface_13*>(value1)->Invoke();
    bhkWorld_EnableCollision(arg2, 0, 1, 0);
    const uint64_t callResult3 = bhkWorld_SetMotion(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), 1, 0, 1);
    return callResult3;
}
}   // namespace ns_Projectile_HandleNew3D

// @f4 0x140fd0c70
namespace ns_Projectile_GetKillOnCollision {
class FlameProjectile;

bool Projectile_GetKillOnCollision(const FlameProjectile*)
{
    return true;
}
}   // namespace ns_Projectile_GetKillOnCollision

// @f4 0x140fd0c80
namespace ns_Projectile_ShouldBeLimited {
class BarrierProjectile;

bool Projectile_ShouldBeLimited(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_ShouldBeLimited

// @f4 0x140fd0c90
namespace ns_Projectile_TargetsWholeBody {
class ArrowProjectile;

bool Projectile_TargetsWholeBody(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_TargetsWholeBody

// @f4 0x140fd0ca0
namespace ns_Projectile_GetAllowMovement {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
};

unsigned char Projectile_GetAllowMovement(Object* apThis)
{
	unsigned int v0 = apThis->u120;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v1) & 1) || v0 >= 3)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_Projectile_GetAllowMovement

// @f4 0x140fd0cd0
namespace ns_Projectile_ShouldBeRemoved {
struct Object
{
    bool Projectile_ShouldBeRemoved();

    uint8_t  unk000[0xb8];
    void*    unkB8; // 0xb8
    uint8_t  unkC0[0x60];
    uint32_t unk120; // 0x120
    uint8_t  unk124[0x13c];
    uint64_t flags; // 0x260
};

bool Object::Projectile_ShouldBeRemoved()
{
    uint64_t f;
    return !unkB8 || ((f = flags, (uint8_t)(f >> 25) & 1) && (!unk120 || ((uint8_t)(f >> 22) & 1)));
}
}   // namespace ns_Projectile_ShouldBeRemoved

// @f4 0x140fd0d10
namespace ns_Projectile_GetLinearVelocity {
// src: REASONED copies the observed fields in order.
void CopyDword18CTo0And190To4And194To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[99];
    dest[1] = src[100];
    dest[2] = src[101];
}
}   // namespace ns_Projectile_GetLinearVelocity

// @f4 0x140fd0d40
namespace ns_Projectile_CalcVelocityVector {
extern "C" float cosf_2(float x);
extern "C" float sinf_2(float x);
extern "C" const __m128 xmm_80000000800000008000000080000000;

struct Cls {
    uint8_t unk00[0xc0];
    float unk_c0;
    uint8_t unk_c4[4];
    float unk_c8;
    uint8_t unk_cc[0xc0];
    float unk_18c;
    float unk_190;
    float unk_194;
    uint8_t unk_198[0x84];
    float unk_21c;
};

extern "C" void Projectile_CalcVelocityVector(Cls* self)
{
    float* p = *reinterpret_cast<float**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    float f6 = p[0x32];
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*)>(vtbl[0xd4])(self);
    __m128 x8 = _mm_load_ss(&self->unk_c0);
    x8 = _mm_xor_ps(x8, xmm_80000000800000008000000080000000);
    float x9 = v * f6;
    x9 = x9 * self->unk_21c;
    float c = cosf_2(_mm_cvtss_f32(x8));
    float f6b = self->unk_c8;
    float x7 = c * x9;
    float s = sinf_2(f6b);
    self->unk_18c = s * x7;
    float c2 = cosf_2(f6b);
    self->unk_190 = c2 * x7;
    float s2 = sinf_2(_mm_cvtss_f32(x8));
    self->unk_194 = s2 * x9;
}
}   // namespace ns_Projectile_CalcVelocityVector

// @f4 0x140fd1d60
namespace ns_Projectile_GetMaterialAtImpact_Projectile {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSMaterialType;
class Projectile;
class TESObjectREFR;
class NiPoint3;
class NiNode;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

struct hknpCollisionResult {
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044[0x4];
    uint32_t unknown048;
    uint32_t unknown04c;
};

BGSMaterialType* Projectile_GetMaterialAtImpact_Projectile_2(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    uint32_t firstValue,
    uint32_t secondValue,
    uint32_t thirdValue,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb);

BGSMaterialType* Projectile_GetMaterialAtImpact_Projectile(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    const hknpCollisionResult& collisionResult,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb)
{
    uint32_t thirdValue = collisionResult.unknown048;
    return Projectile_GetMaterialAtImpact_Projectile_2(
        projectile,
        target,
        point,
        collisionResult.unknown04c,
        collisionResult.unknown040,
        thirdValue,
        node,
        limb);
}
}   // namespace ns_Projectile_GetMaterialAtImpact_Projectile

// @f4 0x140fd33e0
namespace ns_Projectile_InitializeImpl {
class BarrierProjectile;

// src: RTTI (slot 226 of BarrierProjectile's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_InitializeImpl(BarrierProjectile* object)
{
}
}   // namespace ns_Projectile_InitializeImpl

// @f4 0x140fd33f0
namespace ns_Projectile_InitializeFromLaunch {
// src: PC_PDB_2019
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class TESObjectREFR;

// src: PC_PDB_2019 CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiValue;
};

template <class T, class Storage>
class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PC_PDB_2019
class __declspec(align(16)) NiTransform {
public:
    void MakeIdentity();
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

// src: RTTI
class EffectSetting;
// src: RTTI
class TESBoundObject;
// src: RTTI
class TESAmmo;
class ProjectileLaunchData;

// src: RTTI
class MagicItem {
public:
    EffectSetting* GetAVEffect();
};

// src: reasoned from the weapon projectile-count lookup
struct RangedWeaponData {
    std::aligned_storage<0x2c, 4>::type firingParameters;
    unsigned char cNumProjectiles;
};

// src: RTTI
class TESForm {
public:
    virtual void UnmappedVirtual000();

    enum { kActorReference = 0x41 }; // src: modding community
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char cFormType;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetHandleRefCount() const { return GetRefCount() & 0x3ff; }
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004(); virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009(); virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014(); virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019(); virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024(); virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029(); virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034(); virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039(); virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044(); virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049(); virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054(); virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059(); virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064(); virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069(); virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074(); virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079(); virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084(); virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086(); virtual void UnmappedVirtual087(); virtual void UnmappedVirtual088(); virtual void UnmappedVirtual089(); virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091(); virtual void UnmappedVirtual092(); virtual void UnmappedVirtual093(); virtual void UnmappedVirtual094(); virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096(); virtual void UnmappedVirtual097(); virtual void UnmappedVirtual098(); virtual void UnmappedVirtual099(); virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101(); virtual void UnmappedVirtual102(); virtual void UnmappedVirtual103(); virtual void UnmappedVirtual104(); virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106(); virtual void UnmappedVirtual107(); virtual void UnmappedVirtual108(); virtual void UnmappedVirtual109(); virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111(); virtual void UnmappedVirtual112(); virtual void UnmappedVirtual113(); virtual void UnmappedVirtual114(); virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116(); virtual void UnmappedVirtual117(); virtual void UnmappedVirtual118(); virtual void UnmappedVirtual119(); virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121(); virtual void UnmappedVirtual122(); virtual void UnmappedVirtual123(); virtual void UnmappedVirtual124(); virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126(); virtual void UnmappedVirtual127(); virtual void UnmappedVirtual128(); virtual void UnmappedVirtual129(); virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131(); virtual void UnmappedVirtual132(); virtual void UnmappedVirtual133(); virtual void UnmappedVirtual134(); virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136(); virtual void UnmappedVirtual137(); virtual void UnmappedVirtual138(); virtual void UnmappedVirtual139(); virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141(); virtual void UnmappedVirtual142(); virtual void UnmappedVirtual143(); virtual void UnmappedVirtual144(); virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146(); virtual void UnmappedVirtual147(); virtual void UnmappedVirtual148(); virtual void UnmappedVirtual149(); virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151(); virtual void UnmappedVirtual152(); virtual void UnmappedVirtual153(); virtual void UnmappedVirtual154(); virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156(); virtual void UnmappedVirtual157(); virtual void UnmappedVirtual158(); virtual void UnmappedVirtual159(); virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161(); virtual void UnmappedVirtual162(); virtual void UnmappedVirtual163(); virtual void UnmappedVirtual164(); virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166(); virtual void UnmappedVirtual167(); virtual void UnmappedVirtual168(); virtual void UnmappedVirtual169();
    virtual void SetObjectReference(TESBoundObject* apObject); // src: PC_PDB_2019 0x14040bd40

    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);

    std::aligned_storage<0xe0, 8>::type referenceFields;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apReference);
};
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

inline ReferenceHandle GetProjectileShooterHandle(TESObjectREFR* apReference)
{
    if (apReference && apReference->GetHandleRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apReference);
}

// src: RTTI
class Actor : public TESObjectREFR {
public:
    virtual void UnmappedVirtual171(); virtual void UnmappedVirtual172(); virtual void UnmappedVirtual173(); virtual void UnmappedVirtual174(); virtual void UnmappedVirtual175();
    virtual void UnmappedVirtual176(); virtual void UnmappedVirtual177(); virtual void UnmappedVirtual178(); virtual void UnmappedVirtual179(); virtual void UnmappedVirtual180();
    virtual void UnmappedVirtual181(); virtual void UnmappedVirtual182(); virtual void UnmappedVirtual183(); virtual void UnmappedVirtual184(); virtual void UnmappedVirtual185();
    virtual void UnmappedVirtual186(); virtual void UnmappedVirtual187(); virtual void UnmappedVirtual188(); virtual void UnmappedVirtual189(); virtual void UnmappedVirtual190();
    virtual void UnmappedVirtual191(); virtual void UnmappedVirtual192(); virtual void UnmappedVirtual193(); virtual void UnmappedVirtual194(); virtual void UnmappedVirtual195();
    virtual void UnmappedVirtual196(); virtual void UnmappedVirtual197(); virtual void UnmappedVirtual198(); virtual void UnmappedVirtual199(); virtual void UnmappedVirtual200();
    virtual void UnmappedVirtual201(); virtual void UnmappedVirtual202(); virtual void UnmappedVirtual203(); virtual void UnmappedVirtual204(); virtual void UnmappedVirtual205();
    virtual void UnmappedVirtual206(); virtual void UnmappedVirtual207(); virtual void UnmappedVirtual208(); virtual void UnmappedVirtual209(); virtual void UnmappedVirtual210();
    virtual void UnmappedVirtual211(); virtual void UnmappedVirtual212(); virtual void UnmappedVirtual213(); virtual void UnmappedVirtual214(); virtual void UnmappedVirtual215();
    virtual void UnmappedVirtual216(); virtual void UnmappedVirtual217(); virtual void UnmappedVirtual218(); virtual void UnmappedVirtual219(); virtual void UnmappedVirtual220();
    virtual void UnmappedVirtual221(); virtual void UnmappedVirtual222(); virtual void UnmappedVirtual223(); virtual void UnmappedVirtual224(); virtual void UnmappedVirtual225();
    virtual void UnmappedVirtual226(); virtual void UnmappedVirtual227(); virtual void UnmappedVirtual228(); virtual void UnmappedVirtual229(); virtual void UnmappedVirtual230();
    virtual void UnmappedVirtual231(); virtual void UnmappedVirtual232(); virtual void UnmappedVirtual233(); virtual void UnmappedVirtual234(); virtual void UnmappedVirtual235();
    virtual void UnmappedVirtual236(); virtual void UnmappedVirtual237(); virtual void UnmappedVirtual238(); virtual void UnmappedVirtual239(); virtual void UnmappedVirtual240();
    virtual void UnmappedVirtual241(); virtual void UnmappedVirtual242(); virtual void UnmappedVirtual243(); virtual void UnmappedVirtual244(); virtual void UnmappedVirtual245();
    virtual void UnmappedVirtual246(); virtual void UnmappedVirtual247(); virtual void UnmappedVirtual248(); virtual void UnmappedVirtual249(); virtual void UnmappedVirtual250();
    virtual void UnmappedVirtual251(); virtual void UnmappedVirtual252(); virtual void UnmappedVirtual253();
    virtual bool IsInCombat() const; // src: reasoned from the launch flag condition

    float GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI
class TESObjectWEAP {
public:
    struct InstanceData {
        std::aligned_storage<0x98, 8>::type instanceProperties;
        RangedWeaponData* pRangedData;
    };
    virtual void UnmappedVirtual000(); virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005(); virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010(); virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015(); virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020(); virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025(); virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030(); virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035(); virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040(); virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045(); virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050(); virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055(); virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060(); virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065(); virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070(); virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075(); virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080(); virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085(); virtual void UnmappedVirtual086();
    virtual InstanceData* GetBaseInstanceData(); // src: reasoned from the weapon instance fallback

    std::aligned_storage<0x228, 8>::type weaponProperties;
    RangedWeaponData* pRangedData;
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESObjectWEAP* pObject;
    TESObjectWEAP::InstanceData* pInstanceData;
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
    static float CalcWeaponDamage(const TESForm* apActor, const TESObjectWEAP::InstanceData* apData,
        const TESAmmo* apAmmo, float afCondition, float afMult);
};

// src: RTTI and range access during initialization
class BGSProjectile {
public:
    std::aligned_storage<0xcc, 4>::type projectileProperties;
    float fRange;
};

class CombatController;
class TESObjectCELL;
class AlchemyItem;

namespace MagicSystem {
enum CastingSource : int; // src: PC_PDB_2019
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int; // src: PC_PDB_2019
}

// src: PC_PDB_2019
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESAmmo* AmmoJunkJet_DO_pForm;

class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;

// src: PC_PDB_2019 layout
struct BSSoundHandle {
    unsigned int soundID;
    unsigned int state;
};

// src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019
class Projectile : public TESObjectREFR {
public:
    struct ImpactData;
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    NiTransform kFollowOffset;
    bhkNPCollisionObject* spCollisionObject;
    TESObjectREFR* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiLight* spLight;
    ActorCause* spActorCause;
    ReferenceHandle hShooter;
    ReferenceHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    QueuedFile* spProjectileDBFiles;
    void* hMuzzleFlashDBHandle;
    NiNode* spMuzzleFlashArt;
    BSMagicShaderParticles* pParticles;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    NiAVObject* spTargetLimbObj;
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    // src: reasoned from the conditions that set these flags
    enum Flag : unsigned __int64 {
        kNonPlayerCombatShooter = 0x80000,
        kUseOrigin = 0x20000000
    };
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;

protected:
    void InitializeFromLaunch(const ProjectileLaunchData& arData);
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
};

// src: reasoned from the weapon and instance data used to select ranged data
struct WeaponDataView {
    WeaponDataView(const BGSObjectInstance& arWeapon)
        : pInstanceData(arWeapon.pInstanceData), pObject(arWeapon.pObject) {}
    const TESObjectWEAP::InstanceData* pInstanceData;
    const TESObjectWEAP* pObject;
};

// src: reasoned from the instance override and base-weapon fallback
inline unsigned char GetWeaponProjectileCount(const TESObjectWEAP::InstanceData* instance,
                                               const TESObjectWEAP* weapon)
{
    unsigned char count = TESObjectWEAP_ucDefaultNumProjectiles;
    if (instance) {
        const RangedWeaponData* overrideData = instance->pRangedData;
        if (overrideData) {
            return overrideData->cNumProjectiles;
        }
    }
    const RangedWeaponData* baseData = weapon->pRangedData;
    if (baseData) {
        count = baseData->cNumProjectiles;
    }
    return count;
}

// src: PC_PDB_2019 0x140fd33f0
void Projectile::InitializeFromLaunch(const ProjectileLaunchData& arData)
{
    Actor* actor = 0;
    if (arData.pShooter && arData.pShooter->cFormType == TESForm::kActorReference) {
        actor = static_cast<Actor*>(arData.pShooter);
    }
    SetLocationOnReference(arData.Origin);
    SetAngleOnReferenceZ(arData.fZAngle);
    SetAngleOnReferenceX(arData.fXAngle);
    SetAngleOnReferenceY(arData.fYAngle);
    fRange = arData.pProjectileBase ? arData.pProjectileBase->fRange : 0.0f;
    fPower = arData.fPower;
    if (pSpell) {
        pAVEffect = pSpell->GetAVEffect();
    }
    hShooter = GetProjectileShooterHandle(arData.pShooter);
    SetObjectReference(reinterpret_cast<TESBoundObject*>(arData.pProjectileBase));
    if (arData.FromWeapon.pObject) {
        WeaponSource = arData.FromWeapon;
        pAmmoSource = arData.pFromAmmo;
        EquipIndex = arData.EquipIndex;
        float condition = actor ? actor->GetCurrentWeaponHealthPct(arData.EquipIndex) : 1.0f;
        TESObjectWEAP::InstanceData* instance = WeaponSource.pInstanceData ? WeaponSource.pInstanceData
            : WeaponSource.pObject ? WeaponSource.pObject->GetBaseInstanceData() : 0;
        float damage = CombatFormulas::CalcWeaponDamage(actor, instance, arData.pFromAmmo, condition, 1.0f);
        // Q14: Take the ranged-data view before storing the damage.
        WeaponDataView weapon(WeaponSource);
        fDamage = damage;
        unsigned char count = GetWeaponProjectileCount(weapon.pInstanceData, weapon.pObject);
        if (count > 1) {
            fPower /= count;
        }
    }
    kFollowOffset.MakeIdentity();
    if (actor && actor->IsInCombat() && actor != TESObjectREFR_pPlayerRefr) {
        uiFlags |= kNonPlayerCombatShooter;
    }
    if (arData.bUseOrigin) {
        uiFlags |= kUseOrigin;
    } else {
        uiFlags &= ~static_cast<unsigned __int64>(kUseOrigin);
    }
    eTargetLimb = arData.eTargetLimb;
    if (arData.pShooter && arData.pShooter == TESObjectREFR_pPlayerRefr && arData.pFromAmmo && arData.pFromAmmo == AmmoJunkJet_DO_pForm) {
        HandleAmmoRefLaunch(arData);
    }
}
}   // namespace ns_Projectile_InitializeFromLaunch

// @f4 0x140fd3a10
namespace ns_Projectile_Relaunch {
class ArrowProjectile;

// src: RTTI (slot 227 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Relaunch(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_Relaunch

// @f4 0x140fd3a20
namespace ns_Projectile_DropRef {
struct Tag {};
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0xf];
    unsigned char md0; // +0xd0
    uint8_t padd1[0xa7];
    Object2* m178; // +0x178
    uint8_t pad180[0x28];
    unsigned char m1a8; // +0x1a8
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_SetAngleOnReference(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_Enable(void*, unsigned char);
void* TESObjectREFR_SetOwner(void*, void*);

// src: PC_PDB_2019 0x140fd3a20
void Projectile_DropRef(Object* apArg1, Tag)
{
    void* tmp;
    if (apArg1->m178 != 0)
    {
        TESObjectREFR_Enable(apArg1->m178, 1);
        TESObjectREFR_SetLocationOnReference(apArg1->m178, &apArg1->md0);
        TESObjectREFR_SetAngleOnReference(apArg1->m178, &apArg1->mc0);
        Object2* value4 = apArg1->m178;
        apArg1->m178->m10 |= 0x8000000;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&apArg1->m1a8, &tmp);
        void* value8 = tmp;
        if (tmp != 0)
        {
            void* value6 = tmp;
            TESObjectREFR_SetOwner(apArg1->m178, tmp);
            value8 = value6;
        }
        Object4* value12 = (Object4*)value8;
        Object2* value9 = apArg1->m178;
        if (value9 != 0)
        {
            apArg1->m178 = 0;
            Object3* sub = (Object3*)((char*)value9 + 0x20);
            long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result6 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value12 = (Object4*)tmp;
        }
        int value16 = -1;
        if (value12 != 0)
        {
            Object5* sub2 = (Object5*)&value12->m20;
            long result8 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result8) & 0x3ff) == 0)
            {
                sub2->unk8();
            }
            value16 = result8;
        }
    }
}
}   // namespace ns_Projectile_DropRef

// @f4 0x140fd5200
namespace ns_Projectile_OnEnterTrigger {
class ArrowProjectile;

// src: RTTI (slot 230 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnEnterTrigger(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_OnEnterTrigger

// @f4 0x140fd5210
namespace ns_Projectile_AddInitialVelocity {
struct TESDataHandler {
};
extern "C" bool TESDataHandler_IsFormIDCreated(TESDataHandler* handler, unsigned int formID);
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

struct NiUpdateData {
    float fTime;
    char pad0[4];
    char pCamera[20];
};

struct NiAVObject {
    void** vftable;
    char pad0[0x80 - 8];
    NiPoint3 worldAxis;  // 0x80
    char pad1[0x100];
};

struct Projectile {
    void** vftable;
    char pad0[0x14 - 8];
    unsigned int iFormID;  // 0x14
    char pad1[0x260 - 0x18];
    unsigned __int64 uiFlags;  // 0x260
    char pad2[0x40];
    void AddInitialVelocity();  // src: PC_PDB_2019 0x140fd5210
    bool TestFlag(unsigned int bit) const {
        return ((uiFlags >> bit) & 1) != 0;
    }
};
extern "C" float Projectile_GetSpeed(Projectile* self);

extern "C" bool bhkWorld_Enable(NiAVObject* obj, bool first, bool second, bool third);
extern "C" void bhkUtilFunctions_AddVelocity_NiAVObject_NiPoint3_bool(NiAVObject* obj, const NiPoint3& velocity, bool first);

typedef NiAVObject* (*FnGet3D)(Projectile*);
typedef void (*FnUpdateWorld)(NiAVObject*, NiUpdateData*);
typedef void (*FnAddChange)(Projectile*, unsigned int);

void Projectile::AddInitialVelocity()
{
    if (!TestFlag(3) && TestFlag(2)
        && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, iFormID))
    {
        NiAVObject* obj = ((FnGet3D)vftable[0x460 / 8])(this);
        if (obj != nullptr)
        {
            bhkWorld_Enable(obj, false, true, true);

            NiUpdateData updateData;
            memset(&updateData.pCamera, 0, 20);
            updateData.fTime = 0.0f;
            ((FnUpdateWorld)obj->vftable[0x1a0 / 8])(obj, &updateData);

            bhkWorld_Enable(obj, true, true, true);

            NiPoint3 velocity;
            float y = obj->worldAxis.y;
            velocity.x = obj->worldAxis.x;
            float z = obj->worldAxis.z;
            velocity.y = y;
            velocity.z = z;

            float speed = Projectile_GetSpeed(this);
            velocity.x = velocity.x * speed;
            velocity.y = velocity.y * speed;
            velocity.z = velocity.z * speed;

            bhkUtilFunctions_AddVelocity_NiAVObject_NiPoint3_bool(obj, velocity, true);
            ((FnAddChange)vftable[0x68 / 8])(this, 4);
        }
    }
}
}   // namespace ns_Projectile_AddInitialVelocity

// @f4 0x140fd5350
namespace ns_Projectile_SetMovementDelta {
// A three-component float vector.  src: reasoned name
struct Vector3 {
    float x;
    float y;
    float z;
};

// The object the vector is stored in.  src: reasoned name
struct VectorOwner {
    char pad00[0x180];
    Vector3 direction;  // +0x180
    char pad18c[0xc8];
    float f254;         // +0x254
    float f258;         // +0x258
};

float NiPoint3_UnitizeGetLength(Vector3* vector);

// Stores the vector, its length, and optionally accumulates the length.  src: reasoned name
void Projectile_SetMovementDelta(VectorOwner* self, const Vector3* vector, bool accumulate)
{
    Vector3* direction = &self->direction;
    direction->x = vector->x;
    direction->y = vector->y;
    direction->z = vector->z;

    float length = NiPoint3_UnitizeGetLength(&self->direction);
    self->f258 = length;

    if (accumulate) {
        length += self->f254;
        self->f254 = length;
    }
}
}   // namespace ns_Projectile_SetMovementDelta

// @f4 0x140fd60b0
namespace ns_Projectile_SpawnMuzzleFlash {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);
extern "C" bool Actor_IsKnockedOut(void* self);
extern "C" void MuzzleFlash_SpawnMuzzleFlash(void* self, void* owner);

struct Cls {
    uint8_t unk00[0x1a8];
    uint32_t unk_1a8;
    uint8_t unk_1ac[0x44];
    void* unk_1f0;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Projectile_SpawnMuzzleFlash(Cls* self)
{
    if (self->unk_1f0 == nullptr) {
        return;
    }

    uint32_t handle = self->unk_1a8;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rdi = nullptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x1a) == 0x41) {
            rdi = ptr;
        }
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            if (rdi == nullptr || !Actor_IsKnockedOut(rdi)) {
                MuzzleFlash_SpawnMuzzleFlash(ptr, self);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace ns_Projectile_SpawnMuzzleFlash

// @f4 0x140fd98f0
namespace ns_InventoryKill_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S19_Projectile;
extern EventSource evtSource_Projectile;
void atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* InventoryKill_QEventSource()
{
	if (!(S19_Projectile & 1))
	{
		S19_Projectile |= 1;
		evtSource_Projectile.kLock.owningThread = 0;
		evtSource_Projectile.kLock.lockCount = 0;
		(void)evtSource_Projectile.kLock;
		InitArray(&evtSource_Projectile.kSinks);
		InitArray(&evtSource_Projectile.kPendingRegister);
		InitArray(&evtSource_Projectile.kPendingUnregister);
		evtSource_Projectile.ucNotifying = 0;
		atexit_atonexit(atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_Projectile;
}
}   // namespace ns_InventoryKill_QEventSource

// @f4 0x140fd9990
namespace ns_InventoryKill_NotifyOfInventoryKill {
uint64_t InventoryKill_QEventSource();
void BSTEventSource_InventoryKill_Event_Notify(uint64_t object, uint64_t* values);

void InventoryKill_NotifyOfInventoryKill(uint64_t first, uint64_t second, uint64_t third)
{
    uint64_t values[3] = { first, second, third };
    uint64_t object = InventoryKill_QEventSource();
    BSTEventSource_InventoryKill_Event_Notify(object, values);
}
}   // namespace ns_InventoryKill_NotifyOfInventoryKill

// @f4 0x140fd99c0
namespace ns_SetupActiveSound {
struct AudioSource;
struct AudioListener {
    uint64_t unk00;
};
struct AudioEmitterBase {
    uint8_t unk00[0x20];
};
struct AudioEmitter : public AudioEmitterBase, public AudioListener {
};

struct AudioManager;
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(AudioManager* manager, AudioSource* source, AudioListener* listener, float volume, uint32_t flags, void* callback);
bool BSSoundHandle_IsValid(AudioSource* source);

// Plays the source for the emitter unless it is muted.
void SetupActiveSound_BSSoundHandle_BGSSoundDescriptorForm_float(AudioSource* source, AudioEmitter* emitter, float volume) {
    if (BSSoundHandle_IsValid(source)) {
        return;
    }
    AudioListener* listener = emitter;
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), source, listener, volume, 0x10, 0);
}
}   // namespace ns_SetupActiveSound

// @f4 0x140fd9a30
namespace ns_UpdateJob {
extern "C" void* CELLJobs_GetJobData();
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void Projectile_Update(void* a, void* b);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void UpdateJob_void()
{
    void* rax = CELLJobs_GetJobData();
    void* rdi = rax;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(reinterpret_cast<uint8_t*>(rax) + 8, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        Projectile_Update(rbx, rdi);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_UpdateJob

// @f4 0x140fd9aa0
namespace ns_DoUpdate_Projectile_RunAnimationsParams {
struct Ref {
    int refCount;
    virtual void v0();
    virtual void Destroy();
};

struct RefHolder {
    Ref* ref;
    void* unknown[3];       // remaining fields of the 0x20-byte result record
};
struct Param {
    uint32_t pad0;
    float scale;
    void* first;
    void* second;
};

class Owner {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* GetContext();
    void DoUpdate_Projectile_RunAnimationsParams(Param* p);
};

void* TESObjectREFR_GetHandle(Owner* owner, void** tmp) throw();
int CELLJobs_AddJobData(float f, void* a, void* b, bool flag) throw();
void CELLJobs_AnimatedRefJobData_ctor(RefHolder* out, float f, void* a, void* b, bool flag) throw();
void Projectile_Update(Owner* self, RefHolder* ref) throw();
void BSJobs_JobList_AddJob(void* target, void* fn, int arg, void* extra) throw();
void UpdateJob_void();
void CELLJobs_PostRenderUpdateJob();

void Owner::DoUpdate_Projectile_RunAnimationsParams(Param* p)
{
    if (p->first) {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        int id = CELLJobs_AddJobData(p->scale, a, ctx, true);
        BSJobs_JobList_AddJob(p->first, (void*)UpdateJob_void, id, 0);
        BSJobs_JobList_AddJob(p->second, (void*)CELLJobs_PostRenderUpdateJob, id, 0);
    } else {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        RefHolder refHolder;
        CELLJobs_AnimatedRefJobData_ctor(&refHolder, p->scale, a, ctx, false);
        Projectile_Update(this, &refHolder);
        Ref* r = refHolder.ref;
        if (r) {
            if (_InterlockedDecrement((long*)&r->refCount) == 0) r->Destroy();
        }
    }
}
}   // namespace ns_DoUpdate_Projectile_RunAnimationsParams

// @f4 0x140fd9ba0
namespace ns_lambda_18394d3d_operator_call {
class HandleManager;

struct ProjectileCheckLoadedLambda;

class Projectile {
public:
    uint64_t vtablePtr;
    uint64_t headerData;
    uint32_t formFlags;
    uint32_t pad14;
    uint64_t fields18[20];
    void* parentCell;
    uint64_t fieldsC0[12];
    uint32_t someState;
    uint32_t pad124;
    uint64_t fields128[39];
    uint64_t projectileFlags;

protected:
    bool Check3DLoaded();
    friend struct ProjectileCheckLoadedLambda;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {};

template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& item);
};

class ProjectileBeginUpdateEvent {
public:
    Projectile* pProjectile;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

struct ProjectileManager {
    uint64_t header;
    BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> activeProjectiles;
    uint64_t middleFields[12];
    BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateSource;
};

struct ProjectileCheckLoadedLambda {
    ProjectileManager* pManager;

    uint32_t operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9ba0
uint32_t ProjectileCheckLoadedLambda::operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const {
    arRemove = true;
    Projectile* proj = arProjectile.pObject;
    if (proj) {
        if (((uint8_t)(proj->formFlags >> 21) & 1) == 0 && proj->Check3DLoaded()) {
            pManager->activeProjectiles.Add(arProjectile);
            ProjectileBeginUpdateEvent ev;
            ev.pProjectile = arProjectile.pObject;
            pManager->beginUpdateSource.Notify(ev);
        } else {
            Projectile* p = arProjectile.pObject;
            if (p->parentCell) {
                uint64_t flags = p->projectileFlags;
                if (((uint8_t)(flags >> 25) & 1) == 0 || (p->someState != 0 && ((uint8_t)(flags >> 22) & 1) == 0)) {
                    arRemove = false;
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_18394d3d_operator_call

// @f4 0x140fd9c70
namespace ns_lambda_d5e3f59c_operator_call {
// A live projectile, as far as the update predicate looks at it.
struct Projectile_140fd9c70
{
    char pad00[0xb8];
    void* pParentCell;              // 0xb8  // src: PDB 1.10.155
    char padc0[0x120 - 0xc0];
    int impactsSize;                // 0x120  // src: PDB 1.10.155 (ImpactsA.iSize)
    char pad124[0x260 - 0x124];
    unsigned long long uiFlags;     // 0x260  // src: PDB 1.10.155
};

struct ProjectileManager
{
    void* firstField;
};

// src: PDB 1.10.155 `anonymous namespace'::DoUpdate
void DoUpdate_Projectile_RunAnimationsParams(Projectile_140fd9c70* projectile, void* params);
// src: PDB 1.10.155 Projectile::Manager::DeleteProjectile
void Projectile_Manager_DeleteProjectile(ProjectileManager* manager, Projectile_140fd9c70* projectile);

// The functor run over the active projectiles; it keeps the manager that owns
// them and the parameters of the animation update.
// src: PC_PDB_2019 0x140fd9c70
struct Lambda
{
    ProjectileManager* manager;   // 0x00
    void* params;                           // 0x08

    int operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const;
};

int Lambda::operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const
{
    Projectile_140fd9c70* projectile = *arProjectile;

    if (!projectile)
    {
        *arRemove = true;
        return 1;
    }
    // A projectile in a cell is updated unless it is being torn down; a
    // projectile that already hit something updates only while it has impacts
    // left.
    if (projectile->pParentCell
        && (((unsigned char)(projectile->uiFlags >> 25) & 1) == 0
            || (projectile->impactsSize != 0
                && ((unsigned char)(projectile->uiFlags >> 22) & 1) == 0)))
    {
        DoUpdate_Projectile_RunAnimationsParams(projectile, this->params);
        return 1;
    }
    Projectile_Manager_DeleteProjectile(this->manager, projectile);
    *arRemove = true;
    return 1;
}
}   // namespace ns_lambda_d5e3f59c_operator_call

// @f4 0x140fd9d10
namespace ns_lambda_8640bcf2_operator_call {
// addr: 0x140fd9d10
// src: public symbol name, PC_PDB_2019 0x140fd9d10

extern "C" {
void Projectile_Manager_DeleteProjectile(void* manager, void* projectile);
void Projectile_Kill(void* projectile);
void DoUpdate_Projectile_RunAnimationsParams(void* projectile, void* context);
void BSTArray_Add_Projectile_2(void* array, void* element);
void BSTArray_Remove_Projectile(void* array, unsigned int index, unsigned int count);
extern unsigned int iProjectileMaxRefCount_uValue_str;
}

struct ProjectileVTable {
    char pad[0x6e8];
    bool (*isAvailable)(void* self);
};

struct RefObjVTable {
    char pad[8];
    void (*release)(void* self);
};

struct RefObj {
    RefObjVTable* vtable;           // 0x00
    unsigned int count;             // 0x08
};

union ProjectileFlags {
    unsigned long long value;
    struct {
        unsigned long long unused0 : 22;
        unsigned long long bit22 : 1;
        unsigned long long unused23 : 2;
        unsigned long long bit25 : 1;
        unsigned long long unused26 : 38;
    } bits;
};

struct Projectile {
    ProjectileVTable* vtable;       // 0x000
    char pad0[0x18];                // 0x008
    RefObj ref;                     // 0x020
    char pad1[0x88];                // 0x028
    void* field_B8;                 // 0x0b8
    char pad2[0x60];                // 0x0c0
    unsigned int field_120;         // 0x120
    char pad3[0x13c];               // 0x124
    ProjectileFlags flags;          // 0x260
};

struct Manager {
    char pad0[0x20];
    void** arrayData;               // 0x20
    char pad1[0x8];                 // 0x28
    unsigned int arraySize;         // 0x30
};

struct LambdaCtx {
    Manager* manager;               // 0x00
    void* context;                  // 0x08
};

// src: public symbol name, PC_PDB_2019 0x140fd9d10
int lambda_8640bcf2_operator_call(LambdaCtx* self, Projectile** projectileHandle, bool* remove)
{
    Manager* mgr = self->manager;
    Projectile* projectile = *projectileHandle;
    if (projectile) {
        if (!projectile->field_B8 ||
            (((unsigned char)(projectile->flags.value >> 25) & 1) && (projectile->field_120 == 0 || ((unsigned char)(projectile->flags.value >> 22) & 1)))) {
            Projectile_Manager_DeleteProjectile(mgr, projectile);
            *remove = true;
        } else if (projectile->vtable->isAvailable(projectile)) {
            BSTArray_Add_Projectile_2(&self->manager->arrayData, projectileHandle);
            if (self->manager->arraySize > iProjectileMaxRefCount_uValue_str) {
                Projectile* front = (Projectile*)self->manager->arrayData[0];
                if (front) {
                    _InterlockedIncrement((long*)&front->ref.count);
                    Projectile_Kill(front);
                    BSTArray_Remove_Projectile(&self->manager->arrayData, 0, 1);
                    RefObj* ref = &front->ref;
                    long previous = _InterlockedExchangeAdd((long*)&ref->count, -1);
                    if (((previous - 1) & 0x3ff) == 0) {
                        ref->vtable->release(ref);
                    }
                }
            }
            *remove = true;
        } else {
            DoUpdate_Projectile_RunAnimationsParams(*projectileHandle, self->context);
        }
    } else {
        *remove = true;
    }
    return 1;
}
}   // namespace ns_lambda_8640bcf2_operator_call

// @f4 0x140fd9e20
namespace ns_lambda_e7cf0c67_operator_call {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update(second argument) through the third and
// returns 1.
uint32_t lambda_e7cf0c67_operator_call(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !Projectile_WobbleControl_Update(source);
    return 1;
}
}   // namespace ns_lambda_e7cf0c67_operator_call

// @f4 0x140fd9e50
namespace ns_lambda_e7cf0c67_helper_func_cdecl {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update through the second argument and returns 1.
uint32_t lambda_e7cf0c67_helper_func_cdecl(NegatedResultSource* source, bool* result)
{
    *result = !Projectile_WobbleControl_Update(source, result);
    return 1;
}
}   // namespace ns_lambda_e7cf0c67_helper_func_cdecl

// @f4 0x140fd9f60
namespace ns_lambda_b505f105_operator_call {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct ProjectileRemoveLambda;

class Projectile {
public:
    class Manager {
    private:
        friend struct ProjectileRemoveLambda;
        void DeleteProjectile(Projectile& arProjectile);
    };

    Block64 m_blk0;
    Block64 m_blk1;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    void* pParentCell;
    Block64 m_blk2;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
    uint32_t uiShooterHandle;
    uint32_t m_field124;
    uint64_t m_field128;
    uint64_t m_field130;
    uint64_t m_field138;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field240;
    uint64_t m_field248;
    uint64_t m_field250;
    uint64_t m_field258;
    uint64_t uiFlags;

    bool HasFlag25() const {
        return (static_cast<uint8_t>(uiFlags >> 25) & 1) != 0;
    }

    bool HasFlag22() const {
        return (static_cast<uint8_t>(uiFlags >> 22) & 1) != 0;
    }

    bool ShouldDelete() const {
        return !pParentCell || (HasFlag25() && (!uiShooterHandle || HasFlag22()));
    }
};

template <class T>
struct NiPointer {
    T* m_pObject;

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

struct ProjectileRemoveLambda {
    Projectile::Manager* pManager;

    BSContainer::ForEachResult lambda_b505f105_operator_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9f60
BSContainer::ForEachResult ProjectileRemoveLambda::lambda_b505f105_operator_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const {
    arRemove = (arProjectile == 0);
    if (arProjectile) {
        arRemove = arProjectile->ShouldDelete();
        if (arRemove) {
            pManager->DeleteProjectile(*arProjectile);
        }
    } else {
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_b505f105_operator_call

// @f4 0x140fda010
namespace ns_lambda_e1a4d50e_operator_call {
extern "C" void BSTArray_unsigned_int_BSScrapArrayAllocator_Add(void* self, void* arg);

struct lambda_e1a4d50e_operator_call_Struct {
    uint32_t* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int lambda_e1a4d50e_operator_call(lambda_e1a4d50e_operator_call_Struct* self, void** param)
{
    void* p = *param;
    if (p != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1A);
        if (value == *self->unk00) {
            BSTArray_unsigned_int_BSScrapArrayAllocator_Add(reinterpret_cast<void*>(self->unk08), reinterpret_cast<void*>(self->unk10));
        }
    }
    ++*reinterpret_cast<uint32_t*>(self->unk10);
    return 1;
}
}   // namespace ns_lambda_e1a4d50e_operator_call

// @f4 0x140fda060
namespace ns_lambda_f0055337_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual int vf105();
    virtual void vf106();
    virtual int vf107();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual Object5* vf124(int);
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int, void*, float, unsigned char, float, __int64);
};


int lambda_f0055337_operator_call(Object2* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        int result = apArg2->vf105();
        if (result == 1)
        {
            int result2 = apArg2->vf107();
            if (result2 == 1)
            {
                Object5* result3 = (Object5*)apArg1->m0->m0->vf124(3);
                result3->vf2(apArg2, 0, apArg1->m0->m0, 1.0f, 0, 0.0f, 0);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_f0055337_operator_call

// @f4 0x140fda120
namespace ns_lambda_00d81bc3_operator_call {
// Callee from the shared symbol map; result is unused by this function.
void TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject(void* a, void* b, void* c, int d);

// Stand-in vtable layout for the object passed as the second argument.
// Unknown slots are declared by name at their byte offsets.  src: vtable offsets
struct ObjectVTable {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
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
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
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
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    int (*fn348)(void*);   // 0x348
    void* unk350;          // 0x350
    int (*fn358)(void*);   // 0x358
};

struct Object {
    ObjectVTable* vtable;  // 0x0
};

struct Pair {
    void** first;   // 0x0, dereferenced for the call
    void** second;  // 0x8, dereferenced for the call
};

// Returns 1 when the object satisfies both virtual checks.
int lambda_00d81bc3_operator_call(Pair* a1, Object* a2)
{
    if (a2 != 0) {
        if (a2->vtable->fn348(a2) == 1) {
            if (a2->vtable->fn358(a2) == 1) {
                TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject(*a1->first, a2, *a1->second, 0);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_00d81bc3_operator_call

// @f4 0x140fda190
namespace ns_NodeHasGeometry {
void BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(void* apThis, bool** appResult);

bool NodeHasGeometry_NiAVObject(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(apThis, &pResult);
	return bResult;
}
}   // namespace ns_NodeHasGeometry

// @f4 0x140fda240
namespace ns_lambda_cbc23d4a_operator_call {
class NiAVObject;
class BGSDecalGroup;

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject() throw();
    virtual void DeleteThis() throw();
    volatile long lRefCount;
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject) throw();
    void Reset() throw()
    {
        IntrusiveSharedObject* pOld = m_pObject;
        if (pOld) {
            m_pObject = 0;
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                pOld->DeleteThis();
        }
    }
    IntrusiveSharedObject* m_pObject;
};

class DECAL_CREATION_DATA {
public:
    uint8_t pad00[0x68];
    IntrusiveObjectPtr spNode;
    uint8_t pad70[0xe0 - 0x70];
    bool bFlag;
};

class BGSDecalManager {
public:
    void AddDecal(DECAL_CREATION_DATA& arData, bool abFlag, BGSDecalGroup* apGroup) throw();
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apNode) throw();
    bool IsBodyStatic() const throw();
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_48;

struct GeometryProbe {
    bool* pFound;
};

void BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(NiAVObject* apNode, GeometryProbe& arProbe) throw();

struct DecalLambda {
    bhkNPCollisionObject** ppCollision;
    NiAVObject** ppRoot;
    bool* pbRootHasGeometry;
    bool* pbKeepStatic;
    bool* pbDoneDynamic;
    DECAL_CREATION_DATA* pData;
    bool* pbFlag;
    BGSDecalGroup** ppGroup;
    bool* pbDoneStatic;
};

// src: PC_PDB_2019 0x140fda240
int lambda_cbc23d4a_operator_call(DecalLambda* self, NiAVObject* apNode) throw()
{
    int iResult = 0;
    bool bDynamic = false;
    *self->ppCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (*self->ppCollision) {
        bool bHasGeometry;
        if (apNode == *self->ppRoot) {
            bHasGeometry = *self->pbRootHasGeometry;
        } else {
            bool bFound = false;
            GeometryProbe kProbe;
            kProbe.pFound = &bFound;
            BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(apNode, kProbe);
            bHasGeometry = bFound;
        }

        if (bHasGeometry) {
            if ((*self->ppCollision)->IsBodyStatic() && !*self->pbKeepStatic)
                bDynamic = false;
            else
                bDynamic = true;

            if (!*self->pbDoneDynamic && bDynamic) {
                self->pData->spNode = reinterpret_cast<IntrusiveSharedObject*>(apNode);
                self->pData->bFlag = true;
                BSTSingletonSDMBase_pinstanceS_48->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
                *self->pbDoneDynamic = true;
            } else if (!*self->pbDoneStatic && !bDynamic) {
                *self->pbDoneStatic = true;
                self->pData->spNode.Reset();
                self->pData->bFlag = false;
                BSTSingletonSDMBase_pinstanceS_48->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
            }
        } else {
            iResult = 2;
        }

        if (*self->pbDoneStatic && *self->pbDoneDynamic)
            iResult = 1;
        else if (*self->pbDoneDynamic) {
            bool bDoneDynamic = *self->pbDoneDynamic;
            if (bDoneDynamic && bDynamic)
                iResult = 2;
        }
    }
    return iResult;
}
}   // namespace ns_lambda_cbc23d4a_operator_call

// @f4 0x140fda970
namespace ns_lambda_198dabe5_operator_call {
struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* unk00;
    uint16_t* unk08;
    RefCounted** unk10;
};

extern "C" uint32_t lambda_198dabe5_operator_call(Cls* self, RefCounted* ptr)
{
    uint16_t* counter = self->unk08;
    void* head = self->unk00;
    uint16_t val = *counter;
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(head) + 0x56) == val) {
        RefCounted** slot = self->unk10;
        RefCounted* old = *slot;
        if (old != ptr) {
            if (ptr != nullptr) {
                _InterlockedIncrement(&ptr->refCount);
            }
            *slot = ptr;
            if (old != nullptr) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
                }
            }
        }
    }
    ++*self->unk08;
    return 0;
}
}   // namespace ns_lambda_198dabe5_operator_call

// @f4 0x140fdaa20
namespace ns_lambda_123b9b57_operator_call {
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
bool lambda_123b9b57_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_123b9b57_operator_call

// @f4 0x140fdaaa0
namespace ns_lambda_1960066f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1960066f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1960066f_operator_call

// @f4 0x140fdab20
namespace ns_lambda_802bcb61_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_802bcb61_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_802bcb61_operator_call

// @f4 0x140fdabb0
namespace ns_lambda_52b130d0_operator_call {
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
bool lambda_52b130d0_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_52b130d0_operator_call

// @f4 0x140fdac00
namespace ns_lambda_52b130d0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52b130d0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_52b130d0_helper_func_cdecl

// @f4 0x140fdac80
namespace ns_lambda_f4504bd4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f4504bd4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f4504bd4_operator_call

// @f4 0x140fdaca0
namespace ns_lambda_f4504bd4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_f4504bd4_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f4504bd4_helper_func_cdecl

// @f4 0x140fdacf0
namespace ns_lambda_3c86ea2e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c86ea2e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_3c86ea2e_operator_call

// @f4 0x140fdad40
namespace ns_lambda_3c86ea2e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c86ea2e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_3c86ea2e_helper_func_cdecl

// @f4 0x140fdae00
namespace ns_lambda_cf24051f_operator_call {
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
int lambda_cf24051f_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_cf24051f_operator_call

// @f4 0x140fdae40
namespace ns_lambda_f60ee4b5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_f60ee4b5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_f60ee4b5_operator_call

// @f4 0x140fdae80
namespace ns_lambda_b4aa06fd_operator_call {
void BSTArray_unsigned_int_BSScrapArrayAllocator_Add(void* list, uint32_t* index);

// The part of a form this visitor reads.
struct StackVisitForm {
    uint8_t header[0x1a];
    uint8_t formType;
};

// The part of the stack's extra data this visitor writes.
struct StackVisitCountData {
    uint8_t header[0x20];
    uint32_t count;
};

// An inventory stack: its count and its object.
struct StackVisitEntry {
    uint32_t count;
    StackVisitForm* object;
};

// The object currently being visited and the data that receives its count.
struct StackVisitTarget {
    StackVisitForm* object;
    StackVisitCountData* countData;
};

// What the visitor adds matching objects to.
struct StackVisitOutput {
    uint32_t* formType;
    void* list;
    uint32_t* index;
};

struct StackVisitor {
    StackVisitTarget* target;
    StackVisitOutput* output;
};

// src: reasoned name: per-stack callback that records a stack's object and count and collects objects of one form type
uint32_t StackVisitorVisit(StackVisitor* visitor, StackVisitEntry* entry)
{
    if (entry) {
        StackVisitTarget* target = visitor->target;
        uint32_t count = entry->count;
        target->object = entry->object;
        StackVisitCountData* countData = target->countData;
        if (countData) {
            countData->count = count < 1 ? 1 : count;
        }
        StackVisitOutput* output = visitor->output;
        StackVisitForm* object = visitor->target->object;
        if (object && object->formType == *output->formType) {
            BSTArray_unsigned_int_BSScrapArrayAllocator_Add(output->list, output->index);
        }
        ++*output->index;
    }
    return 1;
}
}   // namespace ns_lambda_b4aa06fd_operator_call

// @f4 0x140fdaf30
namespace ns_lambda_05db31bb_operator_call {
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

uint32_t lambda_05db31bb_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_05db31bb_operator_call

// @f4 0x140fdaf60
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile {
extern void BSTArray_ConstructItems_u_int_u_int_Projectile(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_u_int_u_int_Projectile(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile

// @f4 0x140fdafd0
namespace ns_BSTArray_Add_Projectile {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(uint32_t* a1, uint64_t* a2);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_Projectile(void* pThis, uint32_t* a2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 8);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != static_cast<uint32_t>(-1)) {
        uint32_t tmp = *a2;
        uint64_t* elem = *reinterpret_cast<uint64_t**>(pThis) + idx;
        if (elem) {
            *elem = 0;
            BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(&tmp, elem);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_Projectile

// @f4 0x140fdb710
namespace ns_BSTArray_ConditionalRemove_lambda_e7cf0c67_bool {
struct Elem {
    uint64_t words[8];
};

extern "C" bool Projectile_WobbleControl_Update(Elem* item);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    Elem* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    Elem* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140fdb710
void Array::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = !Projectile_WobbleControl_Update(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_e7cf0c67_bool

// @f4 0x140fdba20
namespace ns_BSTArray_ConstructItems_Projectile {
void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(void* context, void** slot);

struct SlotTable
{
    void** items;
};

void BSTArray_ConstructItems_Projectile(SlotTable* table, uint32_t index, uint32_t count, void* context)
{
    void** slot = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
        {
            *slot = 0;
            BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(context, slot);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_Projectile

// @f4 0x140fdba90
namespace ns_Find_Projectile {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Projectile(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Projectile

// @f4 0x140fdbae0
namespace ns_Find_Projectile_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Projectile_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Projectile_2

// @f4 0x140fdbb30
namespace ns_Find_Projectile_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Projectile_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Projectile_3

// @f4 0x140fdbb80
namespace ns_Find_Projectile_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Projectile_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Projectile_4

// @f4 0x140fdbbd0
namespace ns_Find_Projectile_5 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Projectile_5(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Projectile_5

// @f4 0x140fdbc20
namespace ns_Find_Projectile_6 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_Projectile_6

// @f4 0x140fdbc70
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3 {
// addr: 0x140fdbc70
// src: public symbol name, PC_PDB_2019 0x140fdbc70
// BSTArray of enchantments, ForEach with the lambda that releases every
// enchantment of the matching casting type and delivery on the reference.

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class MagicItem;
class TESBoundObject;

class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject(MagicItem* apItem, TESObjectREFR* apOther, TESBoundObject* apBound);
};

class EnchantmentItem
{
public:
    virtual void Unk_000(); virtual void Unk_001(); virtual void Unk_002(); virtual void Unk_003();
    virtual void Unk_004(); virtual void Unk_005(); virtual void Unk_006(); virtual void Unk_007();
    virtual void Unk_008(); virtual void Unk_009(); virtual void Unk_00A(); virtual void Unk_00B();
    virtual void Unk_00C(); virtual void Unk_00D(); virtual void Unk_00E(); virtual void Unk_00F();
    virtual void Unk_010(); virtual void Unk_011(); virtual void Unk_012(); virtual void Unk_013();
    virtual void Unk_014(); virtual void Unk_015(); virtual void Unk_016(); virtual void Unk_017();
    virtual void Unk_018(); virtual void Unk_019(); virtual void Unk_01A(); virtual void Unk_01B();
    virtual void Unk_01C(); virtual void Unk_01D(); virtual void Unk_01E(); virtual void Unk_01F();
    virtual void Unk_020(); virtual void Unk_021(); virtual void Unk_022(); virtual void Unk_023();
    virtual void Unk_024(); virtual void Unk_025(); virtual void Unk_026(); virtual void Unk_027();
    virtual void Unk_028(); virtual void Unk_029(); virtual void Unk_02A(); virtual void Unk_02B();
    virtual void Unk_02C(); virtual void Unk_02D(); virtual void Unk_02E(); virtual void Unk_02F();
    virtual void Unk_030(); virtual void Unk_031(); virtual void Unk_032(); virtual void Unk_033();
    virtual void Unk_034(); virtual void Unk_035(); virtual void Unk_036(); virtual void Unk_037();
    virtual void Unk_038(); virtual void Unk_039(); virtual void Unk_03A(); virtual void Unk_03B();
    virtual void Unk_03C(); virtual void Unk_03D(); virtual void Unk_03E(); virtual void Unk_03F();
    virtual void Unk_040(); virtual void Unk_041(); virtual void Unk_042(); virtual void Unk_043();
    virtual void Unk_044(); virtual void Unk_045(); virtual void Unk_046(); virtual void Unk_047();
    virtual void Unk_048(); virtual void Unk_049(); virtual void Unk_04A(); virtual void Unk_04B();
    virtual void Unk_04C(); virtual void Unk_04D(); virtual void Unk_04E(); virtual void Unk_04F();
    virtual void Unk_050(); virtual void Unk_051(); virtual void Unk_052(); virtual void Unk_053();
    virtual void Unk_054(); virtual void Unk_055(); virtual void Unk_056(); virtual void Unk_057();
    virtual void Unk_058(); virtual void Unk_059(); virtual void Unk_05A(); virtual void Unk_05B();
    virtual void Unk_05C(); virtual void Unk_05D(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void Unk_060(); virtual void Unk_061(); virtual void Unk_062(); virtual void Unk_063();
    virtual void Unk_064(); virtual void Unk_065(); virtual void Unk_066(); virtual void Unk_067();
    virtual void Unk_068();
    virtual int GetCastingType() const;
    virtual void Unk_06A();
    virtual int GetDelivery() const;
};

struct QuickReleaseLambda
{
    TESObjectREFR** m_ppRef;
    TESObjectREFR** m_ppOther;

    BSContainer::ForEachResult operator()(EnchantmentItem* apItem) const
    {
        if (apItem && apItem->GetCastingType() == 1 && apItem->GetDelivery() == 1)
            (*m_ppRef)->TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject((MagicItem*)apItem, *m_ppOther, 0);
        return BSContainer::kContinue;
    }
};

struct EnchantmentIterator
{
    EnchantmentItem** m_pCurrent;

    EnchantmentIterator(EnchantmentItem** apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const EnchantmentIterator& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    EnchantmentIterator& operator++() { ++m_pCurrent; return *this; }
    EnchantmentItem*& operator*() const { return *m_pCurrent; }
};

struct EnchantmentArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EnchantmentIterator begin() const
    {
        EnchantmentItem** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem**)allocator.data;
        return EnchantmentIterator(pResult);
    }

    EnchantmentIterator end() const
    {
        EnchantmentItem** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem**)allocator.data + base.size;
        return EnchantmentIterator(pResult);
    }

    BSContainer::ForEachResult BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(const QuickReleaseLambda& arFunctor) const;
};

BSContainer::ForEachResult EnchantmentArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(const QuickReleaseLambda& arFunctor) const
{
    EnchantmentIterator kIter = begin();
    EnchantmentIterator kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (arFunctor(*kIter) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3

// @f4 0x140fdbd10
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESBoundObject;

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An item of an inventory.  src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
struct Unknown_InventoryItem {
    TESForm* pObject;
    void* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray<uint32_t>.
struct Unknown_IndexArray {
    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The lambda's captures, all by reference: the form type looked for, the indices found and the running index.
struct Unknown_Lambda {
    const uint32_t* formType;
    Unknown_IndexArray* indices;
    uint32_t* index;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140fdbd10
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<Unknown_InventoryItem> begin()
    {
        Unknown_InventoryItem* first = nullptr;
        if (size) {
            first = static_cast<Unknown_InventoryItem*>(data);
        }
        return Unknown_Iterator<Unknown_InventoryItem>(first);
    }
    Unknown_Iterator<Unknown_InventoryItem> end()
    {
        Unknown_InventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_InventoryItem*>(data) + size;
        }
        return Unknown_Iterator<Unknown_InventoryItem>(last);
    }

    // BSTArray<BGSInventoryItem>::ForEach<lambda>  src: PC_PDB_2019 0x140fdbd10
    Unknown_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(const Unknown_Lambda& functor);
};

// Collects the index of every item whose form has the type looked for.
Unknown_Result Unknown_Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(const Unknown_Lambda& functor)
{
    for (auto& item : *this) {
        if (item.pObject && item.pObject->formType == *functor.formType) {
            functor.indices->Add(*functor.index);
        }
        ++*functor.index;
    }
    return kContinue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e

// @f4 0x140fdbdf0
namespace ns_BGSInventoryList_ForEach_lambda_e1a4d50e {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e1a4d50e(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e1a4d50e(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e1a4d50e

// @f4 0x140fdbe40
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337 {
struct Item;
struct Context;

uint32_t lambda_f0055337_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_f0055337_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337

// @f4 0x140fdbeb0
namespace ns_TESContainer_ForEachContainerObject_lambda_b4aa06fd {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A form; its type sits at 0x1a.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray of indices.
struct Unknown_Indices {
    void Add(const uint32_t& value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(value);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Unknown_Stack {
    void* vtable;
    uint32_t refCount;
    void* next;
    void* extra;
    uint32_t count;
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Unknown_Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// What the inner visit captures: the form type looked for, the array collecting the indices and the running index.
struct Unknown_Match {
    const uint32_t& formType;
    Unknown_Indices& indices;
    uint32_t& index;
};

// Records the index of the item when its object has the form type; counts the item either way.
inline void Visit(const BGSInventoryItem& item, Unknown_Match& match)
{
    if (item.pObject && item.pObject->cFormType == match.formType) {
        match.indices.Add(match.index);
    }
    ++match.index;
}

// What the visit captures: the item to fill and the inner visit.
struct Unknown_Visit {
    BGSInventoryItem& item;
    Unknown_Match& match;
};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult ForEachContainerObject(const Unknown_Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and records the
// index of each entry whose object has the form type.  src: PC_PDB_2019 0x140fdbeb0
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const Unknown_Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Visit(arFunc.item, arFunc.match);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b4aa06fd

// @f4 0x140fdd010
namespace ns_BSTArray_dtor_Projectile {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Projectile();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::BSTArray_dtor_Projectile()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Projectile

// @f4 0x140fdd050
namespace ns_BSTArray_dtor_Projectile_2 {
// src: reasoned name unknown; kept as the placeholder.

// The handle reference count of a projectile.
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

struct Projectile {
    uint8_t unk00[0x20];
    HandleRefObject HandleRefs;
};

// A counted reference to a projectile.
struct ProjectilePointer {
    Projectile* pObject;

    ~ProjectilePointer()
    {
        if (pObject)
            pObject->HandleRefs.DecRefCount();
    }
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// An array of projectile references.
struct ProjectileArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Projectile_2();
};

// Releases every reference, frees the block and destroys the bases.
void ProjectileArray::BSTArray_dtor_Projectile_2()
{
    ProjectilePointer* pItems = static_cast<ProjectilePointer*>(data);
    if (pItems) {
        if (size) {
            for (size_t i = size; i; --i, ++pItems)
                pItems->~ProjectilePointer();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Projectile_2

// @f4 0x140fdd0d0
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor {
// An intrusively reference-counted object; slot 1 is the deleting virtual.
// src: reasoned name
struct RefCounted {
    virtual void Unknown00();
    virtual void DeleteThis();
    long count;  // +0x08
};

// One stored element of the array.  src: reasoned name
struct StoredElement {
    intptr_t key;         // +0x00
    char pad08[8];
    RefCounted* first;    // +0x10
    char pad18[0x10];
    RefCounted* second;   // +0x28
    char pad30[0x30];
};

// The array that owns the elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
    uint32_t pad14;
};

// Destroys the element's payload.  src: reasoned name
extern "C" void bhkCollisionQuery_CancelQuery(StoredElement* element);

// Rewinds the array's element count.  src: BSTArray
extern "C" void BSTArrayBase_dtor(uint32_t* size);

// Destroys the allocator part.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Releases every stored element and frees the array's block.  src: reasoned name
void BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor(ElementArray* self)
{
    if (self->allocator.data != NULL)
    {
        uint32_t count = self->size;
        if (count != 0)
        {
            StoredElement* element = reinterpret_cast<StoredElement*>(
                static_cast<char*>(self->allocator.data) + 0x18);

            size_t remaining = count;
            do
            {
                if (element->key != -1)
                    bhkCollisionQuery_CancelQuery(element);

                RefCounted* second = element->second;
                if (second != NULL)
                {
                    long refs = _InterlockedDecrement(&second->count);
                    if (refs == 0)
                        second->DeleteThis();
                }

                RefCounted* first = element->first;
                if (first != NULL)
                {
                    long refs = _InterlockedDecrement(&first->count);
                    if (refs == 0)
                        first->DeleteThis();
                }

                element = reinterpret_cast<StoredElement*>(
                    reinterpret_cast<char*>(element) + 0x60);
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(&self->allocator);
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor

// @f4 0x140fdd170
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor {
struct Projectile_WobbleControl;  // Projectile::WobbleControl
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Projectile_WobbleControlArray::BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor

// @f4 0x140fdd210
namespace ns_BSTEventSource_InventoryKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_dtor

// @f4 0x140fdd2b0
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ProjectileBeginUpdateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_dtor

// @f4 0x140fdd5b0
namespace ns_ApplyTypedDamageFunctor_operator_call {
extern "C" float EffectItem_GetMagnitude(void* self);
extern "C" void TESObjectREFR_DamageObject_BGSDamageType_float_bool(void* self, void* a, float f, int c);

struct Cls {
    uint8_t unk00[0x10];
    void* f10;
};

struct Cls_arg {
    uint8_t unk00[0x10];
    uint8_t* f10;
};

extern "C" int ApplyTypedDamageFunctor_operator_call(Cls* self, Cls_arg* arg)
{
    if (arg != nullptr) {
        uint8_t* p = arg->f10;
        if (*reinterpret_cast<int*>(p + 0xd0) == 0x2d) {
            void* rbx = *reinterpret_cast<void**>(p + 0x78);
            float f = EffectItem_GetMagnitude(arg);
            TESObjectREFR_DamageObject_BGSDamageType_float_bool(self->f10, rbx, f, 0);
        }
    }
    return 1;
}
}   // namespace ns_ApplyTypedDamageFunctor_operator_call

// @f4 0x140fdd680
namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    RefCounted* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted* base = reinterpret_cast<RefCounted*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile

// @f4 0x140fdd700
namespace ns_ApplyTypedDamageFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVApplyTypedDamageFunctor@?A0x3b4f66ec@@; in an anonymous namespace in the original)
class ApplyTypedDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~ApplyTypedDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ApplyTypedDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ApplyTypedDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ApplyTypedDamageFunctor::~ApplyTypedDamageFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ApplyTypedDamageFunctor_scalar_deleting_dtor

// @f4 0x140fdd750
namespace ns_BSClonePools_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSClonePools_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSClonePools_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSClonePools_dtor(apArg1, apArg2);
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
}   // namespace ns_BSClonePools_scalar_deleting_dtor

// @f4 0x140fdd7b0
namespace ns_HealthDamageFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVHealthDamageFunctor@@)
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~HealthDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HealthDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HealthDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HealthDamageFunctor::~HealthDamageFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_HealthDamageFunctor_scalar_deleting_dtor

// @f4 0x140fdd800
namespace ns_Projectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Projectile;

void Projectile_dtor(Projectile* object);  // Projectile's destructor

// src: RTTI (slot 0 of Projectile's vtable, .?AVProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Projectile* object, unsigned int flags)
{
    Projectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Projectile_scalar_deleting_dtor

// @f4 0x140fdd860
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInventoryKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::Add(BSTEventSinkInventoryKill_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryKill_Event**>(data)[index]) BSTEventSinkInventoryKill_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140fdd8c0
namespace ns_BSTArray_Add_BSTEventSink_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkProjectileBeginUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::Add(BSTEventSinkProjectileBeginUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(data)[index]) BSTEventSinkProjectileBeginUpdateEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_ProjectileBeginUpdateEvent

// @f4 0x140fdd920
namespace ns_BSTArray_Add_Projectile_2 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_Add_Projectile_2(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Projectile_2

// @f4 0x140fdd990
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_Projectile(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSize60(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_Projectile(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Add

// @f4 0x140fdd9f0
namespace ns_BSTArray_AddUninitialized_Projectile {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Projectile

// @f4 0x140fdda30
namespace ns_BSTArray_AddUninitialized_Projectile_2 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Projectile_2

// @f4 0x140fdda70
namespace ns_BSTArray_AddUninitialized_Projectile_3 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Projectile_3

// @f4 0x140fddab0
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_AddUninitialized {
struct Projectile_ImpactData;  // Projectile::ImpactData

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_ImpactDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(Projectile::ImpactData) */);
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140fddaf0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_AddUninitialized {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_WobbleControlArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140fddb30
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140fddb60
namespace ns_BSTArray_Clear_Projectile {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Projectile

// @f4 0x140fddb90
namespace ns_BSTArray_Clear_Projectile_2 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_Clear_Projectile(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_Clear_Projectile(bool a_freeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace ns_BSTArray_Clear_Projectile_2

// @f4 0x140fddc20
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Clear {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Projectile_WobbleControlArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Clear

// @f4 0x140fddc50
namespace ns_BSTArray_ConstructDefaultItems_Projectile {
extern "C" const float NiPoint3_ZERO_2;
extern "C" const float NiPoint3_ZERO_y;
extern "C" const float NiPoint3_ZERO_z;
extern "C" const uint32_t BSUntypedPointerHandle_21_5_hNull;

namespace bst_cdi {
struct Vec3 {
    float x, y, z;
    __forceinline Vec3() : x(NiPoint3_ZERO_2), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};
struct HandleVal {
    uint32_t v;
    __forceinline HandleVal() : v(BSUntypedPointerHandle_21_5_hNull) {}
};
struct Elem {
    Vec3 v00;
    Vec3 v0c;
    uint64_t f18;
    HandleVal f20;
    uint32_t f24;
    uint64_t f28;
    uint64_t f30;
    uint32_t f38;
    uint32_t f3c;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    __forceinline Elem()
        : f18(static_cast<uint64_t>(-1))
        , f20()
        , f28(0)
        , f30(0)
        , f38(0xffffffffu)
        , f3c(0)
        , f40(0)
        , f48(0)
        , f50(0xffffffffu)
        , f54(0)
        , f58(0) {}
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_Projectile(bst_cdi::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_Projectile

// @f4 0x140fddd10
namespace ns_Projectile_Manager_ContainsProjectile {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }

    // The index of the first element equal to the item, or 0xFFFFFFFF.
    uint32_t Find(void* const& item)
    {
        uint32_t result = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }
};

// Three lists of the same kind of item.
struct TripleList {
    bool Projectile_Manager_ContainsProjectile(void* item);

    uint64_t unk00;
    PointerArray first;
    PointerArray second;
    PointerArray third;
};

// Whether the item is in any of the three lists.
bool TripleList::Projectile_Manager_ContainsProjectile(void* item)
{
    return first.Find(item) != 0xFFFFFFFF || second.Find(item) != 0xFFFFFFFF || third.Find(item) != 0xFFFFFFFF;
}
}   // namespace ns_Projectile_Manager_ContainsProjectile

// @f4 0x140fdddc0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Create {
extern uint8_t BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
void* BSClonePools_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_BSClonePools_Create(void) {
    return BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Create

// @f4 0x140fdddd0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy {
void BSClonePools_dtor();

void BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy(void)
{
    BSClonePools_dtor();
    return;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy

// @f4 0x140fddde0
namespace ns_BSTArray_DestructItems_Projectile {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Projectile()
{
}
}   // namespace ns_BSTArray_DestructItems_Projectile

// @f4 0x140fdddf0
namespace ns_BSTArray_DestructItems_Projectile_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Projectile_2()
{
}
}   // namespace ns_BSTArray_DestructItems_Projectile_2

// @f4 0x140fdde00
namespace ns_BSTArray_DestructItems_Projectile_3 {
// BSTArray_DestructItems_Projectile_3: destroys a_count reference pointers starting at a_first (dropping each
// reference).

struct RangeHandleRef
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct RangeReference
{
    unsigned char pad00[0x20];
    RangeHandleRef handleRef;
};

struct ReferencePtrArray
{
    void BSTArray_DestructItems_Projectile_3(unsigned int a_first, unsigned int a_count);

    RangeReference** data;
};

void ReferencePtrArray::BSTArray_DestructItems_Projectile_3(unsigned int a_first, unsigned int a_count)
{
    RangeReference** entry = &data[a_first];
    for (unsigned int i = 0; i < a_count; ++i, ++entry) {
        RangeReference* reference = *entry;
        if (reference) {
            RangeHandleRef* ref = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_Projectile_3

// @f4 0x140fddf50
namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_51;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_51)
        BSTSingletonSDMBase_pinstanceS_51 = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140fddf80
namespace ns_BSTSingletonSDMBase_InitSDM_Projectile {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_51;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Projectile()
{
    if (!BSTSingletonSDMBase_pinstanceS_51)
        BSTSingletonSDMBase_pinstanceS_51 = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Projectile

// @f4 0x140fddfb0
namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_51;

void BSClonePools_dtor(void* object);

// Releases BSTSingletonSDMBase_pinstanceS_51 through BSClonePools_dtor and clears it.
void BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_51)
    {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_51);
        BSTSingletonSDMBase_pinstanceS_51 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140fddfe0
namespace ns_BSTSingletonSDMBase_KillSDM_Projectile {
extern void* BSTSingletonSDMBase_pinstanceS_51;
void BSClonePools_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Projectile()
{
    if (BSTSingletonSDMBase_pinstanceS_51 != 0)
    {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_51);
        BSTSingletonSDMBase_pinstanceS_51 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Projectile

// @f4 0x140fde010
namespace ns_BSTArray_MoveItems_Projectile {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryKill_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Projectile

// @f4 0x140fde040
namespace ns_BSTArray_MoveItems_Projectile_2 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_Projectile_2

// @f4 0x140fde070
namespace ns_BSTArray_MoveItems_Projectile_3 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Projectile_3

// @f4 0x140fde0a0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_MoveItems {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Projectile_WobbleControlArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_MoveItems

// @f4 0x140fde0d0
namespace ns_BSTEventSource_InventoryKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_InventoryKill_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InventoryKill_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_Notify

// @f4 0x140fde3d0
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ProjectileBeginUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ProjectileBeginUpdateEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_Notify

// @f4 0x140fde780
namespace ns_BSTEventSource_InventoryKill_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_RegisterSink

// @f4 0x140fde930
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink

// @f4 0x140fdeae0
namespace ns_BSTArray_Remove_Projectile {
struct RefInner {
    virtual void V0();
    virtual void DeleteThis();
    long refCount;
};

struct Ref {
    uint8_t unk00[0x20];
    RefInner inner;
};

struct Arr {
    Ref** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140fdeae0
void BSTArray_Remove_Projectile(Arr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Ref** it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    Ref* p = *it;
                    if (p) {
                        RefInner* r = &p->inner;
                        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
                            r->DeleteThis();
                        }
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref* p = *it;
            if (p) {
                RefInner* r = &p->inner;
                if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
                    r->DeleteThis();
                }
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Ref*));
    arr->base.size -= count;
}
}   // namespace ns_BSTArray_Remove_Projectile

// @f4 0x140fdebe0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove {
// A dynamic array of 64-byte elements: the heap block followed by the element count.
struct LargeArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove(LargeArray* array, uint32_t first, uint32_t count)
{
    if (count == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, first, first + count,
                              array->base.size - first - count, 0x40);
        array->base.size -= count;
    }
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove

// @f4 0x140fdec40
namespace ns_BSTArray_RemoveAt_Projectile {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Remove_Projectile(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveAt_Projectile(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveAt_Projectile(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove_Projectile(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_Projectile

// @f4 0x140fdecb0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveAt {
namespace Projectile {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class WobbleControl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fdecb0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Projectile::WobbleControl>);
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140fded50
namespace ns_BSTArray_RemoveFast_Projectile {
void BSTArray_RemoveFast_Projectile(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_Projectile

// @f4 0x140fdedb0
namespace ns_BSTArray_RemoveFast_Projectile_2 {
void BSTArray_RemoveFast_Projectile_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_Projectile_2

// @f4 0x140fdee10
namespace ns_BSTArray_RemoveFast_Projectile_3 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_Projectile_4(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_Projectile_3(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_Projectile_3(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_Projectile_4(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_Projectile_3

// @f4 0x140fdee80
namespace ns_BSTArray_RemoveFast_Projectile_4 {
// BSTArray_RemoveFast_Projectile_4: removes a run of counted reference pointers from an array without keeping the order: each pointer
// in the run is destroyed (releasing its reference), the gap is filled from the end of the array (as many elements
// as the run has, or the tail after it when that is shorter), and the size drops by the run's length. References keep
// their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the count in the low 10 bits). The array uses
// include/BSTArray.h; the pointer and the reference are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

// A pointer that holds one reference to a reference object.
class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

struct ReferencePointerArray
{
    void BSTArray_RemoveFast_Projectile_4(uint32_t index, uint32_t count);

    ReferencePointer* data() { return static_cast<ReferencePointer*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ReferencePointerArray::BSTArray_RemoveFast_Projectile_4(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    ReferencePointer* elements = data() + index;
    for (uint32_t i = 0; i < count; ++i)
        elements[i].~ReferencePointer();
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(ReferencePointer));
    base.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Projectile_4

// @f4 0x140fdef40
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_Projectile_WobbleControl {
typedef std::aligned_storage<0x40, 8>::type ArrayEntry;

struct ArrayIterator {
    ArrayEntry* entry;

    explicit ArrayIterator(ArrayEntry* value) : entry(value) {}
    ArrayIterator(const ArrayIterator& other) : entry(other.entry) {}
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t IndexOf(ArrayIterator position)
    {
        return static_cast<uint32_t>(position.entry - entries);
    }

    ArrayIterator BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_Projectile_WobbleControl(const ArrayIterator& position);
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

ArrayIterator EntryArray::BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_Projectile_WobbleControl(const ArrayIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t removed = 1;
    const uint32_t trailingCount = count - index - removed;
    const uint32_t moveCount = trailingCount < removed ? trailingCount : removed;
    BSTArrayBase_MoveItems(&count, entries, index, count - moveCount, moveCount, sizeof(ArrayEntry));
    if (!--count)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_Projectile_WobbleControl

// @f4 0x140fdefd0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 64);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x140fdf040
namespace ns_BSTArray_SetAllocSize_Projectile {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_Projectile(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_Projectile(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_Projectile

// @f4 0x140fdf0f0
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize {
// A collision query result handle; -1 means "no query".  // src: CommonLibF4
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 data;  // 0x00
};

// An object held by a refcounted pointer: vtable, refcount at 0x08.  // src: CommonLibF4
class NiRefCounted
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08, frees the object once the last reference is gone

    long refCount;              // 0x08
};

// BSTArray<T, Allocator>: the allocator's block, then the element count.  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

namespace Projectile
{
    // One impact recorded by a projectile.  // src: CommonLibF4
    struct ImpactData
    {
        float location[3];                               // 0x00
        float normal[3];                                 // 0x0C
        bhkCollisionQueryResultHandle impactDecalQuery;  // 0x18
        unsigned int collidee;                           // 0x20
        NiRefCounted* collisionObject;                   // 0x28
        void* materialType;                              // 0x30
        int damageLimb;                                  // 0x38
        int collisionLayer;                              // 0x3C
        NiRefCounted* closestBone;                       // 0x40
        int resultOverride;                              // 0x48
        float decalSize;                                 // 0x4C
        unsigned int collisionShapeKey;                  // 0x50
        short targetWorldObjectCount;                    // 0x54
        short targetWorldObjectIndex;                    // 0x56
        bool processed;                                  // 0x58
        bool spellCast;                                  // 0x59
        bool effectSpawned;                              // 0x5A
        bool backface;                                   // 0x5B
    };
}

// What Projectile::ImpactData releases when it is destroyed, seen from its collision query handle:
// the handle itself, then the two refcounted pointers. One element is 0x60 bytes.
// src: CommonLibF4
struct ImpactDataRelease
{
    bhkCollisionQueryResultHandle impactDecalQuery;  // ImpactData + 0x18
    unsigned int collidee;                           // ImpactData + 0x20
    unsigned int pad0C;                              // ImpactData + 0x24
    NiRefCounted* collisionObject;                   // ImpactData + 0x28
    unsigned __int64 pad18[2];                        // ImpactData + 0x30
    NiRefCounted* closestBone;                       // ImpactData + 0x40
    unsigned __int64 pad30[6];                        // ImpactData + 0x48
};

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int count, unsigned int itemSize);

// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int minCount, unsigned int frontCount,
                              unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PC_PDB_2019
extern "C" void BSTArray_ConstructDefaultItems_Projectile(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
extern "C" void BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// bhkCollisionQuery::CancelQuery  // src: PC_PDB_2019
extern "C" void bhkCollisionQuery_CancelQuery(bhkCollisionQueryResultHandle* handle);

// src: PC_PDB_2019 0x140fdf0f0
template <>
bool BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    BSTArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                ImpactDataRelease* release = reinterpret_cast<ImpactDataRelease*>(
                    &static_cast<Projectile::ImpactData*>(array->data)->impactDecalQuery);
                __int64 remaining = existingSize;
                do
                {
                    if (release->impactDecalQuery.data != 0xFFFFFFFFFFFFFFFFui64)
                        bhkCollisionQuery_CancelQuery(&release->impactDecalQuery);

                    NiRefCounted* closestBone = release->closestBone;
                    if (closestBone != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&closestBone->refCount);
                        if (newRefCount == 0)
                            closestBone->DeleteThis();
                    }

                    NiRefCounted* collisionObject = release->collisionObject;
                    if (collisionObject != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&collisionObject->refCount);
                        if (newRefCount == 0)
                            collisionObject->DeleteThis();
                    }

                    ++release;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x60);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x60);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_ConstructDefaultItems_Projectile(array, current, aiNewSize - current);
            }
            else if (aiNewSize < current)
            {
                BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems(array, aiNewSize, current - aiNewSize);
            }
            else
            {
                BSTArray_ConstructDefaultItems_Projectile(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize

// @f4 0x140fdf230
namespace ns_BSTEventSource_InventoryKill_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Projectile(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_InventoryKill_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_Projectile(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_UnregisterSink

// @f4 0x140fdf3d0
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Projectile_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_Projectile_2(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink

// @f4 0x142ab5b80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile

// @f4 0x142ab5bb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Projectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Projectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Projectile

// @f4 0x142ab5bc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile

// @f4 0x142ab5bd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_2();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_2

// @f4 0x142ab5be0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_3();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_3

// @f4 0x142ab5bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_4();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_4

// @f4 0x142ab5c00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_5();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_5

// @f4 0x142ab5c10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_6();

void init_BSResource_StreamerTraits_MaxKeyValue_Projectile_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Projectile_6

// @f4 0x142ab5d70
namespace ns_init_Projectile_spAtLargeCachedShapeS {
void atexit_atonexit(void (*)());
void atexit_Projectile_spAtLargeCachedShapeS();

void init_Projectile_spAtLargeCachedShapeS()
{
    atexit_atonexit(atexit_Projectile_spAtLargeCachedShapeS);
}
}   // namespace ns_init_Projectile_spAtLargeCachedShapeS

// @f4 0x142ab5d80
namespace ns_init_Projectile_spPreCachedShape1S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape1S();

void init_Projectile_spPreCachedShape1S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape1S);
}
}   // namespace ns_init_Projectile_spPreCachedShape1S

// @f4 0x142ab5d90
namespace ns_init_Projectile_spPreCachedShape2S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape2S();

void init_Projectile_spPreCachedShape2S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape2S);
}
}   // namespace ns_init_Projectile_spPreCachedShape2S

// @f4 0x142ab5da0
namespace ns_init_Projectile_spPreCachedShape3S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape3S();

void init_Projectile_spPreCachedShape3S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape3S);
}
}   // namespace ns_init_Projectile_spPreCachedShape3S

// @f4 0x142ab5db0
namespace ns_init_DEG_15_Projectile {
extern float DEG_1_Projectile;
extern float DEG_15_Projectile;

// Derives one global setting from another at startup.
void init_DEG_15_Projectile()
{
    DEG_15_Projectile = DEG_1_Projectile * 15.0f;
}
}   // namespace ns_init_DEG_15_Projectile

// @f4 0x142ab5dd0
namespace ns_init_DEG_1_Projectile {
extern float DEG_TO_RAD_Projectile;
extern float DEG_1_Projectile;

void init_DEG_1_Projectile()
{
    DEG_1_Projectile = DEG_TO_RAD_Projectile;
}
}   // namespace ns_init_DEG_1_Projectile

// @f4 0x142ab5df0
namespace ns_init_DEG_360_Projectile {
extern float DEG_1_Projectile;
extern float DEG_360_Projectile;

// Derives one global setting from another at startup.
void init_DEG_360_Projectile()
{
    DEG_360_Projectile = DEG_1_Projectile * 360.0f;
}
}   // namespace ns_init_DEG_360_Projectile

// @f4 0x142ab5e10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Projectile {
extern unsigned char EmptyIdentifierSC_Projectile[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Projectile()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Projectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Projectile

// @f4 0x142ab5e20
namespace ns_init_ProjectilePowerStr {
class BSFixedString;

extern BSFixedString ProjectilePowerStr;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ProjectilePowerStr();

// src: The initializer's string literal supplies the name.
void InitializeIProjectilePowerFixedString()
{
    BSFixedString_ctor_char(&ProjectilePowerStr, "iProjectilePower");
    atexit_atonexit(atexit_ProjectilePowerStr);
}
}   // namespace ns_init_ProjectilePowerStr

// @f4 0x142ab5e50
namespace ns_init_ProjectilePowerStrFloat {
class BSFixedString;

extern BSFixedString ProjectilePowerStrFloat;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ProjectilePowerStrFloat();

// src: The initializer's string literal supplies the name.
void InitializeFProjectilePowerFixedString()
{
    BSFixedString_ctor_char(&ProjectilePowerStrFloat, "fProjectilePower");
    atexit_atonexit(atexit_ProjectilePowerStrFloat);
}
}   // namespace ns_init_ProjectilePowerStrFloat

// @f4 0x142ab5f40
namespace ns_init_cImpactDecalMaxResults {
struct RegistrationEntry;

struct Registry
{
    virtual void Reset();
    virtual void Register(const RegistrationEntry* entry);
};

extern __declspec(thread) int32_t etMemContextS_2;
extern Registry* SettingT_INISettingCollection_pCollection;
extern RegistrationEntry cImpactDecalMaxResults_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_cImpactDecalMaxResults();
int atexit_atonexit(void (*cleanup)());

struct AllocationContext
{
    int32_t* active;
    int32_t previous;

    void Enter(int32_t selected)
    {
        active = &etMemContextS_2;
        previous = etMemContextS_2;
        etMemContextS_2 = selected;
    }

    void Leave()
    {
        *active = previous;
    }
};

void init_cImpactDecalMaxResults()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&cImpactDecalMaxResults_2);
    context.Leave();
    atexit_atonexit(atexit_cImpactDecalMaxResults);
}
}   // namespace ns_init_cImpactDecalMaxResults

// @f4 0x142ab5fa0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Projectile {
extern float fHk2BSScaleSC_Projectile;
extern float fBS2HkScaleSC_Projectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Projectile()
{
    fBS2HkScaleSC_Projectile = 1.0f / fHk2BSScaleSC_Projectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Projectile

// @f4 0x142ab5fc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile {
extern float DEG_15_Projectile;
extern float fMaxAngleToConsiderForwardC_Projectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile()
{
    fMaxAngleToConsiderForwardC_Projectile = DEG_15_Projectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile

// @f4 0x142ab5fe0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile {
extern float DEG_15_Projectile;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile = DEG_15_Projectile;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile

// @f4 0x142be8bb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile

// @f4 0x142be8c10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile

// @f4 0x142be8c20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_2

// @f4 0x142be8c30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_3

// @f4 0x142be8c40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_4

// @f4 0x142be8c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_5

// @f4 0x142be8c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Projectile_6

// @f4 0x142be8c70
namespace ns_atexit_Projectile_fMostCommonRadius1S {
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
extern void* Projectile_fMostCommonRadius1S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius1:Combat" (the key of the setting at Projectile_fMostCommonRadius1S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius1_Combat()
{
	Projectile_fMostCommonRadius1S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius1S));
	Setting_dtor(&Projectile_fMostCommonRadius1S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius1S

// @f4 0x142be8cb0
namespace ns_atexit_Projectile_fMostCommonRadius2S {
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
extern void* Projectile_fMostCommonRadius2S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius2:Combat" (the key of the setting at Projectile_fMostCommonRadius2S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius2_Combat()
{
	Projectile_fMostCommonRadius2S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius2S));
	Setting_dtor(&Projectile_fMostCommonRadius2S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius2S

// @f4 0x142be8cf0
namespace ns_atexit_Projectile_fMostCommonRadius3S {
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
extern void* Projectile_fMostCommonRadius3S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius3:Combat" (the key of the setting at Projectile_fMostCommonRadius3S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius3_Combat()
{
	Projectile_fMostCommonRadius3S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius3S));
	Setting_dtor(&Projectile_fMostCommonRadius3S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius3S

// @f4 0x142be8d30
namespace ns_atexit_Projectile_spAtLargeCachedShapeS {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* Projectile_spAtLargeCachedShapeS;

// Releases the reference held at 0x145ad6f30 and clears it.
void atexit_Projectile_spAtLargeCachedShapeS()
{
    if (Projectile_spAtLargeCachedShapeS) {
        Projectile_spAtLargeCachedShapeS->RemoveReference();
    }
    Projectile_spAtLargeCachedShapeS = 0;
}
}   // namespace ns_atexit_Projectile_spAtLargeCachedShapeS

// @f4 0x142be8d90
namespace ns_atexit_Projectile_spPreCachedShape1S {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* Projectile_spPreCachedShape1S;

// Releases the reference held at 0x145ad6f18 and clears it.
void atexit_Projectile_spPreCachedShape1S()
{
    if (Projectile_spPreCachedShape1S) {
        Projectile_spPreCachedShape1S->RemoveReference();
    }
    Projectile_spPreCachedShape1S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape1S

// @f4 0x142be8df0
namespace ns_atexit_Projectile_spPreCachedShape2S {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* Projectile_spPreCachedShape2S;

// Releases the reference held at 0x145ad6f20 and clears it.
void atexit_Projectile_spPreCachedShape2S()
{
    if (Projectile_spPreCachedShape2S) {
        Projectile_spPreCachedShape2S->RemoveReference();
    }
    Projectile_spPreCachedShape2S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape2S

// @f4 0x142be8e50
namespace ns_atexit_Projectile_spPreCachedShape3S {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* Projectile_spPreCachedShape3S;

// Releases the reference held at 0x145ad6f28 and clears it.
void atexit_Projectile_spPreCachedShape3S()
{
    if (Projectile_spPreCachedShape3S) {
        Projectile_spPreCachedShape3S->RemoveReference();
    }
    Projectile_spPreCachedShape3S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape3S

// @f4 0x142be8eb0
namespace ns_atexit_ProjectilePowerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectilePowerStr;
void BSFixedString_dtor(void *object);

void atexit_ProjectilePowerStr() { BSFixedString_dtor(&ProjectilePowerStr); }
}   // namespace ns_atexit_ProjectilePowerStr

// @f4 0x142be8ec0
namespace ns_atexit_ProjectilePowerStrFloat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectilePowerStrFloat;
void BSFixedString_dtor(void *object);

void atexit_ProjectilePowerStrFloat() { BSFixedString_dtor(&ProjectilePowerStrFloat); }
}   // namespace ns_atexit_ProjectilePowerStrFloat

// @f4 0x142be8f50
namespace ns_atexit_cImpactDecalMaxResults {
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
extern void* cImpactDecalMaxResults_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "cImpactDecalMaxResults:Combat" (the key of the setting at cImpactDecalMaxResults_2)
void DestroyINISetting_cImpactDecalMaxResults_Combat()
{
	cImpactDecalMaxResults_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&cImpactDecalMaxResults_2));
	Setting_dtor(&cImpactDecalMaxResults_2);
}
}   // namespace ns_atexit_cImpactDecalMaxResults

// @f4 0x142be8f90
namespace ns_atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Projectile(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Projectile;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Projectile;
extern ElementArray evtSource_pSinksA_pBuffer_Projectile;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Projectile(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Projectile);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Projectile);
    DestroyArray(&evtSource_pSinksA_pBuffer_Projectile);
}
}   // namespace ns_atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource
