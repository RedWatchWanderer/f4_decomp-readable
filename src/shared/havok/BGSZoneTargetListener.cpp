// Functions of shared/havok/BGSZoneTargetListener in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14062f710
namespace ns_ZoneEntry_ctor {
extern uint8_t ZoneEntry_vftable[];

uint64_t * ZoneEntry_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t argument3)

{
  uint32_t value1;

  value1 = *argument2;
  *(uint32_t *)(argument1 + 3) = argument3;
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[4] = 0;
  *argument1 = (uint64_t)ZoneEntry_vftable;
  return argument1;
}
}   // namespace ns_ZoneEntry_ctor

// @f4 0x14062f740
namespace ns_ZoneEntry_dtor {
extern "C" void* ZoneEntry_vftable;
extern "C" void* bhkTTNode_vftable;

struct Node {
    void** vtable;
    uint64_t unk08;
    Node* next;
};

struct ZoneEntry {
    void* vtable;
    uint64_t unk08[3];
    Node* head;
};

extern "C" void ZoneEntry_dtor(ZoneEntry* self)
{
    self->vtable = &ZoneEntry_vftable;
    Node* node = self->head;
    if (node != nullptr) {
        do {
            void** vt = node->vtable;
            Node* next = node->next;
            typedef void (*Fn)(Node*, int);
            reinterpret_cast<Fn>(vt[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
    self->vtable = &bhkTTNode_vftable;
}
}   // namespace ns_ZoneEntry_dtor

// @f4 0x14062f7a0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ZoneEntry_AddTarget {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14062f7a0 (function name, parameter names; no locals listed)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; our own template parameter names are T, Handle and T0; bytes with no
// member names are gaps named by their offset)

class TESObjectREFR;
class bhkWorld;
class TargetEntry;
class ZoneEntry;
struct hknpBodyIdBaseDiscriminant;

// src: PDB 1.10.155 (class template, base, the constructor and assignment declarations; the copy constructor
// copies the base handle's bits): a private stand-in for the flag-only kit header, which declares no
// constructors, so the handle is passed by value in a register instead of by invisible reference.
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle&);
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle(unsigned int);
    BSPointerHandle();

    const BSPointerHandle& operator=(const Handle&);
    const BSPointerHandle& operator=(const BSPointerHandle&);
    const BSPointerHandle& operator=(unsigned int);
};

// src: PDB 1.10.155 (struct, base, members, the constructor declarations and the nested enumeration)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS = 1
    };

    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& b);
    hknpBodyId(Preset p);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag flag);
    hknpBodyId();
};

// src: PDB 1.10.155 (the class template, from its instance bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
// (the parameter name is ours), the constructor with its parameter names, the methods, members at their offsets, the size, 0x20)
template <class T0>
class bhkTTNode
{
public:
    bhkTTNode(T0 ahRef, hknpBodyId aBodyId) : uiFlags(0), pNext(0), BodyId(aBodyId), hRef(ahRef) {}

    virtual ~bhkTTNode() {}

    const bhkTTNode<T0>* QNext() const;
    bhkTTNode<T0>* QNext();
    void SetNext(bhkTTNode<T0>* apNode) { pNext = apNode; }
    void SetFlags(unsigned int auiFlags, bool abTF)
    {
        if (abTF)
            uiFlags |= auiFlags;
        else
            uiFlags &= ~auiFlags;
    }
    unsigned int GetFlags(unsigned int auiFlags) const;
    bhkTTNode<T0>* RemoveFromList(bhkTTNode<T0>* apHead);
    const T0 QReference() const;
    T0 QReference();
    hknpBodyId QBodyId() const;
    const bhkTTNode<T0>* GetEntry(hknpBodyId aBodyId) const;
    bhkTTNode<T0>* GetEntry(hknpBodyId aBodyId);
    const bhkTTNode<T0>* GetEntry(const T0 ahRef) const;
    bhkTTNode<T0>* GetEntry(const T0 ahRef)
    {
        bhkTTNode<T0>* pNode = this;
        while (pNode && pNode->hRef.iBits != ahRef.iBits)
        {
            pNode = pNode->pNext;
        }
        return pNode;
    }

    unsigned int uiFlags;     // 08
    bhkTTNode<T0>* pNext;     // 10
    hknpBodyId BodyId;        // 18
    T0 hRef;                  // 1c
};

// src: PDB 1.10.155 (base, the constructor and its parameter names, the destructor, virtual slots 1 to 2
// (overload groups in descending slot order), member at its offset, the size, 0x28)
class ZoneEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    ZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);

    virtual ~ZoneEntry();
    virtual TargetEntry* AddTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                   hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded);
    virtual void Run(const bhkWorld&, bool&);

    void RemoveTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry* AddTrapTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded);
    ZoneEntry* QNextEntry();
    ZoneEntry* GetZoneEntry(hknpBodyId aZoneBodyId);
    ZoneEntry* GetZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone);
    TargetEntry* GetTargetEntry(hknpBodyId);
    TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry* QTargetEntryList();
    void EmptyList();
    unsigned int GetObjectCount() const;
    void RemoveTargetEntry(TargetEntry* ahTarget);

    TargetEntry* pTargets;  // 20
};

// src: PDB 1.10.155 (base, the constructor and its parameter names, the destructor, virtual slots 1 to 2,
// members at their offsets, the size, 0x50)
class TargetEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    static void* operator new(size_t blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }

    TargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId)
        : bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >(ahRef, aBodyId),
          PositionAtHit(hkVector4f::getZero()), VelocityAtHit(hkVector4f::getZero()), eMaterialAtHit(0)
    {
    }

    virtual void Run(const bhkWorld&, ZoneEntry*, bool&);
    virtual void DataSetupFinished(ZoneEntry*, bool);

    static void* operator new(unsigned __int64, void*);
    static void operator delete(void*, void*);
    static void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, true);
    }
    const TargetEntry* QNextEntry() const;
    TargetEntry* QNextEntry();
    const TargetEntry* GetTargetEntry(hknpBodyId) const;
    TargetEntry* GetTargetEntry(hknpBodyId);
    const TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
    TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void SetHit(bool abTF);
    bool QHit() const;
    void SetPositionAtHit(const hkVector4f& arPos);
    void SetVelocityAtHit(const hkVector4f& arVel);
    void SetMaterialAtHit(const unsigned int aeMat);
    const hkVector4f& QPositionAtHit() const;
    const hkVector4f& QVelocityAtHit() const;
    unsigned int QMaterialAtHit() const;

    hkVector4f PositionAtHit;     // 20
    hkVector4f VelocityAtHit;     // 30
    unsigned int eMaterialAtHit;  // 40
};

// src: PC_PDB_2019 0x14062f7a0
TargetEntry* ZoneEntry::AddTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                  hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded)
{
    TargetEntry* pEntry = pTargets ? static_cast<TargetEntry*>(pTargets->GetEntry(ahTarget)) : 0;

    arbAdded = (pEntry == 0);

    if (!pEntry)
    {
        pEntry = new TargetEntry(ahTarget, aBodyId);
        pEntry->SetFlags(aiFlags, true);
        pEntry->SetNext(pTargets);
        pTargets = pEntry;
    }

    return pEntry;
}
}   // namespace ns_ZoneEntry_AddTarget
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x14062f8c0
#pragma push_macro("LocalBSUntypedPointerHandle")
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalZoneEntry")
#pragma push_macro("LocalBhkTTNode")
#pragma push_macro("LocalHknpBodyId")
namespace ns_ZoneEntry_AddTrapTarget {
// addr: 0x14062f8c0
// src: PC_PDB_2019 0x14062f8c0
// src: public symbol name, PC_PDB_2019 0x14062f8c0

#define LocalMemoryManager MemoryManager
#define LocalBSUntypedPointerHandle BSUntypedPointerHandle
#define LocalHknpBodyId hknpBodyId
#define LocalBhkTTNode bhkTTNode
#define LocalZoneEntry ZoneEntry

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static LocalMemoryManager* Instance() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class TESObjectREFR;

template <unsigned int T_BITS, unsigned int T_AGE>
class LocalBSUntypedPointerHandle {
public:
    unsigned int uiHandle;

    LocalBSUntypedPointerHandle() : uiHandle(0) {}
    LocalBSUntypedPointerHandle(const LocalBSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const LocalBSUntypedPointerHandle& arOther) const {
        return uiHandle == arOther.uiHandle;
    }
};

template <class T, class THandle>
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, LocalBSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct LocalHknpBodyId {
    unsigned int m_serialAndIndex;
};

class TargetEntry;

template <class T>
class LocalBhkTTNode {
public:
    void* pUnk00;
    unsigned int uiFlags;
    unsigned int uiPad0C;
    TargetEntry* pNext;
    unsigned int uiPad18;
    T hTarget;
};

class TargetEntry : public LocalBhkTTNode<ObjectRefHandle> {
public:
    char cPad20[0x30];

    TargetEntry* Find(ObjectRefHandle ahTarget) {
        TargetEntry* pCurr = this;
        while (pCurr) {
            if (pCurr->hTarget == ahTarget) {
                break;
            }
            pCurr = pCurr->pNext;
        }
        return pCurr;
    }
};

class TrapTargetEntry : public TargetEntry {
public:
    char cPad50[0x10];

    TrapTargetEntry(ObjectRefHandle ahTarget, LocalHknpBodyId aBodyId) throw();

    void* operator new(size_t aSize) throw() {
        return LocalMemoryManager::Instance()->Allocate(aSize, 16, true);
    }
};

struct LocalZoneEntry : public LocalBhkTTNode<ObjectRefHandle> {
public:
    TargetEntry* pTargets;

    TargetEntry* AddTrapTarget(ObjectRefHandle ahTarget, LocalHknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded);

};

TargetEntry* LocalZoneEntry::AddTrapTarget(ObjectRefHandle ahTarget, LocalHknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded) {
    TargetEntry* pEntry = pTargets ? pTargets->Find(ahTarget) : 0;
    arbAdded = (pEntry == 0);
    if (!pEntry) {
        TrapTargetEntry* pNew = new TrapTargetEntry(ahTarget, aBodyId);
        pNew->uiFlags |= aiFlags;
        pNew->pNext = pTargets;
        pTargets = pNew;
        return pNew;
    }
    return pEntry;
}
}   // namespace ns_ZoneEntry_AddTrapTarget
#pragma pop_macro("LocalBSUntypedPointerHandle")
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalZoneEntry")
#pragma pop_macro("LocalBhkTTNode")
#pragma pop_macro("LocalHknpBodyId")

// @f4 0x14062f9a0
namespace ns_ZoneEntry_EmptyList {
struct ListNode {
    virtual void Destroy(int arg) = 0;
    void* unk08;
    ListNode* next;
};

class ListOwner {
public:
    void ZoneEntry_EmptyList();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ListNode* head;
};

void ListOwner::ZoneEntry_EmptyList() {
    ListNode* p = head;
    while (p) {
        ListNode* next = p->next;
        p->Destroy(1);
        p = next;
    }
    head = 0;
}
}   // namespace ns_ZoneEntry_EmptyList

// @f4 0x14062fa80
namespace ns_BGSZoneTargetListener_ctor {
extern void* BGSZoneTargetListener_vftable[];

void** BGSZoneTargetListener_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = BGSZoneTargetListener_vftable;
	return apThis;
}
}   // namespace ns_BGSZoneTargetListener_ctor

// @f4 0x14062faa0
namespace ns_BGSZoneTargetListener_dtor {
extern "C" void* BGSZoneTargetListener_vftable;

struct BGSZoneTargetListener {
    void* vtable;
    void* unk08;
};

struct Node {
    void* vtable;
    uint64_t unk08;
    Node* next;
};

extern "C" void BGSZoneTargetListener_dtor(BGSZoneTargetListener* self)
{
    self->vtable = &BGSZoneTargetListener_vftable;
    Node* node = static_cast<Node*>(self->unk08);
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(node);
            Node* next = node->next;
            reinterpret_cast<void(*)(Node*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->unk08 = nullptr;
}
}   // namespace ns_BGSZoneTargetListener_dtor

// @f4 0x14062faf0
namespace ns_BGSZoneTargetListener_RemoveTarget {
// src: PC_PDB_2019 0x14062faf0
// BGSZoneTargetListener::RemoveTarget (Shared/Havok/BGSZoneTargetListener.cpp): removes the target from every zone and
// unlinks and deletes the zones that are left without targets.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }

    uint32_t iHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PC_PDB_2019 (ZoneEntry, reduced)
class ZoneEntry
{
public:
    virtual ~ZoneEntry();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    void* pZone;          // 08
    ZoneEntry* pNext;     // 10
    void* pOwner;         // 18
    void* pTargets;       // 20
};

// src: PC_PDB_2019 (BGSZoneTargetListener)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    ZoneEntry* pZones;   // 08
};

void BGSZoneTargetListener::RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (ahTarget) {
        ZoneEntry* pEntry = pZones;
        while (pEntry) {
            ZoneEntry* pNext = pEntry->pNext;
            if (ahTarget) {
                if (pEntry->pTargets) {
                    pEntry->RemoveTarget(ahTarget);
                }
                if (!pEntry->pTargets) {
                    ZoneEntry* pHead = pZones;
                    if (pEntry == pHead) {
                        pHead = pEntry->pNext;
                    } else {
                        ZoneEntry* pPrev = pHead;
                        while (pPrev) {
                            ZoneEntry* pCur = pPrev->pNext;
                            if (pEntry == pCur) {
                                pPrev->pNext = pCur->pNext;
                                break;
                            }
                            pPrev = pCur;
                        }
                    }
                    pZones = pHead;
                    delete pEntry;
                }
            }
            pEntry = pNext;
        }
    }
}
}   // namespace ns_BGSZoneTargetListener_RemoveTarget

// @f4 0x14062fbc0
namespace ns_BGSZoneTargetListener_EmptyList {
struct Node {
    void** vtable;
    uint64_t unk08;
    Node* next;
};

struct List {
    uint64_t unk00;
    Node* head;
};

extern "C" void BGSZoneTargetListener_EmptyList(List* self)
{
    Node* node = self->head;
    if (node != nullptr) {
        do {
            void** vtbl = node->vtable;
            Node* next = node->next;
            reinterpret_cast<void(__fastcall*)(Node*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
}
}   // namespace ns_BGSZoneTargetListener_EmptyList

// @f4 0x14062ffa0
namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_hknpBodyId {
struct KeyListNode58 {
    void* unk00;
    void* unk08;
    KeyListNode58* next;  // +0x10
    int key;              // +0x18
};

struct KeyList58 {
    void* unk00;
    KeyListNode58* head;  // +0x08
};

void BGSZoneTargetListener_RemoveTargetFromZone_ZoneEntry(KeyList58* self, KeyListNode58* node, int* value);
KeyListNode58* BGSZoneTargetListener_RemoveTargetFromZone_hknpBodyId(KeyList58* self, int key, int* value) {
    KeyListNode58* node = self->head;
    while (node) {
        if (node->key == key) {
            break;
        }
        node = node->next;
    }
    KeyListNode58* found = node;
    if (!node)
        return 0;
    int copy = *value;
    BGSZoneTargetListener_RemoveTargetFromZone_ZoneEntry(self, found, &copy);
    return found;
}
}   // namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_hknpBodyId

// @f4 0x14062fff0
namespace ns_BGSZoneTargetListener_AddZone {
uint8_t * BGSZoneTargetListener_AddZone(uint8_t *self,uint32_t *a2,int a3)
{
    uint8_t *v1;
    uint32_t home_8;

    v1 = *(uint8_t **)(self + 8);
    if (v1 != (uint8_t *)0x0) {
        do {
            if (*(int *)(v1 + 0x18) == a3) break;
            v1 = *(uint8_t **)(v1 + 0x10);
        } while (v1 > 0);
        if (v1 != (uint8_t *)0x0) {
            return v1;
        }
    }
    home_8 = *a2;
    v1 = (uint8_t *)(*(uint64_t (**)(uint8_t *, uint32_t *))(*(int64_t *)self + 8))(self,&home_8);
    *(uint64_t *)(v1 + 0x10) = *(uint64_t *)(self + 8);
    *(uint8_t **)(self + 8) = v1;
    return v1;
}
}   // namespace ns_BGSZoneTargetListener_AddZone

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
namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_ZoneEntry {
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

void BGSZoneTargetListener_RemoveTargetFromZone_ZoneEntry(List* list, Node* node, uint32_t* value)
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
}   // namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_ZoneEntry

// @f4 0x140630140
namespace ns_BGSZoneTargetListener_lambda_b291a72a_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSZoneTargetListener_lambda_b291a72a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSZoneTargetListener_lambda_b291a72a_operator_call

// @f4 0x1406301c0
namespace ns_BGSZoneTargetListener_lambda_d04ac3a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSZoneTargetListener_lambda_d04ac3a2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSZoneTargetListener_lambda_d04ac3a2_operator_call

// @f4 0x140630250
namespace ns_BGSZoneTargetListener_lambda_8aece887_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSZoneTargetListener_lambda_8aece887_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSZoneTargetListener_lambda_8aece887_operator_call

// @f4 0x1406302a0
namespace ns_BGSZoneTargetListener_lambda_8aece887_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSZoneTargetListener_lambda_8aece887_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSZoneTargetListener_lambda_8aece887_helper_func_cdecl

// @f4 0x140630320
namespace ns_BGSZoneTargetListener_lambda_fa282fbf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSZoneTargetListener_lambda_fa282fbf_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSZoneTargetListener_lambda_fa282fbf_operator_call

// @f4 0x140630340
namespace ns_BGSZoneTargetListener_lambda_fa282fbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSZoneTargetListener_lambda_fa282fbf_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSZoneTargetListener_lambda_fa282fbf_helper_func_cdecl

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

// @f4 0x1429d8f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener

// @f4 0x1429d8f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener

// @f4 0x1429d8f60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSZoneTargetListener {
extern unsigned char EmptyIdentifierSC_BGSZoneTargetListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSZoneTargetListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSZoneTargetListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSZoneTargetListener

// @f4 0x1429d8f70
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSZoneTargetListener {
extern float fHk2BSScaleSC_BGSZoneTargetListener;
extern float fBS2HkScaleSC_BGSZoneTargetListener;

float init_bhkConvert_fBS2HkScaleSC_BGSZoneTargetListener()
{
    fBS2HkScaleSC_BGSZoneTargetListener = 1.0f / fHk2BSScaleSC_BGSZoneTargetListener;
    return 1.0f / fHk2BSScaleSC_BGSZoneTargetListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSZoneTargetListener

// @f4 0x1429d8f90
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSZoneTargetListener {
extern float fBS2HkScaleSC_BGSZoneTargetListener;
extern float vBS2HkScaleSC_BGSZoneTargetListener;
extern float vBS2HkScaleSC_m128_f32_1_BGSZoneTargetListener;
extern float vBS2HkScaleSC_m128_f32_2_BGSZoneTargetListener;

void init_bhkConvert_vBS2HkScaleSC_BGSZoneTargetListener()
{
	vBS2HkScaleSC_BGSZoneTargetListener = fBS2HkScaleSC_BGSZoneTargetListener;
	vBS2HkScaleSC_m128_f32_1_BGSZoneTargetListener = fBS2HkScaleSC_BGSZoneTargetListener;
	vBS2HkScaleSC_m128_f32_2_BGSZoneTargetListener = fBS2HkScaleSC_BGSZoneTargetListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSZoneTargetListener

// @f4 0x1429d8fc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSZoneTargetListener {
extern float fHk2BSScaleSC_BGSZoneTargetListener;
extern float vHk2BSScaleSC_BGSZoneTargetListener;
extern float vHk2BSScaleSC_m128_f32_1_BGSZoneTargetListener;
extern float vHk2BSScaleSC_m128_f32_2_BGSZoneTargetListener;

void init_bhkConvert_vHk2BSScaleSC_BGSZoneTargetListener()
{
	vHk2BSScaleSC_BGSZoneTargetListener = fHk2BSScaleSC_BGSZoneTargetListener;
	vHk2BSScaleSC_m128_f32_1_BGSZoneTargetListener = fHk2BSScaleSC_BGSZoneTargetListener;
	vHk2BSScaleSC_m128_f32_2_BGSZoneTargetListener = fHk2BSScaleSC_BGSZoneTargetListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSZoneTargetListener

// @f4 0x142b700a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSZoneTargetListener

// @f4 0x142b700b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSZoneTargetListener
