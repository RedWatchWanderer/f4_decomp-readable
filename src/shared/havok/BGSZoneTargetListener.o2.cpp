// Functions of shared/havok/BGSZoneTargetListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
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

// @f4 0x14062f8c0
#pragma push_macro("BSUntypedPointerHandle_14062f8c0")
#pragma push_macro("MemoryManager_14062f8c0")
#pragma push_macro("ZoneEntry_14062f8c0")
#pragma push_macro("bhkTTNode_14062f8c0")
#pragma push_macro("hknpBodyId_14062f8c0")
namespace ns_ZoneEntry_AddTrapTarget {
// addr: 0x14062f8c0
// src: PC_PDB_2019 0x14062f8c0
// src: public symbol name, PC_PDB_2019 0x14062f8c0

#define MemoryManager_14062f8c0 MemoryManager
#define BSUntypedPointerHandle_14062f8c0 BSUntypedPointerHandle
#define hknpBodyId_14062f8c0 hknpBodyId
#define bhkTTNode_14062f8c0 bhkTTNode
#define ZoneEntry_14062f8c0 ZoneEntry

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager_14062f8c0 {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager_14062f8c0* Instance() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager_14062f8c0*>(MemoryManager_Instance_cbuffer);
    }
};

class TESObjectREFR;

template <unsigned int T_BITS, unsigned int T_AGE>
class BSUntypedPointerHandle_14062f8c0 {
public:
    unsigned int uiHandle;

    BSUntypedPointerHandle_14062f8c0() : uiHandle(0) {}
    BSUntypedPointerHandle_14062f8c0(const BSUntypedPointerHandle_14062f8c0& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle_14062f8c0& arOther) const {
        return uiHandle == arOther.uiHandle;
    }
};

template <class T, class THandle>
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle_14062f8c0<21, 5> > ObjectRefHandle;

struct hknpBodyId_14062f8c0 {
    unsigned int m_serialAndIndex;
};

class TargetEntry;

template <class T>
class bhkTTNode_14062f8c0 {
public:
    void* pUnk00;
    unsigned int uiFlags;
    unsigned int uiPad0C;
    TargetEntry* pNext;
    unsigned int uiPad18;
    T hTarget;
};

class TargetEntry : public bhkTTNode_14062f8c0<ObjectRefHandle> {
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

    TrapTargetEntry(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId) throw();

    void* operator new(size_t aSize) throw() {
        return MemoryManager_14062f8c0::Instance()->Allocate(aSize, 16, true);
    }
};

struct ZoneEntry_14062f8c0 : public bhkTTNode_14062f8c0<ObjectRefHandle> {
public:
    TargetEntry* pTargets;

    TargetEntry* AddTrapTarget(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded);

};

TargetEntry* ZoneEntry_14062f8c0::AddTrapTarget(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded) {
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
#pragma pop_macro("BSUntypedPointerHandle_14062f8c0")
#pragma pop_macro("MemoryManager_14062f8c0")
#pragma pop_macro("ZoneEntry_14062f8c0")
#pragma pop_macro("bhkTTNode_14062f8c0")
#pragma pop_macro("hknpBodyId_14062f8c0")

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
namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener {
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

void BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener_2(KeyList58* self, KeyListNode58* node, int* value);
KeyListNode58* BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener(KeyList58* self, int key, int* value) {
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
    BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener_2(self, found, &copy);
    return found;
}
}   // namespace ns_BGSZoneTargetListener_RemoveTargetFromZone_BGSZoneTargetListener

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

// @f4 0x1429d8f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener

// @f4 0x1429d8f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2

// @f4 0x1429d8f60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSZoneTargetListener {
extern unsigned char EmptyIdentifierSC_BGSZoneTargetListener[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSZoneTargetListener()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSZoneTargetListener, 0);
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener

// @f4 0x142b700b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSZoneTargetListener_2
