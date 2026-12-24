// Functions of game/ai/combat/CombatTargetSelector in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>

// @f4 0x1410a29e0
namespace ns_CombatTargetSelector_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatTargetSelector_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatTargetSelector_lambda_3917b636_operator_call

// @f4 0x1410a2a30
namespace ns_CombatTargetSelector_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_4b841932_operator_call

// @f4 0x1410a2a80
namespace ns_CombatTargetSelector_ctor {
// CombatTargetSelector constructor: an NiRefObject base construction followed by the derived setup.
// src: RTTI (vtable symbols ??_7NiRefObject@@6B@ and ??_7CombatTargetSelector@@6B@)

extern "C" void CombatController_AddTargetSelector(void* owner, void* value);
extern "C" long NiRefObject_ms_uiObjects;
extern "C" char NiRefObject_vftable;
extern "C" char CombatTargetSelector_vftable;

// Install a vtable pointer for an object and keep its address for the registration that follows.
inline void SetVTable(void* volatile* slot, void* vt, void* self) {
    *slot = vt;
    (void)self;
}

struct CombatTargetSelector {
    void* volatile vtable;
    long refCount;
    void* volatile field10;
    volatile int field18;
    volatile int field1C;
    volatile int field20;

    CombatTargetSelector(void* arg, int value);
};

CombatTargetSelector::CombatTargetSelector(void* arg, int value) {
    vtable = (void*)&NiRefObject_vftable;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    field10 = arg;
    SetVTable(&vtable, (void*)&CombatTargetSelector_vftable, this);
    field18 = 0;
    field1C = value;
    field20 = 1;
    CombatController_AddTargetSelector(field10, this);
}
}   // namespace ns_CombatTargetSelector_ctor

// @f4 0x1410a2ae0
namespace ns_CombatTargetSelector_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelector_dtor(SelectorData* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelector_dtor

// @f4 0x1410a2b20
namespace ns_CombatTargetSelector_Update {
// Does nothing (an empty override or callback).
void CombatTargetSelector_Update()
{
}
}   // namespace ns_CombatTargetSelector_Update

// @f4 0x1410a2b30
namespace ns_CombatTargetSelector_IsValidTarget {
// Stand-in types for the objects this check walks.  Field offsets mirror their use in the game.
struct SourceInner {
    char pad00[0x40];
    void* unk40;
};

struct Source {
    char pad00[0x2d0];
    uint32_t flags2d0;
    char pad_d4[0x328 - 0x2d4];
    SourceInner* unk328;
};

struct TargetVTable {
    char pad00[0x3f0];
    bool (*canMatch)(struct Target*);
};

struct Target {
    TargetVTable* vtable;
};

extern bool bEncounterZoneTargetRestrict_uValue_str;

bool CombatGroup_CheckTargetValid(void* p);
void* TESObjectREFR_GetSpace(void* p);
void* TESObjectREFR_GetLocationEncounterZone(Target* p);
bool CombatUtilities_CheckEncounterZoneBoundary(Source* s, void* p);

bool CombatTargetSelector_IsValidTarget(Source* src, Target* target)
{
    if (target) {
        SourceInner* inner = src->unk328;
        void* arg = inner->unk40;
        if (CombatGroup_CheckTargetValid(arg)) {
            if (bEncounterZoneTargetRestrict_uValue_str) {
                void* left = TESObjectREFR_GetSpace(src);
                void* right = TESObjectREFR_GetSpace(target);
                if (left != right && !CombatUtilities_CheckEncounterZoneBoundary(src, TESObjectREFR_GetLocationEncounterZone(target)))
                    return false;
            }
            unsigned char bit = (unsigned char)(src->flags2d0 >> 26);
            if ((bit & 1) && target->vtable->canMatch(target))
                return false;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatTargetSelector_IsValidTarget

// @f4 0x1410a2be0
namespace ns_CombatTargetSelector_SaveGame {
// src: PC_PDB_2019 0x1410a2be0

class Actor;
class TESForm;
class HandleManager;
class CombatController;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

class NiRefObject {
public:
    virtual void ReleaseRef() throw();
    virtual void DecRef() throw();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiFlags) throw();
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatTargetSelector : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    CombatController* pCombatController;
    ActorPtrHandle hTarget;
    enum PRIORITY { PRIORITY_None = 0 } ePriority;
    CombatFlagsT<int> Flags;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1410a2be0
void CombatTargetSelector::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hTarget;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatTargetSelector_SaveGame

// @f4 0x1410a2c90
namespace ns_CombatTargetSelector_LoadGame {
class BGSLoadFormBuffer;

struct SavedTargetData {
    uint8_t unknown00[0x10];
    void* cachedTarget;
    uint32_t targetFormID;
    uint32_t value1C;
    uint8_t value20[8];
};

void CombatObjectT_LoadGame_CombatObject(SavedTargetData* data, BGSLoadFormBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadFormBuffer* buffer, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void CombatFlagsT_int_LoadGame(void* field, BGSLoadFormBuffer* buffer);

// src: reasoned name (loads the saved fields after the base data: clears the cached target, reads its form id, a
// 32-bit value and the trailing member)
void CombatTargetSelector_LoadGame(SavedTargetData* data, BGSLoadFormBuffer* buffer)
{
    CombatObjectT_LoadGame_CombatObject(data, buffer);
    data->cachedTarget = nullptr;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &data->targetFormID);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &data->value1C, 4, 4);
    CombatFlagsT_int_LoadGame(data->value20, buffer);
}
}   // namespace ns_CombatTargetSelector_LoadGame

// @f4 0x1410a2cf0
namespace ns_CombatTargetSelector_FinishLoadGame {
// Does nothing (an empty override or callback).
void CombatTargetSelector_FinishLoadGame()
{
}
}   // namespace ns_CombatTargetSelector_FinishLoadGame

// @f4 0x1410a2d00
namespace ns_CombatTargetSelector_GetObjectType {
extern uint32_t CombatTargetSelector_GetClassType_local_static_guard, CombatTargetSelector_GetClassType_uiclassType;
extern const char str_CombatTargetSelector[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetObjectType() {
    if (!(CombatTargetSelector_GetClassType_local_static_guard & 1)) {
        CombatTargetSelector_GetClassType_local_static_guard |= 1;
        return CombatTargetSelector_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelector);
    }
    return CombatTargetSelector_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelector_GetObjectType

// @f4 0x1410a2d40
namespace ns_CombatTargetSelectorStandard_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatTargetSelector_vftable[];
extern unsigned char CombatTargetSelectorStandard_vftable[];
void CombatEventSource_Register(void*, int, void*);
void CombatController_AddTargetSelector(void*, void*, int);
void CombatPtr_ctor(void*, void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard();

void* CombatTargetSelectorStandard_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m10 = apArg2;
    (&apArg1->m0)[0] = CombatTargetSelector_vftable;
    apArg1->m18 = 0;
    apArg1->m1c = apArg3;
    apArg1->m20 = 1;
    CombatController_AddTargetSelector((&apArg1->m10)[0], apArg1, apArg3);
    (&apArg1->m0)[0] = CombatTargetSelectorStandard_vftable;
    apArg1->m28 = 0xff7fffff;
    apArg1->m2c = 0xff7fffff;
    CombatPtr_ctor(&tmp, apArg1);
    void* value = apArg1->m10;
    tmp.m10 = (void*)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
    CombatEventSource_Register(value, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &tmp);
    return apArg1;
}
}   // namespace ns_CombatTargetSelectorStandard_ctor

// @f4 0x1410a2de0
namespace ns_CombatTargetSelectorStandard_dtor {
extern "C" void* CombatTargetSelectorStandard_vftable;
extern "C" void* CombatTargetSelector_vftable;
extern "C" int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatTargetSelectorStandard {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void CombatTargetSelectorStandard_dtor(CombatTargetSelectorStandard* self)
{
    self->vtable = &CombatTargetSelectorStandard_vftable;
    if (self->unk10 != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->unk10, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, local);
    }
    void* p = self->unk10;
    self->vtable = &CombatTargetSelector_vftable;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatTargetSelectorStandard_dtor

// @f4 0x1410a2fc0
namespace ns_CombatTargetSelectorStandard_ClearCombatController {
struct Object;
struct Localm18;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm18
{
	char pad00[0x10];
};

extern unsigned int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
void CombatPtr_ctor(void*, Object*);
void CombatEventSource_Unregister(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_ClearCombatController(Object* apThis)
{
	Localm18 kLocalm18;
	if (apThis->u10)
	{
	CombatPtr_ctor(&kLocalm18, apThis);
	CombatEventSource_Unregister(apThis->u10, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &kLocalm18);
	apThis->u10 = 0;
	return;
	}
	apThis->u10 = 0;
}
}   // namespace ns_CombatTargetSelectorStandard_ClearCombatController

// @f4 0x1410a3020
namespace ns_CombatTargetSelectorStandard_SaveGame {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Member member;

    void CombatTargetSelectorStandard_SaveGame(Arg* arg);
};

void CombatTargetSelector_SaveGame(Owner* owner, Arg* arg);
void AITimer_SaveGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::CombatTargetSelectorStandard_SaveGame(Arg* arg)
{
    CombatTargetSelector_SaveGame(this, arg);
    AITimer_SaveGame(&member, arg);
}
}   // namespace ns_CombatTargetSelectorStandard_SaveGame

// @f4 0x1410a3060
namespace ns_CombatTargetSelectorStandard_LoadGame {
struct Object;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
	Member1c_Object k1c;
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_LoadGame_CombatObject();
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatTargetSelectorStandard_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame_CombatObject();
	apThis->u10 = 0;
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(auiArg1, &apThis->k18);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k1c, 4, 4);
	CombatFlagsT_int_LoadGame(&apThis->k20, auiArg1);
	AITimer_LoadGame(&apThis->k28, auiArg1);
}
}   // namespace ns_CombatTargetSelectorStandard_LoadGame

// @f4 0x1410a30d0
namespace ns_CombatTargetSelectorStandard_FinishLoadGame {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	char pad00[0x10];
	void (*pfn10)();
	char pad18[0x8];
};

extern unsigned int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard();
void CombatPtr_ctor(void*, Object*);
void CombatEventSource_Register(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_FinishLoadGame(Object* apThis)
{
	Localm28 kLocalm28;
	if (apThis->u10)
	{
	CombatPtr_ctor(&kLocalm28, apThis);
	unsigned int v0 = CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
	unsigned __int64 v1 = apThis->u10;
	kLocalm28.pfn10 = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
	CombatEventSource_Register(v1, v0, &kLocalm28);
	}
}
}   // namespace ns_CombatTargetSelectorStandard_FinishLoadGame

// @f4 0x1410a3120
namespace ns_CombatTargetSelectorStandard_GetObjectType {
extern uint32_t CombatTargetSelectorStandard_GetClassType_local_static_guard, CombatTargetSelectorStandard_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetObjectType() {
    if (!(CombatTargetSelectorStandard_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorStandard);
    }
    return CombatTargetSelectorStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorStandard_GetObjectType

// @f4 0x1410a3c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatTargetSelectorStandard_CheckAcquiringTargetDetection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14108d640
class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

// src: Reasoned name from the range comparison. The preceding fields are unresolved.
class CombatDetectionData {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint32_t unk1D8;

public:
    float detectionRadius;
};

// src: PC_PDB_2019 0x14089c630
class CombatController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;

public:
    CombatState* state;
    CombatDetectionData* detectionData;
};

// src: PC_PDB_2019 0x1408c0660
class CombatPositionMap {
public:
    enum POSITION {
        kDestination // src: Reasoned name for the reserved movement destination.
    };

    bool GetReservedPosition(Actor* actor, NiPoint3& position, POSITION type) const;
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* reference, const NiPoint3& point);
};

extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;

// src: PC_PDB_2019 0x1410a2a80
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector();

private:
    uint64_t unk08;

protected:
    CombatController* controller;

private:
    uint64_t unk18;
    uint64_t unk20;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
protected:
    bool CheckAcquiringTargetDetection(Actor& arAttacker) const;

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410a3c20
bool CombatTargetSelectorStandard::CheckAcquiringTargetDetection(Actor& arAttacker) const
{
    bool detected = false;
    NiPoint3 targetLocation = NiPoint3::ZERO;
    const CombatState& state = *controller->state;
    if (state.GetTargetLastSuspectedLocation(targetLocation)) {
        const float radius = controller->detectionData->detectionRadius;
        struct DetectionDistances {
            float attackerSquared;
            float radiusSquared;
        };
        const DetectionDistances distances = {
            CombatUtilities::CalculateDistanceSquared(&arAttacker, targetLocation),
            radius * radius
        };
        if (distances.attackerSquared > distances.radiusSquared) {
            NiPoint3 destination = NiPoint3::ZERO;
            if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap->GetReservedPosition(&arAttacker, destination, CombatPositionMap::kDestination)) {
                const NiPoint3 offset = destination - targetLocation;
                if (offset.Dot(offset) < distances.radiusSquared) {
                    detected = true;
                }
            }
        }
    }
    return detected;
}
}   // namespace ns_CombatTargetSelectorStandard_CheckAcquiringTargetDetection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410a3d70
namespace ns_CombatTargetSelectorStandard_ProcessEvent {
struct Local8;
struct Arg1;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x10];
	unsigned int u2c;
};

struct Result0
{
	unsigned int u0;
};

Result0* Actor_GetActorHandle(unsigned __int64, void*);

Result0* CombatTargetSelectorStandard_ProcessEvent(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = Actor_GetActorHandle(apArg1->u8, &kLocal8);
	if (r0->u0 == apThis->u18)
	{
	apThis->u2c = 0xbf800000;
	}
	return r0;
}
}   // namespace ns_CombatTargetSelectorStandard_ProcessEvent

// @f4 0x1410a3db0
namespace ns_CombatTargetSelectorPreferred_ctor {
struct TargetHandle
{
    TargetHandle() : handle(0) {}
    TargetHandle(const TargetHandle& other) : handle(other.handle) {}
    TargetHandle& operator=(const TargetHandle& other) { handle = other.handle; return *this; }

    uint32_t handle;
};

class TargetSource
{
public:
    TargetHandle Actor_GetActorHandle() throw();
};

class CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor
{
public:
    CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor(void* owner, uint32_t flags) throw();
    virtual ~CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor() throw();

    char pad08[0x30 - 0x8];
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor
{
public:
    CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags);
    virtual ~CombatTargetSelectorPreferred() throw();

    TargetHandle target;    // 0x30
};

CombatTargetSelectorPreferred::CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags)
    : CombatTargetSelectorBase_CombatTargetSelectorStandard_ctor(owner, flags)
{
    target = source->Actor_GetActorHandle();
}
}   // namespace ns_CombatTargetSelectorPreferred_ctor

// @f4 0x1410a3e00
namespace ns_CombatTargetSelectorPreferred_SaveGame {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PreferredHandleRefObject {
public:
    virtual ~PreferredHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PreferrededReference {
    uint8_t unk00[0x20];
    PreferredHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct PreferrededReferencePointer {
    PreferrededReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct PreferredRefHandle {
    uint32_t value;

    PreferredRefHandle(const PreferredRefHandle& other) : value(other.value) {}
};

class PreferredSaveBuffer;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const PreferredRefHandle& handle, PreferrededReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID_TESForm(PreferredSaveBuffer* buffer, PreferrededReference* reference, int unk) throw();      // writes a reference
void AITimer_SaveGame(void* value, PreferredSaveBuffer* buffer);  // saves the member at +0x28
// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct PreferredSaveView {
    uint8_t unk00[0x28];
    uint8_t unk28[8];             // 28
    PreferredRefHandle preferred; // 30
};

void CombatTargetSelector_SaveGame(PreferredSaveView* selector, PreferredSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Saves the base
// selector, the member at +0x28, then the preferred target (looked up from its handle).
void CombatTargetSelectorPreferred_SaveGame(PreferredSaveView* object, PreferredSaveBuffer* buffer)
{
    CombatTargetSelector_SaveGame(object, buffer);
    AITimer_SaveGame(object->unk28, buffer);
    PreferrededReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(PreferredRefHandle(object->preferred), target);
    PreferrededReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        PreferredHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatTargetSelectorPreferred_SaveGame

// @f4 0x1410a3e90
namespace ns_CombatTargetSelectorPreferred_LoadGame {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_int_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20
void AITimer_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x28

// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct TargetSelectorPreferredLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[8];     // 20
    uint8_t unk28[8];     // 28
    uint32_t unk30;       // 30 (a form ID)
};

void CombatObjectT_LoadGame_CombatObject(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the members at +0x20 and +0x28 and the form ID
// at +0x30.
void CombatTargetSelectorPreferred_LoadGame(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_CombatObject(selector, buffer);
    selector->unk10 = 0;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &selector->unk18);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk1C, 4, 4);
    CombatFlagsT_int_LoadGame(selector->unk20, buffer);
    AITimer_LoadGame(selector->unk28, buffer);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &selector->unk30);
}
}   // namespace ns_CombatTargetSelectorPreferred_LoadGame

// @f4 0x1410a3f10
namespace ns_CombatTargetSelectorPreferred_GetObjectType {
extern uint32_t CombatTargetSelectorPreferred_GetClassType_local_static_guard, CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorPreferred[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetObjectType() {
    if (!(CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorPreferred);
    }
    return CombatTargetSelectorPreferred_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorPreferred_GetObjectType

// @f4 0x1410a3f50
namespace ns_CombatTargetSelectorPreferred_CalculateTargetScore {
extern const float real_ff7fffff;
extern const float fCombatTargetSelectorScorePreferredTarget_uValue_str;

struct Object;
float CombatTargetSelectorStandard_CalculateTargetScore(Object* object, void* a, const uint32_t* id);

struct Object
{
    float CombatTargetSelectorPreferred_CalculateTargetScore(void* a, const uint32_t* id);

    uint8_t  unk00[0x30];
    uint32_t id; // 0x30
};

// The base value, with a bonus when it is positive enough and the id is this object's.
float Object::CombatTargetSelectorPreferred_CalculateTargetScore(void* a, const uint32_t* other)
{
    float value = CombatTargetSelectorStandard_CalculateTargetScore(this, a, other);
    if (value > real_ff7fffff && *other == id)
    {
        value += fCombatTargetSelectorScorePreferredTarget_uValue_str;
    }
    return value;
}
}   // namespace ns_CombatTargetSelectorPreferred_CalculateTargetScore

// @f4 0x1410a3f90
namespace ns_CombatTargetSelectorFixed_ctor {
// src: RTTI (global reference-count tally and class vtables in the executable)
extern volatile long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable[];   // NiRefObject
extern char CombatTargetSelector_vftable[];   // CombatTargetSelector
extern char CombatTargetSelectorFixed_vftable[];   // CombatTargetSelectorFixed

void CombatController_AddTargetSelector(void* container, void* item);
int* Actor_GetActorHandle(void* arg, int* out);

// CombatTargetSelectorFixed: only the fields touched by construction are modelled.  src: RTTI
struct CombatTargetSelectorFixed {
    void* vftable;             // 0x00
    volatile long refCount;    // 0x08
    void* volatile owner;      // 0x10
    volatile int value;        // 0x18
    volatile int fixedIndex;   // 0x1c
    volatile int field20;      // 0x20

    CombatTargetSelectorFixed(void* o, void* arg3, int idx);
};

CombatTargetSelectorFixed::CombatTargetSelectorFixed(void* o, void* arg3, int idx)
{
    int zero = 0;
    void** vt = &this->vftable;
    *vt = NiRefObject_vftable;
    this->refCount = zero;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    this->owner = o;
    vt = &this->vftable;
    *vt = CombatTargetSelector_vftable;
    this->value = zero;
    this->fixedIndex = idx;
    this->field20 = 1;
    CombatController_AddTargetSelector(this->owner, this);
    int initialValue;
    this->vftable = CombatTargetSelectorFixed_vftable;
    int* result = Actor_GetActorHandle(arg3, &initialValue);
    this->value = *result;
}
}   // namespace ns_CombatTargetSelectorFixed_ctor

// @f4 0x1410a4010
namespace ns_CombatTargetSelectorFixed_Update {
class Actor;
class CombatGroup;
class CombatTargetSelectorFixed;
class CombatGroup {
public:
    bool CheckTargetValid(Actor *) const;
};
class CombatTargetSelectorFixed {
public:
    virtual void Update();
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint8_t * acc_0x40_0(uint8_t *r) { return *(uint8_t * *)(r + 0x40); }

// src: PC_PDB_2019 0x1410a4010
void CombatTargetSelectorFixed::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    bool v4;
    uint32_t home_8;
    uint8_t *s18 [2];

    home_8 = *(uint32_t *)(self + 0x18);
    s18[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint8_t *)&home_8, (uint8_t *)s18);
    v3 = s18[0];
    v4 = ((CombatGroup *)(acc_0x40_0((uint8_t *)(*(int64_t *)(self + 0x10)))))->CheckTargetValid((Actor *)(s18[0]));
    if (!v4) {
        *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) | 2;
    }
    if (v3 != (uint8_t *)0x0) {
        DecRefCount(v3 + 0x20);
    }
    return;
}
}   // namespace ns_CombatTargetSelectorFixed_Update

// @f4 0x1410a4090
namespace ns_CombatTargetSelectorFixed_SelectTarget {
struct Out { int value; };

Out* CombatTargetSelectorFixed_SelectTarget(void* self, Out* out)
{
    out->value = *(int*)((char*)self + 0x18);
    return out;
}
}   // namespace ns_CombatTargetSelectorFixed_SelectTarget

// @f4 0x1410a40a0
namespace ns_CombatTargetSelectorFixed_GetObjectType {
extern uint32_t CombatTargetSelectorFixed_GetClassType_local_static_guard, CombatTargetSelectorFixed_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorFixed[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetObjectType() {
    if (!(CombatTargetSelectorFixed_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorFixed);
    }
    return CombatTargetSelectorFixed_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorFixed_GetObjectType

// @f4 0x1410a4330
namespace ns_CombatTargetSelectorRandom_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct TargetSelectorSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(TargetSelectorSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TargetSelectorWrite(TargetSelectorSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomSaveView {
    uint8_t unk00[0x30];
    float unk30;  // 30
    float unk34;  // 34
};

void CombatTargetSelector_SaveGame(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorRandom's vtable); the function's name is not known. Saves the base
// selector, then its two floats at +0x30 and +0x34.
void CombatTargetSelectorRandom_SaveGame(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer)
{
    CombatTargetSelector_SaveGame(selector, buffer);
    TargetSelectorWrite(buffer, selector->unk30);
    TargetSelectorWrite(buffer, selector->unk34);
}
}   // namespace ns_CombatTargetSelectorRandom_SaveGame

// @f4 0x1410a43c0
namespace ns_CombatTargetSelectorRandom_LoadGame {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_int_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[0x10];  // 20
    float unk30;          // 30
    float unk34;          // 34
};

void CombatObjectT_LoadGame_CombatObject(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorRandom's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the member at +0x20 and the floats at +0x30/+0x34.
void CombatTargetSelectorRandom_LoadGame(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_CombatObject(selector, buffer);
    selector->unk10 = 0;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &selector->unk18);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk1C, 4, 4);
    CombatFlagsT_int_LoadGame(selector->unk20, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk30, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk34, 4, 4);
}
}   // namespace ns_CombatTargetSelectorRandom_LoadGame

// @f4 0x1410a4450
namespace ns_CombatTargetSelectorRandom_GetObjectType {
extern uint32_t CombatTargetSelectorRandom_GetClassType_local_static_guard, CombatTargetSelectorRandom_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorRandom[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetObjectType() {
    if (!(CombatTargetSelectorRandom_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorRandom);
    }
    return CombatTargetSelectorRandom_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorRandom_GetObjectType

// @f4 0x1410a4680
namespace ns_CombatTargetSelector_lambda_58af1f00_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetSelector_lambda_58af1f00_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatTargetSelector_lambda_58af1f00_operator_call

// @f4 0x1410a4700
namespace ns_CombatTargetSelector_lambda_27d590f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetSelector_lambda_27d590f8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatTargetSelector_lambda_27d590f8_operator_call

// @f4 0x1410a4790
namespace ns_CombatTargetSelector_lambda_92b5e963_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatTargetSelector_lambda_92b5e963_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_92b5e963_operator_call

// @f4 0x1410a47b0
namespace ns_CombatTargetSelector_lambda_92b5e963_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatTargetSelector_lambda_92b5e963_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_92b5e963_helper_func_cdecl

// @f4 0x1410a4800
namespace ns_CombatTargetSelector_lambda_7c97d870_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_7c97d870_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_7c97d870_operator_call

// @f4 0x1410a4850
namespace ns_CombatTargetSelector_lambda_7c97d870_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetSelector_lambda_7c97d870_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatTargetSelector_lambda_7c97d870_helper_func_cdecl

// @f4 0x1410a48c0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatTargetSelectorStandard

// @f4 0x1410a48f0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard {
struct Target {
    char pad0[0x18];
    uint32_t id;
    char pad1[0x2c - 0x1c];
    float value;
};

struct Arg {
    char pad[8];
    void* key;
};

Target* CombatPtr_GetObjectA(void* self);
uint32_t* Actor_GetActorHandle(void* key, uint32_t* out);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard(void* self, Arg* arg)
{
    Target* t = CombatPtr_GetObjectA(self);
    uint32_t tmp;
    if (*Actor_GetActorHandle(arg->key, &tmp) == t->id)
        t->value = -1.0f;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatTargetSelectorStandard

// @f4 0x1410a4960
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorFixed;
extern char AutoRegisterCombatObject_CombatTargetSelectorFixed_vftable;
extern unsigned int CombatTargetSelectorFixed_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorFixed_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(Registrant* object)
{
    if ((CombatTargetSelectorFixed_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorFixed");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorFixed_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorFixed;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorFixed_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor

// @f4 0x1410a4a50
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
extern char AutoRegisterCombatObject_CombatTargetSelectorPreferred_vftable;
extern unsigned int CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorPreferred_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(Registrant* object)
{
    if ((CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorPreferred");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorPreferred_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorPreferred_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor

// @f4 0x1410a4b40
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
extern char AutoRegisterCombatObject_CombatTargetSelectorRandom_vftable;
extern unsigned int CombatTargetSelectorRandom_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorRandom_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(Registrant* object)
{
    if ((CombatTargetSelectorRandom_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorRandom");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorRandom_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorRandom_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor

// @f4 0x1410a4c30
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
extern char AutoRegisterCombatObject_CombatTargetSelectorStandard_vftable;
extern unsigned int CombatTargetSelectorStandard_GetClassType_uiclassType;
extern unsigned int CombatTargetSelectorStandard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(Registrant* object)
{
    if ((CombatTargetSelectorStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetSelectorStandard");
    }
    unsigned int handle;
    unsigned int id = CombatTargetSelectorStandard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetSelectorStandard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor

// @f4 0x1410a4d20
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorFixed {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorFixed

// @f4 0x1410a4d70
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorPreferred {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorPreferred[];
extern const void* const AutoRegisterCreator_vftable_CombatTargetSelectorPreferred[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatTargetSelectorPreferred(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatTargetSelectorPreferred(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_CombatTargetSelectorPreferred;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorPreferred

// @f4 0x1410a4dc0
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorRandom {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorRandom;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorRandom

// @f4 0x1410a4e10
namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorStandard {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorStandard[];
extern const void* const AutoRegisterCreator_vftable_CombatTargetSelectorStandard[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatTargetSelectorStandard(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatTargetSelectorStandard(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorStandard;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_CombatTargetSelectorStandard;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetSelectorStandard

// @f4 0x1410a4e60
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorFixed {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorFixed

// @f4 0x1410a4eb0
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorPreferred {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, ...>
// (constructor): registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatTargetSelectorPreferred(const void** factory, const unsigned int& key)
{
    *factory = &AutoRegisterFactory_vftable_CombatTargetSelectorPreferred;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, key, &self);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorPreferred

// @f4 0x1410a4f00
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorRandom {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatTargetSelectorRandom[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatTargetSelectorRandom(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatTargetSelectorRandom(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_CombatTargetSelectorRandom;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorRandom

// @f4 0x1410a4f50
namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetSelectorStandard

// @f4 0x1410a4fe0
namespace ns_CombatDelegate_void_cdecl_CombatUnreachableTargetAddedEvent_ctor_CombatTargetSelector {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatUnreachableTargetAddedEvent_ctor_CombatTargetSelector(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatUnreachableTargetAddedEvent_ctor_CombatTargetSelector

// @f4 0x1410a5480
namespace ns_CombatTargetSelectorFixed_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelectorFixed_dtor(SelectorData* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelectorFixed_dtor

// @f4 0x1410a54c0
namespace ns_CombatTargetSelectorPreferred_dtor {
extern "C" void* CombatTargetSelectorStandard_vftable;
extern "C" void* CombatTargetSelector_vftable;
extern "C" int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatTargetSelectorStandard {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void CombatTargetSelectorPreferred_dtor(CombatTargetSelectorStandard* self)
{
    self->vtable = &CombatTargetSelectorStandard_vftable;
    if (self->unk10 != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->unk10, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, local);
    }
    void* p = self->unk10;
    self->vtable = &CombatTargetSelector_vftable;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace ns_CombatTargetSelectorPreferred_dtor

// @f4 0x1410a5530
namespace ns_CombatTargetSelectorRandom_dtor {
extern unsigned char CombatTargetSelector_vftable[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelectorRandom_dtor(SelectorData* object)
{
    object->unknown000 = CombatTargetSelector_vftable;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetSelectorRandom_dtor

// @f4 0x1410a5570
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorFixed@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorFixed> : public AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorFixed>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorFixed>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorFixed>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorFixed_scalar_deleting_dtor

// @f4 0x1410a55c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorPreferred@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorPreferred> : public AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorPreferred>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorPreferred>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorPreferred>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5610
namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorRandom@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorRandom@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorRandom> : public AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorRandom>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorRandom>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorRandom>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetSelectorRandom_scalar_deleting_dtor

// @f4 0x1410a5660
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorStandard@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorStandard> : public AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorStandard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorStandard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorStandard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a56b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5700
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5750
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a57a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a57f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5840
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a5890
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorRandom {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a58e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a5930
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorFixed {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorFixed

// @f4 0x1410a5980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorPreferred

// @f4 0x1410a59d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorRandom {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorRandom

// @f4 0x1410a5a20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetSelectorStandard

// @f4 0x1410a5a70
namespace ns_CombatTargetSelector_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelector_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelector_scalar_deleting_dtor

// @f4 0x1410a5af0
namespace ns_CombatTargetSelectorFixed_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorFixed_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelectorFixed_scalar_deleting_dtor

// @f4 0x1410a5b70
namespace ns_CombatTargetSelectorPreferred_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
extern unsigned char CombatTargetSelector_vftable[];
extern unsigned char CombatTargetSelectorStandard_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatEventSource_Unregister(void*, int, void*);
void* CombatController_RemoveTargetSelector(void*, Object*);
void* CombatPtr_ctor(void*, Object*);
void* CombatObjectBase_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* CombatTargetSelectorPreferred_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    unsigned char tmp[16];
    apArg1->m0 = CombatTargetSelectorStandard_vftable;
    if (apArg1->m10 != 0)
    {
        CombatPtr_ctor(tmp, apArg1);
        CombatEventSource_Unregister(apArg1->m10, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, tmp);
    }
    void* value3 = apArg1->m10;
    apArg1->m0 = CombatTargetSelector_vftable;
    if (value3 != 0)
    {
        CombatController_RemoveTargetSelector(value3, apArg1);
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatTargetSelectorPreferred_scalar_deleting_dtor

// @f4 0x1410a5c20
namespace ns_CombatTargetSelectorRandom_scalar_deleting_dtor {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorRandom_scalar_deleting_dtor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, selector, 0);
    }
    return selector;
}
}   // namespace ns_CombatTargetSelectorRandom_scalar_deleting_dtor

// @f4 0x1410a5ca0
namespace ns_CombatTargetSelectorStandard_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Handle
{
    void* data[2];
};

void CombatPtr_ctor(Handle* out, void* owner) throw();
void CombatEventSource_Unregister(void* target, uint32_t id, Handle* handle) throw();
void CombatController_RemoveTargetSelector(void* target, void* owner) throw();

class CombatTargetSelectorBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetSelectorBase_CombatObjectBase_dtor() throw();
};

class CombatTargetSelector : public CombatTargetSelectorBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetSelector() throw()
    {
        if (target)
            CombatController_RemoveTargetSelector(target, this);
    }

    char pad08[8];
    void* target;       // 0x10
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~CombatTargetSelectorStandard() throw()
    {
        if (target)
        {
            Handle handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(target, CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, &handle);
        }
    }

    void* CombatTargetSelectorStandard_scalar_deleting_dtor(uint32_t flags);
};

void* CombatTargetSelectorStandard::CombatTargetSelectorStandard_scalar_deleting_dtor(uint32_t flags)
{
    this->CombatTargetSelectorStandard::~CombatTargetSelectorStandard();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_CombatTargetSelectorStandard_scalar_deleting_dtor

// @f4 0x1410a5d50
namespace ns_CombatTargetSelector_ClearCombatController {
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void CombatTargetSelector_ClearCombatController(Self* self)
{
    self->value = nullptr;
}
}   // namespace ns_CombatTargetSelector_ClearCombatController

// @f4 0x1410a5d60
namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t NiRefObject_vftable[];
extern "C" uint8_t CombatTargetSelectorFixed_vftable[];
extern "C" long NiRefObject_ms_uiObjects;

// src: reasoned name — a reference-counted combat object.
struct Obj
{
    void* m_pVtable;       // 0x00
    uint32_t m_uRefCount;  // 0x08
    uint8_t m_auGap0c[0xc];
    uint32_t m_uField18;   // 0x18
    uint8_t m_auGap1c[4];
    uint32_t m_uField20;   // 0x20
};

// src: reasoned name — creates a combat target selector.
Obj* BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Obj* object = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (object)
    {
        object->m_pVtable = NiRefObject_vftable;
        object->m_uRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->m_uField18 = 0;
        object->m_uField20 = 0;
        object->m_pVtable = CombatTargetSelectorFixed_vftable;
    }
    else
    {
        object = NULL;
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Create

// @f4 0x1410a5dd0
namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

class AITimer {
    float startTime, targetTime;
public:
    AITimer() : startTime(-FLT_MAX), targetTime(-FLT_MAX) {}
};

class CombatController;
class ActorHandle {
    unsigned handle;
public:
    ActorHandle() : handle(0) {}
};

class CombatTargetSelector : public CombatObject {
    CombatController* controller;
    ActorHandle targetHandle;
    float targetScore;
    unsigned flags;
public:
    CombatTargetSelector() : flags(0) {}
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
    AITimer timer;
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorStandard {
    ActorHandle preferredTargetHandle;
public:
    virtual ~CombatTargetSelectorPreferred();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1410a5dd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Create

// @f4 0x1410a5e50
namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    volatile long refCount;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    CombatTargetSelector() : unk18(0), unk20(0) {}

    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct SelectorTimes {
    SelectorTimes() : lastTime(-FLT_MAX), nextTime(-FLT_MAX) {}

    float lastTime;
    float nextTime;
};

// src: RTTI
class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
    CombatTargetSelectorRandom() : minInterval(0.1f), chance(0.5f) {}
    virtual ~CombatTargetSelectorRandom();

    SelectorTimes times;
    float minInterval;
    float chance;
};

// Creates a random target selector.
CombatTargetSelector* BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create() {
    return new CombatTargetSelectorRandom();
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Create

// @f4 0x1410a5ee0
namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

struct FloatRange {
    __forceinline FloatRange() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f) {}

    float minimum;
    float maximum;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    __forceinline CombatTargetSelector() : unk18(0), unk20(0) {}

    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
public:
    __forceinline CombatTargetSelectorStandard() {}
    virtual ~CombatTargetSelectorStandard();

    FloatRange range;
};

// Allocates a new CombatTargetSelectorStandard.
CombatTargetSelectorStandard* BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create() {
    return new CombatTargetSelectorStandard();
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Create

// @f4 0x1410a5f60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorFixed_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5f80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorPreferred_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fa0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorRandom_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetSelectorStandard_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fe0
namespace ns_CombatTargetSelector_Disable {
// Object whose flag word lives at offset 0x20; earlier fields are not known yet.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t flags;  // 20
};

// Sets bit 1 of the object's flag word.
void CombatTargetSelector_Disable(Unk* obj) {
    obj->flags |= 2;
}
}   // namespace ns_CombatTargetSelector_Disable

// @f4 0x1410a5ff0
namespace ns_CombatTargetSelector_GetClassType {
extern uint32_t CombatTargetSelector_GetClassType_local_static_guard, CombatTargetSelector_GetClassType_uiclassType;
extern const char str_CombatTargetSelector[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetClassType() {
    if (!(CombatTargetSelector_GetClassType_local_static_guard & 1)) {
        CombatTargetSelector_GetClassType_local_static_guard |= 1;
        return CombatTargetSelector_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelector);
    }
    return CombatTargetSelector_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelector_GetClassType

// @f4 0x1410a6030
namespace ns_CombatTargetSelectorFixed_GetClassType {
extern uint32_t CombatTargetSelectorFixed_GetClassType_local_static_guard, CombatTargetSelectorFixed_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorFixed[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetClassType() {
    if (!(CombatTargetSelectorFixed_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorFixed_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorFixed_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorFixed);
    }
    return CombatTargetSelectorFixed_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorFixed_GetClassType

// @f4 0x1410a6070
namespace ns_CombatTargetSelectorPreferred_GetClassType {
extern uint32_t CombatTargetSelectorPreferred_GetClassType_local_static_guard, CombatTargetSelectorPreferred_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorPreferred[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetClassType() {
    if (!(CombatTargetSelectorPreferred_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorPreferred_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorPreferred_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorPreferred);
    }
    return CombatTargetSelectorPreferred_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorPreferred_GetClassType

// @f4 0x1410a60b0
namespace ns_CombatTargetSelectorRandom_GetClassType {
extern uint32_t CombatTargetSelectorRandom_GetClassType_local_static_guard, CombatTargetSelectorRandom_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorRandom[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetClassType() {
    if (!(CombatTargetSelectorRandom_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorRandom_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorRandom_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorRandom);
    }
    return CombatTargetSelectorRandom_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorRandom_GetClassType

// @f4 0x1410a60f0
namespace ns_CombatTargetSelectorStandard_GetClassType {
extern uint32_t CombatTargetSelectorStandard_GetClassType_local_static_guard, CombatTargetSelectorStandard_GetClassType_uiclassType;
extern const char str_CombatTargetSelectorStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetClassType() {
    if (!(CombatTargetSelectorStandard_GetClassType_local_static_guard & 1)) {
        CombatTargetSelectorStandard_GetClassType_local_static_guard |= 1;
        return CombatTargetSelectorStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetSelectorStandard);
    }
    return CombatTargetSelectorStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetSelectorStandard_GetClassType

// @f4 0x1410a6130
namespace ns_CombatGroup_GetMemberTotalHealth {
struct Object;

struct Object
{
	char pad00[0x80];
	float f80;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetMemberTotalHealth(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f80;
}
}   // namespace ns_CombatGroup_GetMemberTotalHealth

// @f4 0x1410a6150
namespace ns_CombatGroup_GetTargetWeightedDPS {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetTargetWeightedDPS(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f90;
}
}   // namespace ns_CombatGroup_GetTargetWeightedDPS

// @f4 0x142abad20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector

// @f4 0x142abad50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTargetSelector {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTargetSelector()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTargetSelector

// @f4 0x142abad60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector

// @f4 0x142abad70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector

// @f4 0x142abad80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector

// @f4 0x142abad90
namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatTargetSelector

// @f4 0x142abadb0
namespace ns_init_DEG_15_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float DEG_15_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_15_CombatTargetSelector()
{
    DEG_15_CombatTargetSelector = DEG_1_CombatTargetSelector * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatTargetSelector

// @f4 0x142abadd0
namespace ns_init_DEG_1_CombatTargetSelector {
extern float DEG_TO_RAD_CombatTargetSelector;
extern float DEG_1_CombatTargetSelector;

void init_DEG_1_CombatTargetSelector()
{
    DEG_1_CombatTargetSelector = DEG_TO_RAD_CombatTargetSelector;
}
}   // namespace ns_init_DEG_1_CombatTargetSelector

// @f4 0x142abadf0
namespace ns_init_DEG_45_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float DEG_45_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_45_CombatTargetSelector()
{
    DEG_45_CombatTargetSelector = DEG_1_CombatTargetSelector * 45.0f;
}
}   // namespace ns_init_DEG_45_CombatTargetSelector

// @f4 0x142abae10
namespace ns_init_DEG_90_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float DEG_90_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_DEG_90_CombatTargetSelector()
{
    DEG_90_CombatTargetSelector = DEG_1_CombatTargetSelector * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatTargetSelector

// @f4 0x142abae30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatTargetSelector {
extern unsigned char EmptyIdentifierSC_CombatTargetSelector[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatTargetSelector()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatTargetSelector, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatTargetSelector

// @f4 0x142abaea0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector {
extern float fHk2BSScaleSC_CombatTargetSelector;
extern float fBS2HkScaleSC_CombatTargetSelector;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector()
{
    fBS2HkScaleSC_CombatTargetSelector = 1.0f / fHk2BSScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetSelector

// @f4 0x142abaec0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector {
extern float DEG_15_CombatTargetSelector;
extern float fMaxAngleToConsiderForwardC_CombatTargetSelector;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector()
{
    fMaxAngleToConsiderForwardC_CombatTargetSelector = DEG_15_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetSelector

// @f4 0x142abaee0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float fSmallAngleS_CombatTargetSelector;

void init_Movement_Constants_fSmallAngleS_CombatTargetSelector()
{
    fSmallAngleS_CombatTargetSelector = DEG_1_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetSelector

// @f4 0x142abaf00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector {
extern float DEG_1_CombatTargetSelector;
extern float fSmallAngleSpeedS_CombatTargetSelector;

void init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector()
{
    fSmallAngleSpeedS_CombatTargetSelector = DEG_1_CombatTargetSelector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetSelector

// @f4 0x142abaf20
namespace ns_init_registerCombatTargetSelectorFixed {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorFixed;
void AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorFixed();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorFixed()
{
    AutoRegisterCombatObject_CombatTargetSelectorFixed_ctor(&registerCombatTargetSelectorFixed);
    return atexit_atonexit(atexit_registerCombatTargetSelectorFixed);
}
}   // namespace ns_init_registerCombatTargetSelectorFixed

// @f4 0x142abaf40
namespace ns_init_registerCombatTargetSelectorPreferred {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorPreferred;
void AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorPreferred();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorPreferred()
{
    AutoRegisterCombatObject_CombatTargetSelectorPreferred_ctor(&registerCombatTargetSelectorPreferred);
    return atexit_atonexit(atexit_registerCombatTargetSelectorPreferred);
}
}   // namespace ns_init_registerCombatTargetSelectorPreferred

// @f4 0x142abaf60
namespace ns_init_registerCombatTargetSelectorRandom {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorRandom;
void AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorRandom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorRandom()
{
    AutoRegisterCombatObject_CombatTargetSelectorRandom_ctor(&registerCombatTargetSelectorRandom);
    return atexit_atonexit(atexit_registerCombatTargetSelectorRandom);
}
}   // namespace ns_init_registerCombatTargetSelectorRandom

// @f4 0x142abaf80
namespace ns_init_registerCombatTargetSelectorStandard {
struct GlobalObject;
extern GlobalObject registerCombatTargetSelectorStandard;
void AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(GlobalObject* object);
void atexit_registerCombatTargetSelectorStandard();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorStandard()
{
    AutoRegisterCombatObject_CombatTargetSelectorStandard_ctor(&registerCombatTargetSelectorStandard);
    return atexit_atonexit(atexit_registerCombatTargetSelectorStandard);
}
}   // namespace ns_init_registerCombatTargetSelectorStandard

// @f4 0x142abafa0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector {
extern float fBS2HkScaleSC_CombatTargetSelector;
extern float vBS2HkScaleSC_CombatTargetSelector;
extern float vBS2HkScaleSC_m128_f32_1_CombatTargetSelector;
extern float vBS2HkScaleSC_m128_f32_2_CombatTargetSelector;

void init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector()
{
	vBS2HkScaleSC_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
	vBS2HkScaleSC_m128_f32_1_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
	vBS2HkScaleSC_m128_f32_2_CombatTargetSelector = fBS2HkScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetSelector

// @f4 0x142abafd0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector {
extern float fHk2BSScaleSC_CombatTargetSelector;
extern float vHk2BSScaleSC_CombatTargetSelector;
extern float vHk2BSScaleSC_m128_f32_1_CombatTargetSelector;
extern float vHk2BSScaleSC_m128_f32_2_CombatTargetSelector;

void init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector()
{
	vHk2BSScaleSC_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
	vHk2BSScaleSC_m128_f32_1_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
	vHk2BSScaleSC_m128_f32_2_CombatTargetSelector = fHk2BSScaleSC_CombatTargetSelector;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetSelector

// @f4 0x142beadf0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetSelector

// @f4 0x142beae50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetSelector

// @f4 0x142beae60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetSelector

// @f4 0x142beae70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetSelector

// @f4 0x142beaec0
namespace ns_atexit_registerCombatTargetSelectorFixed {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorFixed;

void atexit_registerCombatTargetSelectorFixed()
{
    registerCombatTargetSelectorFixed = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorFixed

// @f4 0x142beaed0
namespace ns_atexit_registerCombatTargetSelectorPreferred {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorPreferred;

void atexit_registerCombatTargetSelectorPreferred()
{
    registerCombatTargetSelectorPreferred = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorPreferred

// @f4 0x142beaee0
namespace ns_atexit_registerCombatTargetSelectorRandom {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorRandom;

void atexit_registerCombatTargetSelectorRandom()
{
    registerCombatTargetSelectorRandom = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorRandom

// @f4 0x142beaef0
namespace ns_atexit_registerCombatTargetSelectorStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetSelectorStandard;

void atexit_registerCombatTargetSelectorStandard()
{
    registerCombatTargetSelectorStandard = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetSelectorStandard
