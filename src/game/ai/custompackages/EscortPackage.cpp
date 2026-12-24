// Functions of game/ai/custompackages/EscortPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f532e0
namespace ns_EscortPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool EscortPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_EscortPackage_lambda_3917b636_operator_call

// @f4 0x140f53330
namespace ns_EscortPackage_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool EscortPackage_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_EscortPackage_lambda_4b841932_operator_call

// @f4 0x140f53380
namespace ns_EscortActorPackageData_ctor {
struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) { handle = other.handle; return *this; }
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class ActorPackageData
{
public:
    ActorPackageData() {}
    virtual ~ActorPackageData();
};

struct ZeroDword
{
    uint32_t value;
    ZeroDword() : value(0) {}
};

struct ZeroQword
{
    uint64_t value;
    ZeroQword() : value(0) {}
};

// src: RTTI
class EscortActorPackageData : public ActorPackageData
{
public:
    EscortActorPackageData();
    virtual ~EscortActorPackageData();

    ObjectRefHandle target;
    uint64_t unk10;
    uint64_t unk18;
    ZeroDword unk20;
    ZeroQword unk28;
};

EscortActorPackageData::EscortActorPackageData()
{
    target = BSUntypedPointerHandle_21_5_hNull;
    unk10 = 0;
    unk18 = 0;
}
}   // namespace ns_EscortActorPackageData_ctor

// @f4 0x140f533c0
namespace ns_EscortActorPackageData_dtor {
struct MemoryManager;
struct ActorPackageData;
struct EscortActorLink;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(EscortActorLink* link) throw();
void ActorPackageData_dtor(ActorPackageData* data) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned) throw();

struct EscortActorLink
{
    uint32_t actorHandle;
    EscortActorLink* next;

    ~EscortActorLink() throw() { BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(this); }
};

inline void ReleaseActorLink(EscortActorLink* link) throw()
{
    if (link)
    {
        link->~EscortActorLink();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, link, false);
    }
}

struct EscortActorList
{
    EscortActorLink head;

    __forceinline ~EscortActorList() throw()
    {
        EscortActorLink* const empty = 0;
        if (head.next != empty)
        {
            EscortActorLink* next;
            do
            {
                next = head.next->next;
                head.next->next = empty;
                ReleaseActorLink(head.next);
                head.next = next;
            }
            while (next != empty);
        }
        head.actorHandle = 0;
    }
};

struct __declspec(novtable) ActorPackageData
{
    virtual ~ActorPackageData() throw() { ActorPackageData_dtor(this); }

    void* package;
    void* owner;
    uint64_t runtimeState;
};

struct EscortActorPackageData : ActorPackageData
{
    EscortActorList actors;

    __forceinline ~EscortActorPackageData() throw() {}
    void EscortActorPackageData_dtor();
};

void EscortActorPackageData::EscortActorPackageData_dtor()
{
    this->EscortActorPackageData::~EscortActorPackageData();
}
}   // namespace ns_EscortActorPackageData_dtor

// @f4 0x140f53480
namespace ns_EscortActorPackageData_Init {
struct SourceForm;
void* TESPackage_GetEscortPackageData(SourceForm* source);

struct LinkId {
    __forceinline LinkId(const uint32_t& value) : value(value) {}

    uint32_t value;
};

struct LinkData {
    __forceinline LinkData(const uint32_t& id, SourceForm* source) : id(id), source(source) {}

    LinkId id;
    SourceForm* source;
};

struct FormLink {
    void EscortActorPackageData_Init(const uint32_t& id, SourceForm* source);

    uint64_t unk00;
    LinkData data;
    void* resolved;
};

// Initialises the link and resolves its source.
void FormLink::EscortActorPackageData_Init(const uint32_t& id, SourceForm* source) {
    data.LinkData::LinkData(id, source);
    resolved = TESPackage_GetEscortPackageData(source);
}
}   // namespace ns_EscortActorPackageData_Init

// @f4 0x140f534b0
namespace ns_EscortActorPackageData_AddEscortedActor {
// src: PC_PDB_2019 0x140f534b0

class Actor;
class EscortedActorNode;

// The engine's heap: Allocate is the instance entry point the game's objects use.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abUnknown);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

    friend class EscortedActorNode;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : m_uiHandle(arRHS.m_uiHandle) {}
};

template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle() : TUntyped() {}
    BSPointerHandle(const BSPointerHandle& arRHS) : TUntyped(arRHS) {}
};

class ActorPackageData
{
public:
    unsigned int m_uiFormID;
    unsigned int m_uiFlags;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> ActorHandleList;

// A node of the escorted list: the item it carries, then the link.
class EscortedActorNode
{
public:
    ActorHandle m_item;
    ActorHandleList* m_pkNext;

    explicit EscortedActorNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }
};

class EscortActorPackageData : public ActorPackageData
{
public:
    ActorHandle hActor;
    void* pPackage;
    const void* pPackageData;
    ActorHandleList EscortedActors;

    void AddEscortedActor(ActorHandle ahActor);
};

void EscortActorPackageData::AddEscortedActor(ActorHandle ahActor)
{
    ActorHandleList* const pHead = &EscortedActors;
    ActorHandleList* pList = pHead;
    while (pList)
    {
        if (pList->m_item.m_uiHandle == ahActor.m_uiHandle)
            return;

        pList = pList->m_pkNext;
    }

    if (!ahActor.m_uiHandle)
        return;

    if (!pHead->m_item.m_uiHandle)
    {
        pHead->m_item = ahActor;
        return;
    }

    EscortedActorNode* pNode = new EscortedActorNode(pHead->m_item);
    pNode->m_pkNext = pHead->m_pkNext;
    pHead->m_pkNext = reinterpret_cast<ActorHandleList*>(pNode);
    pHead->m_item = ahActor;
}
}   // namespace ns_EscortActorPackageData_AddEscortedActor

// @f4 0x140f53580
namespace ns_EscortActorPackageData_SaveGame {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);

void EscortActorPackageData_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID_TESForm(auiArg1, apThis->u10, 0);
}
}   // namespace ns_EscortActorPackageData_SaveGame

// @f4 0x140f535a0
namespace ns_EscortActorPackageData_LoadGame {
class EscortPackageBuffer;

class TESPackage : public TESForm {
};

// src: modding community (TESObjectREFR: its BSHandleRefObject count, low 10 bits, at +0x28)
struct EscortReference {
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // 28
};

// src: modding community (ObjectRefHandle: a 32-bit handle; a reference with no handle count gets the null handle)
struct EscortRefHandle {
    uint32_t value;
};

// src: reasoned layout from this function: the load context, the buffer first; the buffer's +0x28 holds the reference
struct EscortPackageContext {
    EscortPackageBuffer* buffer;
};

void BGSLoadGameBuffer_LoadFormID(EscortPackageBuffer* buffer, uint32_t* formID);                       // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                    // TESForm::GetFormByID (modding-community name)
void* TESPackage_GetEscortPackageData(TESPackage* package);                                                // the package's value kept at +0x18
EscortReference* BGSLoadFormData_GetActor(void* value);                                             // the reference the buffer holds
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(EscortRefHandle* handle, EscortReference* reference);                 // makes a handle for the reference
extern uint32_t BSUntypedPointerHandle_21_5_hNull;                                                           // the null reference handle

// src: RTTI (.?AVEscortActorPackageData@@); fields from this function
struct EscortActorPackageDataView {
    void* vtable;
    uint32_t handle;         // 08
    uint32_t unk0C;
    TESPackage* package;     // 10
    void* unk18;             // 18
};

// src: RTTI (slot 6 of EscortActorPackageData's vtable); the function's name is not known. Reads the package (as a
// form ID, cast to TESPackage), keeps TESPackage_GetEscortPackageData's value for it at +0x18, and stores the handle of the reference
// the buffer holds at +0x08 (the null handle when it has none).
void EscortActorPackageData_LoadGame(EscortActorPackageDataView* data, EscortPackageContext* context)
{
    EscortPackageBuffer* buffer = context->buffer;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        data->package = dynamic_cast<TESPackage*>(static_cast<TESForm*>(TESForm_GetFormByNumericID(formID)));
    }
    data->unk18 = data->package ? TESPackage_GetEscortPackageData(data->package) : 0;
    EscortReference* reference = BGSLoadFormData_GetActor(reinterpret_cast<char*>(buffer) + 0x28);
    if (reference && !(reference->handleRefCount & 0x3FF)) {
        data->handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        EscortRefHandle handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, reference);
        data->handle = handle.value;
    }
}
}   // namespace ns_EscortActorPackageData_LoadGame

// @f4 0x140f53890
namespace ns_EscortPackage_lambda_7895b954_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool EscortPackage_lambda_7895b954_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_EscortPackage_lambda_7895b954_operator_call

// @f4 0x140f53910
namespace ns_EscortPackage_lambda_541f6a39_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool EscortPackage_lambda_541f6a39_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_EscortPackage_lambda_541f6a39_operator_call

// @f4 0x140f539a0
namespace ns_EscortPackage_lambda_85403eeb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EscortPackage_lambda_85403eeb_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_EscortPackage_lambda_85403eeb_operator_call

// @f4 0x140f539f0
namespace ns_EscortPackage_lambda_85403eeb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EscortPackage_lambda_85403eeb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_EscortPackage_lambda_85403eeb_helper_func_cdecl

// @f4 0x140f53a70
namespace ns_EscortPackage_lambda_48c60ffb_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EscortPackage_lambda_48c60ffb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_EscortPackage_lambda_48c60ffb_operator_call

// @f4 0x140f53a90
namespace ns_EscortPackage_lambda_48c60ffb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool EscortPackage_lambda_48c60ffb_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_EscortPackage_lambda_48c60ffb_helper_func_cdecl

// @f4 0x140f53ac0
namespace ns_EscortActorPackageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class EscortActorPackageData;

void EscortActorPackageData_dtor(EscortActorPackageData* object);  // EscortActorPackageData's destructor

// src: RTTI (slot 0 of EscortActorPackageData's vtable, .?AVEscortActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EscortActorPackageData* object, unsigned int flags)
{
    EscortActorPackageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EscortActorPackageData_scalar_deleting_dtor

// @f4 0x140f53b20
namespace ns_EscortActorPackageData_GetPackageType {
class EscortActorPackageData;

unsigned int EscortActorPackageData_GetPackageType(const EscortActorPackageData*)
{
    return 0x2u;
}
}   // namespace ns_EscortActorPackageData_GetPackageType

// @f4 0x142ab1b70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage

// @f4 0x142ab1ba0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_EscortPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_EscortPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_EscortPackage

// @f4 0x142ab1bb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage

// @f4 0x142ab1bc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage

// @f4 0x142ab1bd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage

// @f4 0x142ab1be0
namespace ns_init_DEG_15_EscortPackage {
extern float DEG_1_EscortPackage;
extern float DEG_15_EscortPackage;

// Derives one global setting from another at startup.
void init_DEG_15_EscortPackage()
{
    DEG_15_EscortPackage = DEG_1_EscortPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_EscortPackage

// @f4 0x142ab1c00
namespace ns_init_DEG_1_EscortPackage {
extern float DEG_TO_RAD_EscortPackage;
extern float DEG_1_EscortPackage;

void init_DEG_1_EscortPackage()
{
    DEG_1_EscortPackage = DEG_TO_RAD_EscortPackage;
}
}   // namespace ns_init_DEG_1_EscortPackage

// @f4 0x142ab1c20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EscortPackage {
extern unsigned char EmptyIdentifierSC_EscortPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_EscortPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_EscortPackage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EscortPackage

// @f4 0x142ab1c30
namespace ns_init_bhkConvert_fBS2HkScaleSC_EscortPackage {
extern float fHk2BSScaleSC_EscortPackage;
extern float fBS2HkScaleSC_EscortPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_EscortPackage()
{
    fBS2HkScaleSC_EscortPackage = 1.0f / fHk2BSScaleSC_EscortPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_EscortPackage

// @f4 0x142ab1c50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EscortPackage {
extern float DEG_15_EscortPackage;
extern float fMaxAngleToConsiderForwardC_EscortPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_EscortPackage()
{
    fMaxAngleToConsiderForwardC_EscortPackage = DEG_15_EscortPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EscortPackage

// @f4 0x142ab1c70
namespace ns_init_Movement_Constants_fSmallAngleS_EscortPackage {
extern float DEG_1_EscortPackage;
extern float fSmallAngleS_EscortPackage;

void init_Movement_Constants_fSmallAngleS_EscortPackage()
{
    fSmallAngleS_EscortPackage = DEG_1_EscortPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_EscortPackage

// @f4 0x142ab1c90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EscortPackage {
extern float DEG_1_EscortPackage;
extern float fSmallAngleSpeedS_EscortPackage;

void init_Movement_Constants_fSmallAngleSpeedS_EscortPackage()
{
    fSmallAngleSpeedS_EscortPackage = DEG_1_EscortPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EscortPackage

// @f4 0x142ab1cb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_EscortPackage {
extern float fBS2HkScaleSC_EscortPackage;
extern float vBS2HkScaleSC_EscortPackage;
extern float vBS2HkScaleSC_m128_f32_1_EscortPackage;
extern float vBS2HkScaleSC_m128_f32_2_EscortPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_EscortPackage()
{
    vBS2HkScaleSC_EscortPackage = fBS2HkScaleSC_EscortPackage;
    vBS2HkScaleSC_m128_f32_1_EscortPackage = fBS2HkScaleSC_EscortPackage;
    vBS2HkScaleSC_m128_f32_2_EscortPackage = fBS2HkScaleSC_EscortPackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_EscortPackage

// @f4 0x142ab1ce0
namespace ns_init_bhkConvert_vHk2BSScaleSC_EscortPackage {
extern float fHk2BSScaleSC_EscortPackage;
extern float vHk2BSScaleSC_EscortPackage;
extern float vHk2BSScaleSC_m128_f32_1_EscortPackage;
extern float vHk2BSScaleSC_m128_f32_2_EscortPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_EscortPackage()
{
    vHk2BSScaleSC_EscortPackage = fHk2BSScaleSC_EscortPackage;
    vHk2BSScaleSC_m128_f32_1_EscortPackage = fHk2BSScaleSC_EscortPackage;
    vHk2BSScaleSC_m128_f32_2_EscortPackage = fHk2BSScaleSC_EscortPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_EscortPackage

// @f4 0x142be6700
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage {
// atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EscortPackage

// @f4 0x142be6760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EscortPackage

// @f4 0x142be6770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EscortPackage

// @f4 0x142be6780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EscortPackage
