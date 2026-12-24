// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140054060
namespace ns_BGSModelMaterialSwap_GetAsModelMaterialSwap {
class BGSModelMaterialSwap;

BGSModelMaterialSwap* BGSModelMaterialSwap_GetAsModelMaterialSwap(BGSModelMaterialSwap* self)
{
    return self;
}
}   // namespace ns_BGSModelMaterialSwap_GetAsModelMaterialSwap

// @f4 0x140054070
namespace ns_NiRTTI_GetBaseRTTI {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t NiRTTI_GetBaseRTTI(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiRTTI_GetBaseRTTI

// @f4 0x140054080
namespace ns_BSShaderProperty_GetFlag {
struct RuntimeBitMaskOwner;

// src: reasoned name; tests the selected bit of the runtime mask.
bool HasSelectedRuntimeMaskBit(const RuntimeBitMaskOwner* object, uint32_t index)
{
    const uint64_t* mask = reinterpret_cast<const uint64_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x30);
    return (*mask & (uint64_t(1) << index)) > 0;
}
}   // namespace ns_BSShaderProperty_GetFlag

// @f4 0x1400540a0
namespace ns_TESModel_GetModel_void {
struct BSFixedString
{
    const void* entry;
};

const char* BSFixedString_QString(const BSFixedString* string);

class BGSModelMaterialSwap
{
public:
    const char* TESModel_GetModel_void() const;

private:
    const void* vtable;
    BSFixedString model;
};

const char* BGSModelMaterialSwap::TESModel_GetModel_void() const
{
    return BSFixedString_QString(&model);
}
}   // namespace ns_TESModel_GetModel_void

// @f4 0x1400540b0
namespace ns_TESDataHandler_GetSaveLoad {
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

// src: reasoned name; reads the thread-local instance flag.
uint8_t GetThreadLocalInstanceFlag()
{
    return TESDataHandler_bSaveLoad;
}
}   // namespace ns_TESDataHandler_GetSaveLoad

// @f4 0x1400540d0
namespace ns_TESForm_GetTemporary {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetTemporary(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetTemporary

// @f4 0x1400540e0
namespace ns_BSShaderProperty_GetWritableMaterial {
struct Object
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSShaderProperty_GetWritableMaterial(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSShaderProperty_GetWritableMaterial

// @f4 0x1400540f0
namespace ns_NiObject_IsKindOf_NiRTTI {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf_NiRTTI(Iface* self, Iface* target)
{
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace ns_NiObject_IsKindOf_NiRTTI

// @f4 0x140054130
namespace ns_NiObject_IsKindOf_NiRTTI_NiObject {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf_NiRTTI_NiObject(Iface* target, Iface* self)
{
    if (!self)
        return false;
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace ns_NiObject_IsKindOf_NiRTTI_NiObject

// @f4 0x140054170
namespace ns_BSShaderProperty_MakeUnique {
class BSLightingShaderProperty;

// A shader material: a count at 0x30 that must be 0 for the material to apply.  src: modding community (F4SE BSShaderMaterial)
class BSShaderMaterial {
public:
    char unk00[0x30];
    uint32_t unk30;
};

void BSShaderProperty_SetMaterial(BSLightingShaderProperty* property, BSShaderMaterial* material, bool unk);

// A lighting shader property: its material at 0x58.  src: modding community (F4SE BSLightingShaderProperty)
class BSLightingShaderProperty {
public:
    bool ApplyMaterial();

    char unk00[0x58];
    BSShaderMaterial* shaderMaterial;
};

// Sets the property's own material on it again when the material is free to apply.  src: modding community (F4SE 0.6.23)
bool BSLightingShaderProperty::ApplyMaterial()
{
    BSShaderMaterial* material = shaderMaterial;
    bool apply = material->unk30 == 0;
    if (apply) {
        BSShaderProperty_SetMaterial(this, material, true);
    }
    return apply;
}
}   // namespace ns_BSShaderProperty_MakeUnique

// @f4 0x1400541c0
namespace ns_BSResource_EntryQueue_Push_BGSModelMaterialSwap {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSModelMaterialSwap(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSModelMaterialSwap

// @f4 0x140054320
namespace ns_BSGeometry_QShaderProperty {
uintptr_t BSGeometry_QShaderProperty(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace ns_BSGeometry_QShaderProperty

// @f4 0x140054330
namespace ns_BSLightingShaderProperty_QWritableLightingShaderMaterial {
struct Object
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSLightingShaderProperty_QWritableLightingShaderMaterial(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSLightingShaderProperty_QWritableLightingShaderMaterial

// @f4 0x140054340
namespace ns_BSResource_EntryDBBase_QueueRelease {
struct PendingNode;

// One per-frame pending list (24 bytes).
struct PendingQueue
{
    uint32_t lock;
    uint32_t unk04;
    PendingNode* head;
    PendingNode** tailLink;
};

// Ring of 32 per-frame queues followed by the current frame index.
struct PendingRing
{
    PendingQueue queues[32];
    uint32_t frame;
};

void BSResource_EntryQueue_Push_BGSModelMaterialSwap(PendingQueue* queue, PendingNode* node);

struct PendingOwner
{
    PendingRing& GetRing() { return *reinterpret_cast<PendingRing*>(reinterpret_cast<uint8_t*>(this) + 0x100600); }

    void BSResource_EntryDBBase_QueueRelease(PendingNode* node);
};

// Queues the node on the previous frame's list.
void PendingOwner::BSResource_EntryDBBase_QueueRelease(PendingNode* node)
{
    PendingRing& ring = GetRing();
    uint32_t previous = ring.frame + 31;
    const uint32_t* index = &previous;
    BSResource_EntryQueue_Push_BGSModelMaterialSwap(&ring.queues[*index & 31], node);
}
}   // namespace ns_BSResource_EntryDBBase_QueueRelease

// @f4 0x140054360
namespace ns_BSResource_EntryDBBase_Release_BGSModelMaterialSwap {
class BSShaderData;

namespace BSResource {

struct EntryBase {
    uint8_t unk00[0x10];
};

template <class T, class Args>
class Entry : public EntryBase {
};

template <class T>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
        uint32_t uiFlags;
    };
    typedef Entry<typename DBT::ValueType, CArgs> EntryType;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    uint8_t unk00[0x10];
};

template <class T>
class EntryQueue {
public:
    void Push(T* apEntry);

    T* pHead;
    T* pTail;
    uint64_t uiCount;
};

template <class T, unsigned int N>
class EntryBucketQueue {
public:
    // Queues the entry in the bucket of the previous frame.
    void PushPrevious(T* apEntry)
    {
        uint32_t previous = uiCurrent + (N - 1);
        const uint32_t* index = &previous;
        Queues[*index & (N - 1)].Push(apEntry);
    }

    EntryQueue<T> Queues[N];
    uint32_t uiCurrent;
};

}

namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* ValueType;
};
}

namespace BSResource {

template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil {
    typedef typename Traits::EntryType EntryType;

    void Release(EntryType* apEntry);

    uint8_t unk10[0x100600 - 0x10];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;      // 0x100600
};

// src: PC_PDB_2019 0x140054360
template <>
void EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >::Release(EntryType* apEntry)
{
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        ReleaseQueue.PushPrevious(apEntry);
}

}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSModelMaterialSwap

// @f4 0x1400543b0
namespace ns_BSResource_RHandleType_Release_BGSModelMaterialSwap {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

extern BSMaterialDB* BSTSingletonSDMBase_pinstanceS_16;   // material entry database singleton
extern char BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSMaterialEntry* apEntry);                                   // release action
extern void BSResource_EntryQueue_Push_BGSModelMaterialSwap(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);

// Releases a reference to a material entry: the entry is returned to the release action and, when that hands it
// back, it is queued on the release bucket selected by the rotating step counter.
// BSResource::RHandleType<BSResource::Entry<...> >::Release  // src: PDB 1.10.155
void BSResource_RHandleType_Release_BGSModelMaterialSwap(BSMaterialEntry* apEntry)
{
    if (apEntry != nullptr)
    {
        BSMaterialDB* pDB = BSTSingletonSDMBase_pinstanceS_16;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            BSResource_EntryQueue_Push_BGSModelMaterialSwap(&pDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSModelMaterialSwap
