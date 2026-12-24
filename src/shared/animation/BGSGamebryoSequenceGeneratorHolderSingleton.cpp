// Functions of shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14080ae50
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_ctor {
extern "C" void* BGSGamebryoSequenceGeneratorHolderSingleton_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;

struct BGSGamebryoSequenceGeneratorHolderSingleton {
    void* vtable;
    uint64_t unk08;
};

extern "C" BGSGamebryoSequenceGeneratorHolderSingleton* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(BGSGamebryoSequenceGeneratorHolderSingleton* self)
{
    uint8_t* inner = reinterpret_cast<uint8_t*>(self) + 8;
    if (inner != nullptr) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = inner - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = nullptr;
    }
    self->vtable = &BGSGamebryoSequenceGeneratorHolderSingleton_vftable;
    return self;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_ctor

// @f4 0x14080aea0
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern void* IGamebryoSequenceGeneratorHolderSingleton_vftable[];

void BGSGamebryoSequenceGeneratorHolderSingleton_dtor(Object* apThis)
{
	apThis->pVtable = IGamebryoSequenceGeneratorHolderSingleton_vftable;
	BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = 0;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_dtor

// @f4 0x14080aec0
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_ActivateSequenceImpl {
extern "C" unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;       // per-thread traversal tag
extern "C" const unsigned char BSAnimationConstants_IgnorePrefixSC[];        // BSAnimationConstants::IgnorePrefixSC

class NiAVObject;                                      // src: PC_PDB_2019 0x14080aec0
class BShkbAnimationGraph;                             // src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceTrigger;                      // src: PC_PDB_2019 0x14080aec0
struct hkContainerHeapAllocator;                       // src: PC_PDB_2019 0x14080aec0
template<typename T, typename A> class hkArray;

// hkbBehaviorGraph, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class hkbBehaviorGraph
{
public:
    char pad_00[0x30];                                 // +0x00 hkbGenerator part
    BShkbAnimationGraph* m_userData;                   // +0x30
};

// BGSGamebryoSequenceGenerator, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceGenerator
{
public:
    char pad_00[0x88];                                 // +0x00 hkbGenerator part and settings
    char* m_pSequence;                                 // +0x88
};

typedef hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> SequenceTriggerArray;

class BGSGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                      BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                      float& arfSequenceLength,
                                      SequenceTriggerArray& arEventA);
};

// What the scenegraph traversal calls for each node.  src: PC_PDB_2019 0x14080aec0
struct SequenceVisitor
{
    BGSGamebryoSequenceGenerator* arGamebryoSequenceGenerator;               // +0x00
    BShkbAnimationGraph** panimGraph;                                       // +0x08
    float* arfSequenceLength;                                               // +0x10
    const BGSGamebryoSequenceGeneratorHolderSingleton* __this;              // +0x18
    SequenceTriggerArray* arEventA;                                         // +0x20
    bool* breturnVal;                                                       // +0x28
};

// Saves and restores the thread-local traversal tag.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x74; }
    ~TagGuard() { etMemContextS = saved; }
};

extern "C" BShkbAnimationGraph* BShkbAnimationGraph_GetTargetImpl(BShkbAnimationGraph* animGraph);   // BShkbAnimationGraph::GetTargetImpl  // src: PC_PDB_2019 0x14080aec0
extern "C" const char* BSFixedString_QString(const void* strFixed);                      // BSFixedString::QString  // src: PC_PDB_2019 0x14080aec0
extern "C" unsigned int BSFixedString_QLength(const void* strFixed);                     // BSFixedString::QLength  // src: PC_PDB_2019 0x14080aec0
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76(NiAVObject* target, const SequenceVisitor* visitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>  // src: PC_PDB_2019 0x14080aec0

// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl  // src: PC_PDB_2019 0x14080aec0
bool BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                                                       BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                                                       float& arfSequenceLength,
                                                                       SequenceTriggerArray& arEventA)
{
    bool breturnVal = false;
    TagGuard guard;

    BShkbAnimationGraph* pUserData = arRootGraph.m_userData;
    BShkbAnimationGraph* panimGraph = pUserData;
    if (pUserData != nullptr)
        pUserData = BShkbAnimationGraph_GetTargetImpl(pUserData);

    SequenceVisitor visitor;
    visitor.arGamebryoSequenceGenerator = &arGamebryoSequenceGenerator;
    visitor.panimGraph = &panimGraph;
    visitor.arfSequenceLength = &arfSequenceLength;
    visitor.arEventA = &arEventA;
    visitor.__this = this;
    visitor.breturnVal = &breturnVal;

    BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76((NiAVObject*)pUserData, &visitor);

    bool result = breturnVal;
    if (!breturnVal)
    {
        // The sequence name has to carry the ignore prefix the animation system expects.
        const char* pPrefix = BSFixedString_QString(BSAnimationConstants_IgnorePrefixSC);
        unsigned int prefixLength = BSFixedString_QLength(BSAnimationConstants_IgnorePrefixSC);
        _strnicmp(arGamebryoSequenceGenerator.m_pSequence, pPrefix, prefixLength);
        result = breturnVal;
    }

    return result;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_ActivateSequenceImpl

// @f4 0x14080afb0
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1
    virtual void unk02(); virtual void unk03(); virtual void unk04(); virtual void unk05(); virtual void unk06();
    virtual void unk07(); virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F(); virtual void unk10();
    virtual void unk11(); virtual void unk12(); virtual void unk13(); virtual void unk14(); virtual void unk15();
    virtual void unk16(); virtual void unk17(); virtual void unk18(); virtual void unk19(); virtual void unk1A();
    virtual void unk1B(); virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23(); virtual void unk24();
    virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void Update(float time, void* data); // slot 40

    volatile long refCount; // 0x08
};

struct Holder
{
    uint8_t               unk00[0x30];
    NiAVObject* object; // 0x30
};

struct Visitor
{
    bool BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder* holder);
};

// Updates the holder's object and drops the reference it carried; false when there is none.
bool Visitor::BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl(Holder* holder)
{
    NiAVObject* object = holder->object;
    if (object)
    {
        object->Update(0.0f, NULL);
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        return true;
    }
    return false;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_DeactivateSequenceImpl

// @f4 0x14080b000
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_UpdateSequenceImpl {
// The fade entity the alpha is applied to.  src: reasoned name
struct Entity {
    char pad00[0x30];
    float field30;    // +0x30
    char pad34[0x10];
    float field44;    // +0x44
    float field48;    // +0x48
    float field4c;    // +0x4c
};

// The fade state passed in.  src: RTTI (FadeState)
struct FadeState {
    char pad00[0x30];
    Entity* field30;  // +0x30
    char pad38[0x78];
    float fieldb0;    // +0xb0
};

extern "C" void NiControllerSequence_Update(Entity* entity, float value, bool flag);

// The fade alpha accessor, bound in the shared symbol map.  src: RTTI
float GetFadeAlpha(const FadeState* state);

// Applies the fade alpha and reports the fade progress.  src: reasoned name
bool BGSGamebryoSequenceGeneratorHolderSingleton_UpdateSequenceImpl(void* self, const FadeState* state, float* progress)
{
    Entity* entity = state->field30;
    if (entity != NULL) {
        float alpha = GetFadeAlpha(state);
        entity->field30 = alpha;
        if (!(alpha >= 0.0f))
            entity->field30 = 0.0f;

        NiControllerSequence_Update(entity, state->fieldb0, true);

        *progress = (entity->field4c - entity->field48) / entity->field44;
        return true;
    }

    return false;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_UpdateSequenceImpl

// @f4 0x14080b5c0
namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_97264c73_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BGSGamebryoSequenceGeneratorHolderSingle_lambda_97264c73_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_97264c73_operator_call

// @f4 0x14080b650
namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_operator_call

// @f4 0x14080b6a0
namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_b7de11aa_helper_func_cdecl

// @f4 0x14080b700
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle

// @f4 0x14080b770
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_bbf62e76

// @f4 0x14080b840
namespace ns_hkArrayUtil_constructWithCopy_BGSGamebryoSequenceTrigger {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(this, source); }

    char unk[0x18];
};

// src: reasoned name (one instance of an uninitialized-fill template). Constructs count items in place from the source.
void hkArrayUtil_constructWithCopy_BGSGamebryoSequenceTrigger(BuiltItem18* items, int32_t count, const ItemSource18* source)
{
    if (count > 0) {
        BuiltItem18* item = items;
        uint64_t left = static_cast<uint32_t>(count);
        do {
            new (item) BuiltItem18(source);
            ++item;
        } while (--left);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_BGSGamebryoSequenceTrigger

// @f4 0x14080b950
namespace ns_BGSGamebryoSequenceTrigger_dtor {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x10.
struct HalfCountedHolder10 {
    char unk00[0x10];
    HalfCountedObject* object;  // 10
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void BGSGamebryoSequenceTrigger_dtor(HalfCountedHolder10* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace ns_BGSGamebryoSequenceTrigger_dtor

// @f4 0x14080b9d0
namespace ns_hkbEventProperty_dtor {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x8.
struct HalfCountedHolder8 {
    char unk00[0x8];
    HalfCountedObject* object;  // 8
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void hkbEventProperty_dtor(HalfCountedHolder8* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace ns_hkbEventProperty_dtor

// @f4 0x14080ba40
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor {
extern "C" void* IGamebryoSequenceGeneratorHolderSingleton_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct IGamebryoSequenceGeneratorHolderSingleton {
    void* vtable;
};

extern "C" IGamebryoSequenceGeneratorHolderSingleton* BGSGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor(IGamebryoSequenceGeneratorHolderSingleton* self, uint32_t flags)
{
    self->vtable = &IGamebryoSequenceGeneratorHolderSingleton_vftable;
    BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor

// @f4 0x14080baa0
namespace ns_IGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IGamebryoSequenceGeneratorHolderSingleton_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IGamebryoSequenceGeneratorHolderSingleton_vftable;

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
}   // namespace ns_IGamebryoSequenceGeneratorHolderSingleton_scalar_deleting_dtor

// @f4 0x14080bb00
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_int_BGSGamebryoSequenceGeneratorHolderSingle_2

// @f4 0x14080bb60
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_int {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_BSFixedString_int(ScatterTableU64V32* table, const uint64_t* key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_int

// @f4 0x14080bd20
namespace ns_hkArray_BGSGamebryoSequenceTrigger_hkContainerHeapAllocator_pushBack {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(this, source); }

    char unk[0x18];
};

// src: reasoned name. A growable array of built items: the block, the count and the capacity (top two bits are
// flags).
struct BuiltItemArray {
    BuiltItem18* items;         // 00
    int32_t count;              // 08
    uint32_t capacityAndFlags;  // 0C
};

struct ArrayHeapGlobal;
extern ArrayHeapGlobal hkContainerHeapAllocator_s_alloc;  // the heap the array grows on

void hkArrayUtil_reserveMore(ArrayHeapGlobal* heap, BuiltItemArray* array, uint32_t itemSize);  // grows the array

// src: reasoned name (push_back, one instance of the template). Grows the array when full, builds the new item from
// the source and counts it.
void hkArray_BGSGamebryoSequenceTrigger_hkContainerHeapAllocator_pushBack(BuiltItemArray* array, const ItemSource18* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(BuiltItem18));
    }
    new (&array->items[array->count]) BuiltItem18(source);
    ++array->count;
}
}   // namespace ns_hkArray_BGSGamebryoSequenceTrigger_hkContainerHeapAllocator_pushBack

// @f4 0x14080bd80
namespace ns_hkbEventProperty_setPayload {
// Havok object model types, layouts from the PDB. // src: PDB 1.10.155

struct hkbEventPayload;

struct hkbEventPayloadVTable
{
    void* reserved[3];
    void (__fastcall* deleteThisReferencedObject)(hkbEventPayload* self);
};

struct RefCountBits
{
    uint16_t m_refCount;
    uint16_t m_memSize;
};

union hkRefCount
{
    volatile long m_memSizeAndRefCount;
    RefCountBits m_bits;
};

// hkbEventPayload : hkReferencedObject // src: PDB 1.10.155
struct hkbEventPayload
{
    hkbEventPayloadVTable* vtable; // 0x00
    hkRefCount m_count;            // 0x08
};

// hkbEventBase // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // 0x00
    hkbEventPayload* m_payload;  // 0x08
};

// hkbEventProperty : hkbEventBase // src: PDB 1.10.155
struct hkbEventProperty : hkbEventBase
{
};

// hkbEventProperty::setPayload // src: PDB 1.10.155
void hkbEventProperty_setPayload(hkbEventProperty* self, hkbEventPayload* payload)
{
    if (payload != nullptr && payload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = payload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&payload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
    }

    hkbEventPayload* oldPayload = self->m_payload;
    if (oldPayload != nullptr && oldPayload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = oldPayload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&oldPayload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
        if ((uint16_t)updated == 0)
            oldPayload->vtable->deleteThisReferencedObject(oldPayload);
    }

    self->m_payload = payload;
}
}   // namespace ns_hkbEventProperty_setPayload

// @f4 0x142a6c560
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle

// @f4 0x142a6c570
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGamebryoSequenceGeneratorHolderSingle {
extern unsigned char EmptyIdentifierSC_BGSGamebryoSequenceGeneratorHolderSingle[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGamebryoSequenceGeneratorHolderSingle()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGamebryoSequenceGeneratorHolderSingle, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGamebryoSequenceGeneratorHolderSingle

// @f4 0x142bc2850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGamebryoSequenceGeneratorHolderSingle
