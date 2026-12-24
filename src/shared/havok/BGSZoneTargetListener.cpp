// Functions of shared/havok/BGSZoneTargetListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140630040
namespace ns_BGSZoneTargetListener_RemoveZoneEntry {
// One zone in the listener's list.  src: PC_PDB_2019 0x140630040
class ZoneEntry {
public:
    virtual ~ZoneEntry();

    uint8_t m_pad008[8];
    ZoneEntry* m_pNext;    // +0x10
    uint8_t m_pad018[8];
    void* m_pTargets;      // +0x20
};

// Tracks the zones a reference is inside.  src: PC_PDB_2019 0x140630040
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();

    ZoneEntry* pZones;     // +0x08

protected:
    // Unlinks one zone and releases it.  src: PC_PDB_2019 0x140630040
    void RemoveZoneEntry(ZoneEntry* apZone);
};

// Unlinks the zone from the singly linked list and deletes it.
void BGSZoneTargetListener::RemoveZoneEntry(ZoneEntry* apZone)
{
    if (!apZone)
        return;

    ZoneEntry* pHead = pZones;
    if (apZone == pHead)
    {
        pHead = apZone->m_pNext;
    }
    else
    {
        ZoneEntry* pNode = pHead;
        ZoneEntry* pNext = 0;
        while (pNode && apZone != (pNext = pNode->m_pNext))
            pNode = pNext;

        if (pNode)
            pNode->m_pNext = pNext->m_pNext;
    }

    pZones = pHead;
    delete apZone;
}
}   // namespace ns_BGSZoneTargetListener_RemoveZoneEntry

// @f4 0x1406300a0
namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener_2 {
struct Node {
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    void* unk20;
};

struct List {
    uint64_t field00;
    Node* head;
};

void ZoneEntry_RemoveTarget(Node* node, uint32_t* value);

void BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener_2(List* list, Node* node, uint32_t* value)
{
    uint32_t v = *value;
    if (v == 0)
        return;

    if (node->unk20 != 0)
    {
        uint32_t local = v;
        ZoneEntry_RemoveTarget(node, &local);
    }

    if (node->unk20 != 0)
        return;

    Node* head = list->head;
    Node* replacement;

    if (node == head)
    {
        replacement = node->next;
    }
    else
    {
        replacement = head;
        Node* current = head;
        while (current)
        {
            Node* next = current->next;
            if (node == next)
            {
                current->next = next->next;
                break;
            }
            current = next;
        }
    }

    list->head = replacement;
    node->unk00(1);
}
}   // namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener_2

// @f4 0x140630140
namespace ns_lambda_b291a72a_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b291a72a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_b291a72a_operator_call

// @f4 0x1406301c0
namespace ns_lambda_d04ac3a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d04ac3a2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d04ac3a2_operator_call

// @f4 0x140630250
namespace ns_lambda_8aece887_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_8aece887_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_8aece887_operator_call

// @f4 0x1406302a0
namespace ns_lambda_8aece887_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8aece887_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_8aece887_helper_func_cdecl

// @f4 0x140630320
namespace ns_lambda_fa282fbf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_fa282fbf_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_fa282fbf_operator_call

// @f4 0x140630340
namespace ns_lambda_fa282fbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fa282fbf_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_fa282fbf_helper_func_cdecl

// @f4 0x140630390
namespace ns_BSPrecisionTimeStamp_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 BSPrecisionTimer_GetTimer();

Object* BSPrecisionTimeStamp_ctor(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	apThis->u0 = r0;
	return apThis;
}
}   // namespace ns_BSPrecisionTimeStamp_ctor

// @f4 0x1406303b0
namespace ns_TrapTargetEntry_ctor {
extern __m128 g_vectorfConstants_2_m128_f32_0;

uint64_t BSPrecisionTimer_GetTimer();   // BSPrecisionTimer::GetTimer

class TESObjectREFR;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

struct Box
{
	Box() { a = g_vectorfConstants_2_m128_f32_0; b = g_vectorfConstants_2_m128_f32_0; }
	__m128 a;
	__m128 b;
};

// src: RTTI (class name)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahRef), size(0) {}
	virtual ~TargetEntry() throw();

	Box box;
	uint32_t size;
};

// src: RTTI (class name)
class TrapTargetEntry : public TargetEntry
{
public:
	TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw();
	virtual ~TrapTargetEntry() throw();

	uint64_t kTrapEventTimer;
};

// src: PC_PDB_2019 0x1406303b0
TrapTargetEntry::TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw()
	: TargetEntry(ahRef, aBodyId), kTrapEventTimer(BSPrecisionTimer_GetTimer())
{
	kTrapEventTimer = BSPrecisionTimer_GetTimer();
}
}   // namespace ns_TrapTargetEntry_ctor

// @f4 0x140630450
namespace ns_TargetEntry_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* TargetEntry_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_TargetEntry_operator_new

// @f4 0x1406304a0
namespace ns_TargetEntry_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TargetEntry_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_TargetEntry_operator_delete

// @f4 0x1406304f0
namespace ns_bhkTTNode_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char bhkTTNode_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* bhkTTNode_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &bhkTTNode_vftable;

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
}   // namespace ns_bhkTTNode_scalar_deleting_dtor

// @f4 0x140630540
namespace ns_BGSZoneTargetListener_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ZoneTarget;

struct ZoneTargetLink
{
    virtual ~ZoneTargetLink();

    ZoneTarget* target;
    ZoneTargetLink* next;
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener()
    {
        ZoneTargetLink* link = targets;
        while (link)
        {
            ZoneTargetLink* next = link->next;
            delete link;
            link = next;
        }
        targets = 0;
    }

    BGSZoneTargetListener* BGSZoneTargetListener_scalar_deleting_dtor(uint32_t deleteFlags);

private:
    ZoneTargetLink* targets;
};

BGSZoneTargetListener* BGSZoneTargetListener::BGSZoneTargetListener_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->BGSZoneTargetListener::~BGSZoneTargetListener();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSZoneTargetListener_scalar_deleting_dtor

// @f4 0x1406305e0
namespace ns_TargetEntry_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bhkTTNode_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* TargetEntry_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = bhkTTNode_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_TargetEntry_scalar_deleting_dtor

// @f4 0x140630630
namespace ns_TrapTargetEntry_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bhkTTNode_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* TrapTargetEntry_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = bhkTTNode_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_TrapTargetEntry_scalar_deleting_dtor

// @f4 0x140630680
namespace ns_ZoneEntry_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bhkTTNode_vftable[];
extern unsigned char ZoneEntry_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ZoneEntry_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ZoneEntry_vftable;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m10;
            cur->vf0(1);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
    apArg1->m0 = bhkTTNode_vftable;
    apArg1->m20 = 0;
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
}   // namespace ns_ZoneEntry_scalar_deleting_dtor

// @f4 0x140630720
namespace ns_BGSZoneTargetListener_CreateTargetEntry {
class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned);
	static MemoryManager& GetSingleton();
protected:
	static void UpdateInitState(char* manager, uint32_t* state);
};

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
}
extern __m128 g_vectorfConstants_2_m128_f32_0;

class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) throw() : iBits(rhs.iBits) {}
	uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& rhs) throw() : H(rhs) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

struct hknpBodyIdBaseDiscriminant;
template <class T, T INVALID, class D>
struct hkHandle
{
	T m_value;
};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hkVector4f
{
	hkVector4f() throw() : m_quad(g_vectorfConstants_2_m128_f32_0) {}
	__m128 m_quad;
};

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId aBodyId, const T& aData) throw() : uiFlags(0), pNext(0), BodyId(aBodyId), Data(aData) {}
	virtual ~bhkTTNode() throw();

	uint32_t uiFlags;
	void* pNext;
	hknpBodyId BodyId;
	T Data;
};

// src: PC_PDB_2019 0x140630720 (layout)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), eMaterialAtHit(0) {}
	virtual ~TargetEntry() throw();

	hkVector4f PositionAtHit;
	hkVector4f VelocityAtHit;
	unsigned int eMaterialAtHit;
};

class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual void v1();
	virtual TargetEntry* CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId);
	void* pZones;
};

// src: PC_PDB_2019 0x140630720
TargetEntry* BGSZoneTargetListener::CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	void* memory = MemoryManager::GetSingleton().Allocate(0x50, 0x10, true);
	return memory ? new (memory) TargetEntry(ahZone, aBodyId) : 0;
}
}   // namespace ns_BGSZoneTargetListener_CreateTargetEntry

// @f4 0x1406307c0
namespace ns_BGSZoneTargetListener_CreateZoneEntry {
extern char MemoryManager_Instance_cbuffer;   // cbuffer
extern int MemoryManager_Instance_uiinitFence;    // uiinitFence

void MemoryManager_UpdateInitState(void* manager, int* state);   // MemoryManager::UpdateInitState

class TESObjectREFR;
class TargetEntry;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

// src: RTTI (class name)
class ZoneEntry : public bhkTTNode<REFRHandle>
{
public:
	ZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), pTargets(0) {}
	virtual ~ZoneEntry() throw();

	TargetEntry* pTargets;      // 0x20
};

// src: RTTI (class name)
class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual ZoneEntry* CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId);

	ZoneEntry* pZones;          // 0x08
};

// src: PC_PDB_2019 0x1406307c0
ZoneEntry* BGSZoneTargetListener::CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
	return memory ? new (memory) ZoneEntry(ahZone, aBodyId) : 0;
}
}   // namespace ns_BGSZoneTargetListener_CreateZoneEntry

// @f4 0x140630850
namespace ns_TargetEntry_DataSetupFinished {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void Run();  // vtable slot 1
    virtual void DataSetupFinished();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::DataSetupFinished()
{
}
}   // namespace ns_TargetEntry_DataSetupFinished

// @f4 0x140630860
namespace ns_bhkTTNode_GetEntry {
struct BSTreeNode {
    uint64_t unk00;
    uint64_t unk08;
    BSTreeNode* left;
    uint32_t key;
    uint32_t unk1c;
};

BSTreeNode* bhkTTNode_GetEntry(BSTreeNode* node, int key) {
    while (node != 0 && node->key != key)
        node = node->left;
    return node;
}
}   // namespace ns_bhkTTNode_GetEntry

// @f4 0x140630880
namespace ns_TargetEntry_GetTargetEntry {
struct TargetHandle
{
    uint32_t handle;
};

struct TargetEntry
{
    uint64_t unk00, unk08;
    TargetEntry* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry* TargetEntry_GetTargetEntry(TargetEntry* entry, TargetHandle* ahTarget)
{
    TargetHandle target = *ahTarget;
    TargetEntry* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace ns_TargetEntry_GetTargetEntry

// @f4 0x1406308a0
namespace ns_ZoneEntry_GetTargetEntry {
struct Key
{
    unsigned int value;
};

struct Entry
{
    unsigned char data[0x10];
    Entry* next;
    unsigned int flags;
    Key key;
};

struct EntryList
{
    unsigned char data[0x20];
    Entry* first;
};

extern "C" Entry* ZoneEntry_GetTargetEntry(const EntryList* list, const Key& key)
{
    const Key target = key;
    Entry* entry = list->first;
    while (entry && entry->key.value != target.value)
        entry = entry->next;
    return entry;
}
}   // namespace ns_ZoneEntry_GetTargetEntry

// @f4 0x1406308c0
namespace ns_ZoneEntry_GetZoneEntry_hknpBodyId {
// Reasoned: a singly linked list of entries keyed by id.
struct ZoneEntry_GetZoneEntry_hknpBodyId_Node
{
    uint8_t             unk00[0x10];
    ZoneEntry_GetZoneEntry_hknpBodyId_Node* next; // 0x10
    int32_t             id;   // 0x18
};

ZoneEntry_GetZoneEntry_hknpBodyId_Node* ZoneEntry_GetZoneEntry_hknpBodyId(ZoneEntry_GetZoneEntry_hknpBodyId_Node* node, int32_t id)
{
    for (; node; node = node->next)
    {
        if (node->id == id)
            break;
    }
    return node;
}
}   // namespace ns_ZoneEntry_GetZoneEntry_hknpBodyId

// @f4 0x1406308e0
namespace ns_bhkTTNode_QBodyId {
// bhkTTNode_QBodyId: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle bhkTTNode_QBodyId();
};

Handle Object::bhkTTNode_QBodyId()
{
    return Handle(handle);
}
}   // namespace ns_bhkTTNode_QBodyId

// @f4 0x1406308f0
namespace ns_TargetEntry_QNextEntry {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TargetEntry_QNextEntry(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_TargetEntry_QNextEntry

// @f4 0x140630900
namespace ns_ZoneEntry_QNextEntry {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ZoneEntry_QNextEntry(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_ZoneEntry_QNextEntry

// @f4 0x140630910
namespace ns_ZoneEntry_QTargetEntryList {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* ZoneEntry_QTargetEntryList(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_ZoneEntry_QTargetEntryList

// @f4 0x140630920
namespace ns_BGSZoneTargetListener_QZoneEntryList {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSZoneTargetListener_QZoneEntryList(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSZoneTargetListener_QZoneEntryList

// @f4 0x140630930
namespace ns_bhkTTNode_RemoveFromList {
// A linked list node.  src: reasoned name
struct Node
{
    char pad000[0x10];
    Node* m_p10;  // 0x10
};

// Unlinks the node from the list and returns the list head.
// src: reasoned name
void* bhkTTNode_RemoveFromList(Node* a1, Node* a2)
{
    if (a1 == a2)
        return a1->m_p10;

    Node* cur = a2;
    while (cur != NULL)
    {
        Node* next = cur->m_p10;
        if (a1 == next)
        {
            cur->m_p10 = next->m_p10;
            break;
        }
        cur = next;
    }

    return a2;
}
}   // namespace ns_bhkTTNode_RemoveFromList

// @f4 0x140630970
namespace ns_ZoneEntry_RemoveTarget {
struct ListNode
{
    virtual void* Destroy(uint32_t flags);

    uint64_t unk08;
    ListNode* next;
    uint32_t unk18;
    uint32_t id;
};

struct NodeOwner
{
    uint8_t unk00[0x20];
    ListNode* nodes;

    // Unlinks node from the list starting at head.
    static void Unlink(ListNode*& head, ListNode* node)
    {
        if (node == head)
        {
            head = node->next;
        }
        else
        {
            for (ListNode* previous = head; previous; previous = previous->next)
            {
                ListNode* candidate = previous->next;
                if (node == candidate)
                {
                    previous->next = candidate->next;
                    break;
                }
            }
        }
    }

    void ZoneEntry_RemoveTarget(const uint32_t& id);
};

// Removes and destroys the node with the given id.
void NodeOwner::ZoneEntry_RemoveTarget(const uint32_t& id)
{
    uint32_t key = id;
    ListNode* node = nodes;
    while (node && node->id != key)
        node = node->next;
    if (!node)
        return;
    ListNode* head = nodes;
    Unlink(head, node);
    nodes = head;
    node->Destroy(1);
}
}   // namespace ns_ZoneEntry_RemoveTarget

// @f4 0x1406309f0
namespace ns_BSPrecisionTimeStamp_Reset {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPrecisionTimeStamp_Reset(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
}
}   // namespace ns_BSPrecisionTimeStamp_Reset

// @f4 0x140630a10
namespace ns_TargetEntry_Run {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void Run();  // vtable slot 1
    virtual void DataSetupFinished();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::Run()
{
}
}   // namespace ns_TargetEntry_Run

// @f4 0x140630a20
namespace ns_ZoneEntry_Run {
// src: RTTI .?AVZoneEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ZoneEntry {
public:
    virtual void Run();  // vtable slot 2
};

// Does nothing in this class.
void ZoneEntry::Run()
{
}
}   // namespace ns_ZoneEntry_Run

// @f4 0x140630a30
namespace ns_bhkTTNode_SetFlags {
struct Record
{
    unsigned __int64 field00;
    unsigned int flags;
};

// src: reasoned - sets or clears the supplied mask in the record's flags.
void UpdateFlagMask(Record* record, unsigned int mask, bool enabled)
{
    if (enabled)
        record->flags |= mask;
    else
        record->flags &= ~mask;
}
}   // namespace ns_bhkTTNode_SetFlags

// @f4 0x140630a40
namespace ns_TargetEntry_SetMaterialAtHit {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[64];
    int value;
};

// Stores the incoming value into the object's field.
void TargetEntry_SetMaterialAtHit(Owner* p, int value) { p->value = value; }
}   // namespace ns_TargetEntry_SetMaterialAtHit

// @f4 0x140630a50
namespace ns_bhkTTNode_SetNext {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void bhkTTNode_SetNext(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace ns_bhkTTNode_SetNext

// @f4 0x140630a60
namespace ns_TargetEntry_SetPositionAtHit {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    __m128 value;
};
void TargetEntry_SetPositionAtHit(Record* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace ns_TargetEntry_SetPositionAtHit

// @f4 0x140630a70
namespace ns_TargetEntry_SetVelocityAtHit {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    __m128 value;
};
void TargetEntry_SetVelocityAtHit(Record* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace ns_TargetEntry_SetVelocityAtHit

// @f4 0x140630a80
namespace ns_hknpMotion_getLinearVelocity {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* hknpMotion_getLinearVelocity(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_hknpMotion_getLinearVelocity

// @f4 0x140630a90
namespace ns_hkVector4f_setZero4 {
void hkVector4f_setZero4(__m128* value)
{
    *value = _mm_setzero_ps();
}
}   // namespace ns_hkVector4f_setZero4
