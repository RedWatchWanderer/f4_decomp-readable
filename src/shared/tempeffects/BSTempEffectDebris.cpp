// Functions of shared/tempeffects/BSTempEffectDebris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14072f150
namespace ns_BSTempEffectDebris_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectDebris_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectDebris_lambda_3917b636_operator_call

// @f4 0x14072f1a0
namespace ns_BSTempEffectDebris_lambda_4b841932_operator_call {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char BSTempEffectDebris_lambda_4b841932_operator_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace ns_BSTempEffectDebris_lambda_4b841932_operator_call

// @f4 0x14072f1f0
namespace ns_BSTempEffectDebris_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned short u40;
	unsigned char u42;
};

extern void* BSTempEffectDebris_vftable[];
void BSTempEffect_ctor_TESObjectCELL(Object*, unsigned int, float);

Object* BSTempEffectDebris_ctor(Object* apThis)
{
	BSTempEffect_ctor_TESObjectCELL(apThis, 0, 0.0f);
	apThis->pVtable = BSTempEffectDebris_vftable;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u42 = 0;
	return apThis;
}
}   // namespace ns_BSTempEffectDebris_ctor

// @f4 0x14072f610
namespace ns_BSTempEffectDebris_dtor {
class BSTempEffectDebris;
class NiAVObject;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void BSTempEffectDebris_dtor(uint8_t *self);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class BSTempEffectDebris {
public:
    static void RemoveFromDebrisCounter(BSTempEffectDebris *);
};

extern uint8_t BSTempEffectDebris_vftable;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern uint8_t * TaskQueueInterface_pInstance;
void BSTempEffect_dtor(uint8_t *);

void TaskQueueInterface_QueueHavokRemove(uint8_t *, uint8_t *);

inline uint32_t decref_18(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BSTempEffectDebris_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)(self + 0x30);
    *(uint8_t ***)self = (uint8_t **)(&BSTempEffectDebris_vftable);
    if ((v2 != 0) && (v3 = *(int64_t **)(v2 + 0x28), v3 != (int64_t *)0x0)) {
        (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
    }
    TaskQueueInterface_QueueHavokRemove(TaskQueueInterface_pInstance,*(uint8_t **)(self + 0x30));
    if (self[0x40] != (uint8_t)0x0) {
        BSTempEffectDebris::RemoveFromDebrisCounter((BSTempEffectDebris *)(self));
    }
    ((BSPrecomputedVisibility::MultiCellVisibilityData *)(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData))->UnregisterDynamicObject((NiAVObject *)(*(uint8_t **)(self + 0x30)));
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        *(uint64_t *)(self + 0x30) = 0;
        v1 = v3 + 1;
        decref_18(v1, v3);
    }
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    BSTempEffect_dtor((uint8_t *)self);
    return;
}
}   // namespace ns_BSTempEffectDebris_dtor

// @f4 0x14072f6c0
namespace ns_BSTempEffectDebris_InitHavok {
class NiNode;
class Actor;
class BSFadeNode;
class bhkNPCollisionObject;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void V05();
    virtual BSFadeNode* IsFadeNode();

    bool GetSelectiveUpdate() const { return ((uiFlags >> 14) & 1) != 0; }

    char objectState[0x100];
    unsigned __int64 uiFlags;
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int i) const
    {
        if (usChildSize > i)
            return pChildren[i];
        return 0;
    }

    char nodeState[0x10];
    void* childVtable;
    NiAVObject** pChildren;
    unsigned short usChildMax;
    unsigned short usChildSize;
};

class BSFadeNode : public NiNode {
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObj) throw();
};

class CFilter {
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int uiFilter;
};

class hknpBSWorld;
class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot) throw();
    static bool SetCollisionGroup(NiAVObject* apObject, unsigned int aiGroup, bool abRecurse, bool abForce) throw();

    char worldState[0x60];
    hknpBSWorld* world;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self) throw();

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) throw() : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld() throw();
};

class TESForm {
public:
    virtual ~TESForm();
    char formState[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const throw();
};

class BSTempEffect {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual NiAVObject* Get3D() const throw();

    unsigned int uiRefCount;
    unsigned int uiPad0c;
    float fLifetime;
    TESObjectCELL* pCell;
    char effectState[0x10];
};

class BSTempEffectDebris : public BSTempEffect {
public:
    void InitHavok(TESObjectREFR* apSourceRef);

    NiAVObject* sp3D;
    const char* pFilename;
    bool bUseDebrisCounter;
    bool bForceDelete;
    bool b1stPerson;
};

// src: PC_PDB_2019 0x14072f6c0
void BSTempEffectDebris::InitHavok(TESObjectREFR* apSourceRef)
{
    NiAVObject* p3D = Get3D();
    NiAVObject* pObject = p3D;
    if (!p3D)
        return;


    BSFadeNode* pFadeNode = p3D->GetSelectiveUpdate() ? p3D->IsFadeNode() : 0;
    if (pFadeNode) {
        pObject = pFadeNode->GetAt(0);
    } else {
        NiNode* pNode = p3D->IsNode();
        if (!bhkNPCollisionObject::GetbhkNPCollisionObject(p3D) && pNode && pNode->usChildSize != 0) {
            NiAVObject* pChild = pNode->pChildren[0];
            if (pChild) {
                pObject = pChild;
                if (!bhkNPCollisionObject::GetbhkNPCollisionObject(pChild)) {
                    pChild = pNode->GetAt(1);
                    if (pChild)
                        pObject = pChild;
                }
            }
        }
    }

    if (!pObject || !pCell)
        return;

    bhkWorld* pWorld = pCell->GetHavokWorld();
    if (!pWorld)
        return;

    WorldLock lock(pWorld);
    pWorld->AddObjectsAndMoveController(pObject, p3D);
    Actor* pActor = apSourceRef ? apSourceRef->AsActor() : 0;
    if (pActor)
        bhkWorld::SetCollisionGroup(pObject, pActor->GetCollisionFilter().GetSystemGroup(), true, true);
}
}   // namespace ns_BSTempEffectDebris_InitHavok

// @f4 0x14072f9e0
namespace ns_BSTempEffectDebris_Get3D {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTempEffectDebris_Get3D(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BSTempEffectDebris_Get3D

// @f4 0x14072f9f0
namespace ns_BSTempEffectDebris_AddtoDebrisCounter {
// A node of the global doubly-linked list.  src: reasoned from the field accesses.
struct ListNode {
    ListNode* next;   // +0x00
    ListNode* prev;   // +0x08
    void*     value;  // +0x10
};

// The global pool whose second virtual slot hands out a fresh node.  src: reasoned.
struct NodeAllocator {
    virtual void*     slot0();
    virtual ListNode* allocate();
};

extern NodeAllocator BSTempEffectDebris_DebrisLimitList;  // allocator object (vtable at +0)
extern ListNode*     BSTempEffectDebris_DebrisLimitList_m_pkHead;  // list head
extern ListNode*     BSTempEffectDebris_DebrisLimitList_m_pkTail;  // list tail
extern uint32_t      BSTempEffectDebris_DebrisLimitList_m_uiCount;  // element count

// BSTempEffectDebris_AddtoDebrisCounter: insert value at the head of the global list.
// Name unknown; kept as the address placeholder (Q9).
void BSTempEffectDebris_AddtoDebrisCounter(void* value) {
    if (!value)
        return;

    NodeAllocator* allocator = &BSTempEffectDebris_DebrisLimitList;
    ListNode* node = allocator->allocate();
    node->value = value;
    node->prev = nullptr;
    node->next = BSTempEffectDebris_DebrisLimitList_m_pkHead;

    if (BSTempEffectDebris_DebrisLimitList_m_pkHead) {
        BSTempEffectDebris_DebrisLimitList_m_pkHead->prev = node;
        ++BSTempEffectDebris_DebrisLimitList_m_uiCount;
        BSTempEffectDebris_DebrisLimitList_m_pkHead = node;
    } else {
        ++BSTempEffectDebris_DebrisLimitList_m_uiCount;
        BSTempEffectDebris_DebrisLimitList_m_pkTail = node;
        BSTempEffectDebris_DebrisLimitList_m_pkHead = node;
    }
}
}   // namespace ns_BSTempEffectDebris_AddtoDebrisCounter

// @f4 0x14072fa70
namespace ns_BSTempEffectDebris_RemoveFromDebrisCounter {
// A node of the global list: next, previous and the item.
struct GlobalListNode {
    GlobalListNode* next;   // 00
    GlobalListNode* prev;   // 08
    void* item;             // 10
};

// The global list: its node allocator interface (slot 2 frees a node), head, tail and count.
class GlobalList {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void FreeNode(GlobalListNode* node);  // 2

    GlobalListNode* head;   // 08
    GlobalListNode* tail;   // 10
    uint32_t count;         // 18
};

extern GlobalList BSTempEffectDebris_DebrisLimitList;  // the list

// The list as its node allocator interface.
inline GlobalList* GlobalListAllocator()
{
    return &BSTempEffectDebris_DebrisLimitList;
}

// src: reasoned name (removes an item from a global list; the real name is not known yet).
// Removes the last node holding the item (searching from the tail), relinking its neighbours or the list's ends,
// and frees it.
void BSTempEffectDebris_RemoveFromDebrisCounter(void* item)
{
    if (!item || !BSTempEffectDebris_DebrisLimitList.count) {
        return;
    }
    GlobalListNode* tail = BSTempEffectDebris_DebrisLimitList.tail;
    bool removed = false;
    GlobalListNode* node = tail;
    while (node && !removed) {
        if (node->item == item) {
            GlobalListNode* head = BSTempEffectDebris_DebrisLimitList.head;
            GlobalListNode* current = node;
            if (node == head) {
                GlobalListNode* newHead = head->next;
                node = node->next;
                BSTempEffectDebris_DebrisLimitList.head = newHead;
                if (BSTempEffectDebris_DebrisLimitList.head) {
                    BSTempEffectDebris_DebrisLimitList.head->prev = NULL;
                } else {
                    BSTempEffectDebris_DebrisLimitList.tail = NULL;
                }
                GlobalListAllocator()->FreeNode(head);
            } else if (node == tail) {
                BSTempEffectDebris_DebrisLimitList.tail = tail->prev;
                node = NULL;
                if (BSTempEffectDebris_DebrisLimitList.tail) {
                    BSTempEffectDebris_DebrisLimitList.tail->next = NULL;
                } else {
                    BSTempEffectDebris_DebrisLimitList.head = NULL;
                }
                GlobalListAllocator()->FreeNode(tail);
            } else {
                GlobalListNode* prev = node->prev;
                GlobalListNode* next = node->next;
                node = next;
                if (prev) {
                    prev->next = next;
                }
                if (next) {
                    next->prev = prev;
                }
                GlobalListAllocator()->FreeNode(current);
            }
            --BSTempEffectDebris_DebrisLimitList.count;
            tail = BSTempEffectDebris_DebrisLimitList.tail;
            removed = true;
        } else {
            node = node->prev;
        }
    }
}
}   // namespace ns_BSTempEffectDebris_RemoveFromDebrisCounter

// @f4 0x14072fb90
namespace ns_BSTempEffectDebris_LimitDebrisObjects {
struct QueueItem {
    uint8_t unk00[0x41];
    bool expired;
};

struct QueueNode {
    void* unk00;
    QueueNode* next;
    QueueItem* item;
};

struct ItemQueue {
    QueueNode* head;
    uint32_t count;
};

extern ItemQueue BSTempEffectDebris_DebrisLimitList_m_pkTail;
extern uint32_t iDebrisMaxCount_uValue_str;

// Marks the oldest items beyond the limit as expired.
void BSTempEffectDebris_LimitDebrisObjects() {
    uint32_t count = BSTempEffectDebris_DebrisLimitList_m_pkTail.count;
    if (count && count > iDebrisMaxCount_uValue_str) {
        int32_t excess = count - iDebrisMaxCount_uValue_str;
        for (QueueNode* node = BSTempEffectDebris_DebrisLimitList_m_pkTail.head; node && excess > 0; node = node->next) {
            QueueItem* item = node->item;
            if (item) {
                item->expired = true;
                --excess;
            }
        }
    }
}
}   // namespace ns_BSTempEffectDebris_LimitDebrisObjects

// @f4 0x14072fbe0
namespace ns_BSTempEffectDebris_lambda_aab271de_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSTempEffectDebris_lambda_aab271de_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSTempEffectDebris_lambda_aab271de_ctor

// @f4 0x14072fbf0
namespace ns_BSTempEffectDebris_lambda_aab271de_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectDebris_lambda_aab271de_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectDebris_lambda_aab271de_operator_call

// @f4 0x14072fc70
namespace ns_BSTempEffectDebris_lambda_e6675e91_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectDebris_lambda_e6675e91_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectDebris_lambda_e6675e91_operator_call

// @f4 0x14072fd00
namespace ns_BSTempEffectDebris_lambda_f57227a3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSTempEffectDebris_lambda_f57227a3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BSTempEffectDebris_lambda_f57227a3_operator_call

// @f4 0x14072fd20
namespace ns_BSTempEffectDebris_lambda_f57227a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTempEffectDebris_lambda_f57227a3_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BSTempEffectDebris_lambda_f57227a3_helper_func_cdecl

// @f4 0x14072fd70
namespace ns_BSTempEffectDebris_lambda_2a5ef3b9_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectDebris_lambda_2a5ef3b9_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BSTempEffectDebris_lambda_2a5ef3b9_operator_call

// @f4 0x14072fdc0
namespace ns_BSTempEffectDebris_lambda_2a5ef3b9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectDebris_lambda_2a5ef3b9_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BSTempEffectDebris_lambda_2a5ef3b9_helper_func_cdecl

// @f4 0x14072fec0
namespace ns_BSList_BSTempEffectDebris_dtor {
extern "C" void* BSPointerListBase_BSTempEffectDebris_vftable;
extern "C" void* BSListBase_BSTempEffectDebris_vftable;

struct BSListBase {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node {
    Node* next;
};

extern "C" void BSList_BSTempEffectDebris_dtor(BSListBase* self)
{
    Node* node = static_cast<Node*>(self->head);
    self->vtable = &BSPointerListBase_BSTempEffectDebris_vftable;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &BSListBase_BSTempEffectDebris_vftable;
}
}   // namespace ns_BSList_BSTempEffectDebris_dtor

// @f4 0x14072ff30
namespace ns_BSPointerListBase_BSTempEffectDebris_dtor {
extern "C" void* BSPointerListBase_BSTempEffectDebris_vftable;
extern "C" void* BSListBase_BSTempEffectDebris_vftable;

struct BSListBase {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node {
    Node* next;
};

extern "C" void BSPointerListBase_BSTempEffectDebris_dtor(BSListBase* self)
{
    Node* node = static_cast<Node*>(self->head);
    self->vtable = &BSPointerListBase_BSTempEffectDebris_vftable;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &BSListBase_BSTempEffectDebris_vftable;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_dtor

// @f4 0x14072ff90
namespace ns_BSList_BSTempEffectDebris_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSPointerListBase_BSTempEffectDebris_vftable;
extern "C" void* BSListBase_BSTempEffectDebris_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
};

struct Cls {
    void* vtable;
    Node* head;
    void* unk10;
    uint32_t count;
};

extern "C" Cls* BSList_BSTempEffectDebris_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    Node* node = self->head;
    self->vtable = &BSPointerListBase_BSTempEffectDebris_vftable;
    if (node != nullptr) {
        do {
            void** vt = *reinterpret_cast<void***>(self);
            Node* cur = node;
            node = node->next;
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &BSListBase_BSTempEffectDebris_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSList_BSTempEffectDebris_scalar_deleting_dtor

// @f4 0x140730040
namespace ns_BSListBase_BSTempEffectDebris_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSListBase_BSTempEffectDebris_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSListBase_BSTempEffectDebris_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSListBase_BSTempEffectDebris_vftable;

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
}   // namespace ns_BSListBase_BSTempEffectDebris_scalar_deleting_dtor

// @f4 0x140730090
namespace ns_BSPointerListBase_BSTempEffectDebris_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSPointerListBase_BSTempEffectDebris_vftable;
extern "C" void* BSListBase_BSTempEffectDebris_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
};

struct Cls {
    void* vtable;
    Node* head;
    void* unk10;
    uint32_t count;
};

extern "C" Cls* BSPointerListBase_BSTempEffectDebris_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    Node* node = self->head;
    self->vtable = &BSPointerListBase_BSTempEffectDebris_vftable;
    if (node != nullptr) {
        do {
            void** vt = *reinterpret_cast<void***>(self);
            Node* cur = node;
            node = node->next;
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &BSListBase_BSTempEffectDebris_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_scalar_deleting_dtor

// @f4 0x140730140
namespace ns_BSTempEffectDebris_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectDebris_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectDebris_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectDebris_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTempEffectDebris_scalar_deleting_dtor

// @f4 0x1407301a0
namespace ns_BSPointerListBase_BSTempEffectDebris_AddHead {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSPointerListBase_BSTempEffectDebris_AddHead(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(arg1)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value3;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(callResult1) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value8 == 0)) {
        *reinterpret_cast<uint64_t*>(value8 + 0x8) = callResult1;
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
    return callResult1;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_AddHead

// @f4 0x140730240
namespace ns_BSPointerListBase_BSTempEffectDebris_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSPointerListBase_BSTempEffectDebris_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* ptr)
{
    ptr->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_DeleteItem

// @f4 0x1407302c0
namespace ns_BSTempEffectDebris_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTempEffectDebris_ms_RTTI;

class BSTempEffectDebris {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectDebris::GetRTTI() const
{
    return &BSTempEffectDebris_ms_RTTI;
}
}   // namespace ns_BSTempEffectDebris_GetRTTI

// @f4 0x1407302d0
namespace ns_BSListBase_BSTempEffectDebris_GetSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BSListBase_BSTempEffectDebris_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSListBase_BSTempEffectDebris_GetSize

// @f4 0x1407302e0
namespace ns_BSListBase_BSTempEffectDebris_GetTailPos {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSListBase_BSTempEffectDebris_GetTailPos(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BSListBase_BSTempEffectDebris_GetTailPos

// @f4 0x1407302f0
namespace ns_BSTempEffectDebris_GetType {
// src: RTTI .?AVBSTempEffectDebris@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectDebris {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 5 for this class.
uint32_t BSTempEffectDebris::GetType()
{
    return 5;
}
}   // namespace ns_BSTempEffectDebris_GetType

// @f4 0x140730300
namespace ns_BSListBase_BSTempEffectDebris_IsEmpty {
// BSListBase_BSTempEffectDebris_IsEmpty: whether the 32-bit value at +0x18 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t value;  // 18

    bool BSListBase_BSTempEffectDebris_IsEmpty();
};

bool Object::BSListBase_BSTempEffectDebris_IsEmpty()
{
    return value == 0;
}
}   // namespace ns_BSListBase_BSTempEffectDebris_IsEmpty

// @f4 0x140730310
namespace ns_BSPointerListBase_BSTempEffectDebris_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSPointerListBase_BSTempEffectDebris_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_NewItem

// @f4 0x140730350
namespace ns_BSListBase_BSTempEffectDebris_RemoveAll {
// Layout of BSListItem from PDB 1.10.155 (src: data/pdb155_types.h)
struct BSListItem
{
    BSListItem *m_pkNext;   // 0x00
    BSListItem *m_pkPrev;   // 0x08
    void *m_element;        // 0x10
};

// Layout of BSListBase from PDB 1.10.155 (src: data/pdb155_types.h)
// VTable slots:
//   0: dtr_BSListBase (destructor)
//   1: NewItem
//   2: DeleteItem
struct BSListBase
{
    virtual ~BSListBase();              // 0x00 slot 0
    virtual BSListItem *NewItem();      // slot 1
    virtual void DeleteItem(BSListItem *); // slot 2
    BSListItem *m_pkHead;               // 0x08
    BSListItem *m_pkTail;               // 0x10
    unsigned int m_uiCount;             // 0x18
};

// BSListBase_BSTempEffectDebris_RemoveAll: BSListBase<BSTempEffectDebris *>::RemoveAll  // src: PDB 1.10.155
void BSListBase_BSTempEffectDebris_RemoveAll(BSListBase *apList)
{
    BSListItem *pkCurrent = apList->m_pkHead;
    while (pkCurrent != nullptr)
    {
        BSListItem *pkItem = pkCurrent;
        pkCurrent = pkCurrent->m_pkNext;
        apList->DeleteItem(pkItem);
    }
    apList->m_uiCount = 0;
    apList->m_pkHead = nullptr;
    apList->m_pkTail = nullptr;
}
}   // namespace ns_BSListBase_BSTempEffectDebris_RemoveAll

// @f4 0x1407303a0
namespace ns_BSPointerListBase_BSTempEffectDebris_RemoveHead {
// Adapted from the saved reviewed reference; original concrete FO4 type is unknown.
struct Node { Node* next; Node* previous; void* data; };
struct List {
 virtual void slot0(); virtual void slot1(); virtual void release(Node*);
 Node* head; Node* tail; unsigned int count;
 void* BSPointerListBase_BSTempEffectDebris_RemoveHead();
};
void* List::BSPointerListBase_BSTempEffectDebris_RemoveHead() {
 Node* item=head; head=head->next;
 if(head) head->previous=0; else tail=0;
 void* result=item->data; release(item); --count; return result;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_RemoveHead

// @f4 0x1407303f0
namespace ns_BSPointerListBase_BSTempEffectDebris_RemovePos {
class BSTempEffectDebris;

template <class T>
struct BSPointerListItem
{
	BSPointerListItem* m_pkNext;  // 00
	BSPointerListItem* m_pkPrev;  // 08
	T m_element;                  // 10
};

template <class T>
class BSPointerListBase
{
public:
	typedef BSPointerListItem<T> Item;
	virtual void Unk00();
	virtual void Unk01();
	virtual void DeleteItem(Item* pkItem);  // 10

	T RemovePos(void*& kPos);

	Item* m_pkHead;      // 08
	Item* m_pkTail;      // 10
	unsigned m_uiCount;  // 18
};

// src: PC_PDB_2019 0x1407303f0
template <>
BSTempEffectDebris* BSPointerListBase<BSTempEffectDebris*>::RemovePos(void*& kPos)
{
	Item* pkNode = static_cast<Item*>(kPos);
	if (pkNode == m_pkHead) {
		kPos = pkNode->m_pkNext;
		pkNode = m_pkHead;
		m_pkHead = pkNode->m_pkNext;
		if (m_pkHead)
			m_pkHead->m_pkPrev = 0;
		else
			m_pkTail = 0;
	} else if (pkNode == m_pkTail) {
		kPos = 0;
		pkNode = m_pkTail;
		m_pkTail = pkNode->m_pkPrev;
		if (m_pkTail)
			m_pkTail->m_pkNext = 0;
		else
			m_pkHead = 0;
	} else {
		Item* pkPrev = pkNode->m_pkPrev;
		Item* pkNext = pkNode->m_pkNext;
		kPos = pkNext;
		if (pkPrev)
			pkPrev->m_pkNext = pkNext;
		if (pkNext)
			pkNext->m_pkPrev = pkPrev;
	}
	BSTempEffectDebris* element = pkNode->m_element;
	DeleteItem(pkNode);
	m_uiCount--;
	return element;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_RemovePos

// @f4 0x140730490
namespace ns_BSPointerListBase_BSTempEffectDebris_RemoveTail {
struct Node {
    Node* prev;
    Node* next;
    void* data;
};

struct List {
    void** vtable;
    Node* head;
    Node* tail;
    uint32_t count;
};

extern "C" void* BSPointerListBase_BSTempEffectDebris_RemoveTail(List* self)
{
    Node* node = self->tail;
    self->tail = node->next;
    if (self->tail != nullptr) {
        self->tail->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->data;
    void** vt = self->vtable;
    reinterpret_cast<void(*)(List*, Node*)>(vt[2])(self, node);
    self->count--;
    return result;
}
}   // namespace ns_BSPointerListBase_BSTempEffectDebris_RemoveTail

// @f4 0x142a63d20
namespace ns_init_BSTempEffectDebris_DebrisLimitList {
void atexit_BSTempEffectDebris_DebrisLimitList();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BSTempEffectDebris_DebrisLimitList is statically initialised with the BSList<BSTempEffectDebris*> vtable)
// Registers the exit-time destructor of that BSList<BSTempEffectDebris*> object.
int RegisterExitDestructor_BSList_BSTempEffectDebris()
{
    return atexit_atonexit(atexit_BSTempEffectDebris_DebrisLimitList);
}
}   // namespace ns_init_BSTempEffectDebris_DebrisLimitList

// @f4 0x142a63d30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris

// @f4 0x142a63d60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSTempEffectDebris {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSTempEffectDebris()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSTempEffectDebris

// @f4 0x142a63d70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris

// @f4 0x142a63d80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris

// @f4 0x142a63d90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris

// @f4 0x142a63da0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris

// @f4 0x142a63db0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris

// @f4 0x142a63dc0
namespace ns_init_BSTempEffectDebris_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectDebris_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectDebris type by name.  src: STRING "BSTempEffectDebris"
void init_BSTempEffectDebris_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectDebris_ms_RTTI, "BSTempEffectDebris", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectDebris_ms_RTTI

// @f4 0x142a63de0
namespace ns_init_DEG_15_BSTempEffectDebris {
extern float DEG_1_BSTempEffectDebris;
extern float DEG_15_BSTempEffectDebris;

// Derives one global setting from another at startup.
void init_DEG_15_BSTempEffectDebris()
{
    DEG_15_BSTempEffectDebris = DEG_1_BSTempEffectDebris * 15.0f;
}
}   // namespace ns_init_DEG_15_BSTempEffectDebris

// @f4 0x142a63e00
namespace ns_init_DEG_1_BSTempEffectDebris {
extern float DEG_TO_RAD_BSTempEffectDebris;
extern float DEG_1_BSTempEffectDebris;

void init_DEG_1_BSTempEffectDebris()
{
    DEG_1_BSTempEffectDebris = DEG_TO_RAD_BSTempEffectDebris;
}
}   // namespace ns_init_DEG_1_BSTempEffectDebris

// @f4 0x142a63e20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectDebris {
extern unsigned char EmptyIdentifierSC_BSTempEffectDebris[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectDebris()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTempEffectDebris, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectDebris

// @f4 0x142a63e30
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTempEffectDebris {
extern float fHk2BSScaleSC_BSTempEffectDebris;
extern float fBS2HkScaleSC_BSTempEffectDebris;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSTempEffectDebris()
{
    fBS2HkScaleSC_BSTempEffectDebris = 1.0f / fHk2BSScaleSC_BSTempEffectDebris;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTempEffectDebris

// @f4 0x142a63e50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectDebris {
extern float DEG_15_BSTempEffectDebris;
extern float fMaxAngleToConsiderForwardC_BSTempEffectDebris;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectDebris()
{
    fMaxAngleToConsiderForwardC_BSTempEffectDebris = DEG_15_BSTempEffectDebris;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectDebris

// @f4 0x142a63e70
namespace ns_init_Movement_Constants_fSmallAngleS_BSTempEffectDebris {
extern float DEG_1_BSTempEffectDebris;
extern float fSmallAngleS_BSTempEffectDebris;

void init_Movement_Constants_fSmallAngleS_BSTempEffectDebris()
{
    fSmallAngleS_BSTempEffectDebris = DEG_1_BSTempEffectDebris;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSTempEffectDebris

// @f4 0x142a63e90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectDebris {
extern float DEG_1_BSTempEffectDebris;
extern float fSmallAngleSpeedS_BSTempEffectDebris;

void init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectDebris()
{
    fSmallAngleSpeedS_BSTempEffectDebris = DEG_1_BSTempEffectDebris;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectDebris

// @f4 0x142a63eb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTempEffectDebris {
extern float fBS2HkScaleSC_BSTempEffectDebris;
extern float vBS2HkScaleSC_BSTempEffectDebris;
extern float vBS2HkScaleSC_m128_f32_1_BSTempEffectDebris;
extern float vBS2HkScaleSC_m128_f32_2_BSTempEffectDebris;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSTempEffectDebris()
{
    vBS2HkScaleSC_BSTempEffectDebris = fBS2HkScaleSC_BSTempEffectDebris;
    vBS2HkScaleSC_m128_f32_1_BSTempEffectDebris = fBS2HkScaleSC_BSTempEffectDebris;
    vBS2HkScaleSC_m128_f32_2_BSTempEffectDebris = fBS2HkScaleSC_BSTempEffectDebris;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTempEffectDebris

// @f4 0x142a63ee0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSTempEffectDebris {
extern float fHk2BSScaleSC_BSTempEffectDebris;
extern float vHk2BSScaleSC_BSTempEffectDebris;
extern float vHk2BSScaleSC_m128_f32_1_BSTempEffectDebris;
extern float vHk2BSScaleSC_m128_f32_2_BSTempEffectDebris;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSTempEffectDebris()
{
    vHk2BSScaleSC_BSTempEffectDebris = fHk2BSScaleSC_BSTempEffectDebris;
    vHk2BSScaleSC_m128_f32_1_BSTempEffectDebris = fHk2BSScaleSC_BSTempEffectDebris;
    vHk2BSScaleSC_m128_f32_2_BSTempEffectDebris = fHk2BSScaleSC_BSTempEffectDebris;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSTempEffectDebris

// @f4 0x142bbd2c0
namespace ns_atexit_BSTempEffectDebris_DebrisLimitList {
struct Node {
    Node* next;
};

struct VTable {
    void* unk00;
    void* unk08;
    void (*unk10)(void* list, Node* node);
};

extern VTable* BSTempEffectDebris_DebrisLimitList;
extern Node* BSTempEffectDebris_DebrisLimitList_m_pkHead;
extern Node* BSTempEffectDebris_DebrisLimitList_m_pkTail;
extern uint32_t BSTempEffectDebris_DebrisLimitList_m_uiCount;
extern VTable BSPointerListBase_BSTempEffectDebris_vftable;
extern VTable BSListBase_BSTempEffectDebris_vftable;

void atexit_BSTempEffectDebris_DebrisLimitList()
{
    Node* node = BSTempEffectDebris_DebrisLimitList_m_pkHead;
    BSTempEffectDebris_DebrisLimitList = &BSPointerListBase_BSTempEffectDebris_vftable;
    while (node != 0) {
        Node* current = node;
        node = node->next;
        BSTempEffectDebris_DebrisLimitList->unk10(&BSTempEffectDebris_DebrisLimitList, current);
    }
    BSTempEffectDebris_DebrisLimitList_m_uiCount = 0;
    BSTempEffectDebris_DebrisLimitList_m_pkHead = 0;
    BSTempEffectDebris_DebrisLimitList_m_pkTail = 0;
    BSTempEffectDebris_DebrisLimitList = &BSListBase_BSTempEffectDebris_vftable;
}
}   // namespace ns_atexit_BSTempEffectDebris_DebrisLimitList

// @f4 0x142bbd330
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectDebris

// @f4 0x142bbd390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectDebris

// @f4 0x142bbd3a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectDebris

// @f4 0x142bbd3b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectDebris

// @f4 0x142bbd3c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectDebris

// @f4 0x142bbd3d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectDebris
