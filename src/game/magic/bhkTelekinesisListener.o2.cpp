// Functions of game/magic/bhkTelekinesisListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c56ac0
namespace ns_lambda_3917b636_operator_call_bhkTelekinesisListener {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_bhkTelekinesisListener(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_bhkTelekinesisListener

// @f4 0x140c56b10
namespace ns_lambda_4b841932_operator_call_bhkTelekinesisListener {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_bhkTelekinesisListener(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_bhkTelekinesisListener

// @f4 0x140c56b60
namespace ns_bhkTelekinesisListener_SubscribeForContacts {
extern unsigned char bhkTelekinesisListener_onContactImpulseEvent_address[];
extern unsigned char string_751[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(__int64, __int64, __int64);
__int64 hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(__int64, int, int);
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);
__int64 bhkNPCollisionObject_AccessWorld();

void bhkTelekinesisListener_SubscribeForContacts(__int64 value)
{
    __int64 value2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    value2 = bhkNPCollisionObject_AccessWorld();
    value3 = value2;
    if (value2 != 0) {
        value4 = value2;
        value5 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            hknpBSWorld_markForWrite(value4);
        } else {
            value4 = 0;
            value5 = (unsigned int)value4 + 2;
        }
        hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(value3, 3, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(value, (__int64)&value7)), (__int64)bhkTelekinesisListener_onContactImpulseEvent_address, (__int64)string_751);
        if (value4 != 0) {
            value6 = value4;
            if (value5 == 0) {
                hknpBSWorld_unmarkForRead(value6);
                goto done;
            }
            hknpBSWorld_unmarkForWrite(value6);
        }
        done:;
    }
}
}   // namespace ns_bhkTelekinesisListener_SubscribeForContacts

// @f4 0x140c56c30
namespace ns_bhkTelekinesisListener_UnsubscribeForContacts {
// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}

    unsigned int m_serialAndIndex;
};

// src: Havok (hknpEventType)
struct hknpEventType
{
    enum Enum
    {
        CONTACT_IMPULSE = 3
    };
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: Havok (hkSignal)
class hkSignal
{
public:
    hkBool unsubscribeInternal(void* object, const void* method, int methodSize);
};

// src: Havok (hknpEventSignal: hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>)
struct hknpEventSignal : public hkSignal
{
    typedef void (*Callback)(const hknpEventHandlerInput&, const hknpEvent&);

    hkBool unsubscribe(Callback callback) { return unsubscribeInternal(0, &callback, sizeof(callback)); }
};

// src: Havok (hknpWorld)
class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::markForWrite
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForWrite
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForRead

// Set while this thread is inside the Havok step, so the world is not marked again.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Marks a world for writing for the lifetime of the object, unless this thread is inside the Havok step.  Reasoned name.
struct bhkWorldWriteScope
{
    enum Mode
    {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldWriteScope(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(MODE_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            eMode = MODE_NONE;
        }
    }

    ~bhkWorldWriteScope()
    {
        if (pWorld)
        {
            if (eMode == MODE_READ)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int eMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apColObj) throw();  // bhkNPCollisionObject::AccessWorld (src: PC_PDB_2019)

namespace bhkTelekinesisListener
{
    void onContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
    void UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw();
}

// src: PC_PDB_2019 0x140c56c30
// Stops listening for the contact impulses of the collision object's body.
void bhkTelekinesisListener::UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw()
{
    hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(apColObj);
    if (pWorld)
    {
        bhkWorldWriteScope kLock(pWorld);
        hknpEventSignal& kSignal = pWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, apColObj->GetBodyId());
        kSignal.unsubscribe(onContactImpulseEvent);
    }
}
}   // namespace ns_bhkTelekinesisListener_UnsubscribeForContacts

// @f4 0x140c56d10
namespace ns_bhkTelekinesisListener_onContactImpulseEvent {
struct RefCounted {
    virtual void vf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Form {
    char pad[0x20];
    RefCounted ref;
};

struct Link {
    char pad[16];
    void* owner;
    void* GetOwner() const { return owner; }
};

struct Entry {
    char pad[0x88];
    Link* link;
};

struct Table {
    char pad[0x20];
    Entry* entries;
    char pad28[0x668];
    char lock[8];
};

struct Selector {
    Table* table;
    char pad[0x18];
    int side;
};

struct IdPair {
    char pad[8];
    int ids[2];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* lock);
void hknpThreadSafetyCheck_releaseReadAccess(void* lock);
Form* TESObjectREFR_FindReferenceFor3D(void* owner);

void bhkTelekinesisListener_onContactImpulseEvent(Selector* selector, IdPair* pair)
{
    if (pair->ids[0] == 0x7FFFFFFF || pair->ids[1] == 0x7FFFFFFF)
        return;
    Table* table = selector->table;
    unsigned int which = 1 - selector->side;
    __int64 id = pair->ids[which];
    hknpThreadSafetyCheck_acquireReadAccess(table->lock);
    Entry* entry = &table->entries[id];
    hknpThreadSafetyCheck_releaseReadAccess(table->lock);
    Link* link = entry->link;
    void* owner = link ? link->GetOwner() : 0;
    if (owner) {
        Form* form = TESObjectREFR_FindReferenceFor3D(owner);
        if (form) {
            _InterlockedIncrement(&form->ref.refCount);
            RefCounted* ref = &form->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_bhkTelekinesisListener_onContactImpulseEvent

// @f4 0x140c56de0
namespace ns_lambda_76432766_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_76432766_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_76432766_operator_call

// @f4 0x140c56e60
namespace ns_lambda_87c73fc5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_87c73fc5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_87c73fc5_operator_call

// @f4 0x140c56ef0
namespace ns_lambda_2492ca07_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_2492ca07_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_2492ca07_operator_call

// @f4 0x140c56f10
namespace ns_lambda_2492ca07_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_2492ca07_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_2492ca07_helper_func_cdecl

// @f4 0x140c56f60
namespace ns_lambda_b5208c86_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5208c86_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_b5208c86_operator_call

// @f4 0x140c56fb0
namespace ns_lambda_b5208c86_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5208c86_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_b5208c86_helper_func_cdecl
