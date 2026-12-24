// Functions of game/ai/combat/CombatBehaviorRangedGrenade in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x140886e20
namespace ns_lambda_3763db3e_ctor_CombatBehaviorRangedGrenade {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorRangedGrenade(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorRangedGrenade

// @f4 0x140886e40
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorRangedGrenade {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorRangedGrenade(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorRangedGrenade(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorRangedGrenade

// @f4 0x140886e80
namespace ns_lambda_3917b636_ctor_CombatBehaviorRangedGrenade {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor_CombatBehaviorRangedGrenade(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor_CombatBehaviorRangedGrenade(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorRangedGrenade

// @f4 0x140886e90
namespace ns_lambda_3917b636_operator_call_CombatBehaviorRangedGrenade {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_CombatBehaviorRangedGrenade(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorRangedGrenade

// @f4 0x140886ee0
namespace ns_lambda_4b841932_operator_call_CombatBehaviorRangedGrenade {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorRangedGrenade(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorRangedGrenade

// @f4 0x140886f30
namespace ns_CombatBehaviorContextGrenade_ctor_void {
struct Object;

struct Member1_Object
{
	char data[0x7];
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x1];
	Member1_Object k1;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned int u20;
	char pad24[0x4];
	unsigned int u28;
};

void CombatStaticBlackboard_ctor_CombatBehaviorRangedGrenade();
void CombatBehaviorEventSink_ctor_CombatBehaviorRangedGrenade(void*);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, unsigned int, unsigned int);

Object* CombatBehaviorContextGrenade_ctor_void(Object* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorRangedGrenade();
	CombatBehaviorEventSink_ctor_CombatBehaviorRangedGrenade(&apThis->k1);
	apThis->u8 = 0;
	BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&apThis->k10, 0, 0);
	apThis->u20 = 0xffffffff;
	apThis->u28 = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextGrenade_ctor_void

// @f4 0x14088d010
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType {
struct FixedString;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_19;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_25;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_2_address();

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType()
{
    const FixedString* result;
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_25 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_25 |= 1;
        FixedString* typeName = &CombatBehaviorTreeNodeObjectBase_type_19;
        BSFixedString_ctor_char(typeName, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_2_address);
        result = typeName;
    }
    else
        result = &CombatBehaviorTreeNodeObjectBase_type_19;
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetClassType

// @f4 0x14088d070
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRangedGrenade_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_27;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_21[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRangedGrenade_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_27 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_27 = CombatBehaviorTreeNodeObjectBase_local_static_guard_27 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_21, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_21;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorRangedGrenade_2

// @f4 0x14088d1c0
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGrenade {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGrenade()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGrenade

// @f4 0x14088d1e0
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorRangedGrenade {
// BSTScatterTableEntry<CombatBlackboardMemberBase*, uint>: one slot of the hash table.
struct CombatBlackboardMemberBaseUintEntry {
    void* key;
    uint32_t value;
    CombatBlackboardMemberBaseUintEntry* next;
};

// BSTScatterTableKernel for keys CombatBlackboardMemberBase* and values uint: the counts of a hash table.
struct CombatBlackboardMemberBaseUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    CombatBlackboardMemberBaseUintEntry* GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
CombatBlackboardMemberBaseUintEntry* CombatBlackboardMemberBaseUintEntryKernel::GetNewEntry(CombatBlackboardMemberBaseUintEntry* entries)
{
    CombatBlackboardMemberBaseUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorRangedGrenade

// @f4 0x14088d240
namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGrenade_GetObjectExtraSize

// @f4 0x14088d260
namespace ns_CombatBlackboardMember_GetObjectSize_CombatBehaviorRangedGrenade {
// src: reasoned — constant 4
int CombatBlackboardMember_GetObjectSize_CombatBehaviorRangedGrenade()
{
    return 4;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_CombatBehaviorRangedGrenade

// @f4 0x14088d270
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade {
struct NodeName
{
    uint64_t storage;
};

extern NodeName CombatBehaviorTreeConditionalNode_type_6;
extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard_6; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGrenade();

NodeName* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard_6 & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_6 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeConditionalNode_type_6, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGrenade);
    }
    return &CombatBehaviorTreeConditionalNode_type_6;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade

// @f4 0x14088d2d0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_7;
extern unsigned char CombatBehaviorTreeConditionalNode_type_7[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGrenade_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_7 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_7 = CombatBehaviorTreeConditionalNode_local_static_guard_7 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_7, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGrenade_2);
    }
    return CombatBehaviorTreeConditionalNode_type_7;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGrenade_2

// @f4 0x14088d330
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_26;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_20[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_26 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_26 = CombatBehaviorTreeNodeObjectBase_local_static_guard_26 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_20, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade);
    }
    return CombatBehaviorTreeNodeObjectBase_type_20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade

// @f4 0x14088d390
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_25;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_19[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_25 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_25 = CombatBehaviorTreeNodeObjectBase_local_static_guard_25 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_19, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_19;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_GetType

// @f4 0x14088d3f0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_27;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_21[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_27 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_27 = CombatBehaviorTreeNodeObjectBase_local_static_guard_27 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_21, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGrenade_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_21;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGrenade_2

// @f4 0x14088d450
namespace ns_BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_CombatBlackboardMemberBase_Hash

// @f4 0x14088d4c0
namespace ns_BSTArray_InitialReserve_CombatBehaviorRangedGrenade {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatBehaviorRangedGrenade(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatBehaviorRangedGrenade(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_InitialReserve_CombatBehaviorRangedGrenade

// @f4 0x14088d520
namespace ns_ActorState_IsInCover {
struct Record { unsigned char unknown[12]; unsigned flags; };

bool ActorState_IsInCover(const Record* self)
{
    unsigned char kind = (self->flags >> 11) & 7;
    return kind - 2u <= 3u;
}
}   // namespace ns_ActorState_IsInCover

// @f4 0x14088d560
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorRangedGrenade {
// src: PC_PDB_2019 0x14088d560

class BGSLoadFormBuffer;
class CombatBehaviorThread;
class CombatBehaviorContextGrenade;

// The per-type static blackboard storage: a BSTArray of member descriptions
// (count at 0x10) and the byte size of one context's per-instance data (0x18).
struct SingletonArray
{
    void*    pData;          // 0x00
    uint32_t uiCapacity;     // 0x08
    uint32_t uiReserved;     // 0x0C
    uint32_t uiMemberCount;  // 0x10
    uint32_t uiUnk14;        // 0x14
    uint32_t uiDataSize;     // 0x18
};

SingletonArray* GetSingletonArray();

// Constructors of the context's parts; the context's own constructor is inline
// in Game/AI/Combat/CombatBehaviorRangedGrenade.cpp and expands to these.
extern "C" void CombatStaticBlackboard_ctor_CombatBehaviorRangedGrenade(void* apBlackboard);  // CombatStaticBlackboard<...>::CombatStaticBlackboard()
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorRangedGrenade(void* apSink);        // CombatBehaviorEventSink<...>::CombatBehaviorEventSink()
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* apInstance, void* apForm, void* apInstanceData);  // BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)

class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    void*    pData;       // 0x00
    uint32_t uiCapacity;  // 0x08
    uint32_t uiPosition;  // 0x0C
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;          // 0x000
    uint8_t            aucFrames[0x108];// 0x010  StackFrameArray
    uint32_t           uiFrameCount;    // 0x118
    uint8_t            aucUnk11C[0x0C]; // 0x11C
    uint64_t           auiContext[2];   // 0x128  ContextPtr
};

class CombatBehaviorContextGrenade
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Unk00(CombatBehaviorThread* apThread) const;
    virtual void Unk01(CombatBehaviorThread* apThread) const;
    virtual void Unk02(CombatBehaviorThread* apThread) const;
    virtual void Unk03(CombatBehaviorThread* apThread) const;
    virtual void Unk04(CombatBehaviorThread* apThread) const;
    virtual void Unk05(CombatBehaviorThread* apThread) const;
    virtual void Unk06(CombatBehaviorThread* apThread) const;
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack& rStack = apThread->Stack;

    // One record is the context header plus the static blackboard's per-instance data.
    uint32_t uiSize = (GetSingletonArray()->uiDataSize + 3) & ~3u;
    uiSize = (uiSize + 0x30) & ~3u;

    uint32_t uiNewPosition = uiSize + rStack.uiPosition;
    rStack.CheckBuffer(uiNewPosition);
    uint32_t uiOffset = rStack.uiPosition;
    rStack.uiPosition = uiNewPosition;

    char* pRecord = (char*)rStack.pData + uiOffset;
    if (pRecord)
    {
        // Build the context in place: its blackboard, the suppressive-fire sink,
        // the combat object slot, the instance, the source form and the timestamp.
        CombatStaticBlackboard_ctor_CombatBehaviorRangedGrenade(pRecord);
        CombatBehaviorEventSink_ctor_CombatBehaviorRangedGrenade(pRecord + 1);
        *(uint64_t*)(pRecord + 8) = 0;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(pRecord + 0x10, 0, 0);
        *(uint32_t*)(pRecord + 0x20) = 0xFFFFFFFF;
        *(float*)(pRecord + 0x28) = -3.402823466e+38F;
    }
    ((CombatBehaviorContextGrenade*)((char*)rStack.pData + uiOffset))->LoadGame(apLoadGameBuffer);

    // Save the thread's current context in the stack, then make this context current.
    uint32_t uiNewPosition2 = rStack.uiPosition + 0x10;
    rStack.CheckBuffer(uiNewPosition2);
    uint32_t* pStackPosition = &rStack.uiPosition;
    uint32_t uiSavedOffset = *pStackPosition;
    *pStackPosition = uiNewPosition2;
    uint64_t* pSavedContext = (uint64_t*)((char*)rStack.pData + uiSavedOffset);
    pSavedContext[0] = apThread->auiContext[0];
    pSavedContext[1] = apThread->auiContext[1];

    // The new context slot records the owning thread and the frame being loaded.
    uint64_t auiContextValue[2];
    auiContextValue[0] = (uint64_t)apThread;
    *(uint32_t*)&auiContextValue[1] = apThread->uiFrameCount - 1;
    apThread->auiContext[0] = auiContextValue[0];
    apThread->auiContext[1] = auiContextValue[1];
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorRangedGrenade

// @f4 0x14088d650
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade

// @f4 0x14088d680
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_LoadGame

// @f4 0x14088d6b0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade_2 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade_2(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGrenade_2

// @f4 0x14088d6e0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGrenade {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGrenade(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGrenade(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGrenade

// @f4 0x14088d7f0
namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_LoadObject {
void AITimeStamp_LoadGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_LoadObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimeStamp_LoadGame(apArg3, apArg2, apArg3);
}
}   // namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_LoadObject

// @f4 0x14088d820
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_CombatBlackboardFlag {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_CombatBlackboardFlag()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_CombatBlackboardFlag

// @f4 0x14088d830
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_CombatBlackboardMemberBase

// @f4 0x14088d840
namespace ns_CombatBehaviorContextGrenade_QAimController {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorContextGrenade_QAimController(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_CombatBehaviorContextGrenade_QAimController

// @f4 0x14088d850
namespace ns_CombatGroup_QCombatBlackboard {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatGroup_QCombatBlackboard(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatGroup_QCombatBlackboard

// @f4 0x14088d860
namespace ns_CombatController_QCombatStartTimeStamp {
// CombatController_QCombatStartTimeStamp: returns the 32-bit handle at +0x88 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t handle;  // 88

    Handle CombatController_QCombatStartTimeStamp();
};

Handle Object::CombatController_QCombatStartTimeStamp()
{
    return Handle(handle);
}
}   // namespace ns_CombatController_QCombatStartTimeStamp

// @f4 0x14088d870
namespace ns_CombatInventory_QEffectiveDistanceMin {
// src: reasoned name. An object with a float field at +0x1c4.
struct FieldHolder_f32_1c4 {
    char unk00[0x1c4];
    float field;  // 1c4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatInventory_QEffectiveDistanceMin(const FieldHolder_f32_1c4* holder)
{
    return holder->field;
}
}   // namespace ns_CombatInventory_QEffectiveDistanceMin

// @f4 0x14088d880
namespace ns_CombatAimController_QEnabled {
// src: reasoned name. An object with a flags word at +0x34.
struct FlagsAt34 {
    char unk00[0x34];
    uint32_t flags;  // 34
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t CombatAimController_QEnabled(const FlagsAt34* object)
{
    return (uint8_t)~(object->flags >> 1) & 1;
}
}   // namespace ns_CombatAimController_QEnabled

// @f4 0x14088d890
namespace ns_CombatBehaviorContextGrenade_QEquipIndex {
// CombatBehaviorContextGrenade_QEquipIndex: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t handle;  // 20

    Handle CombatBehaviorContextGrenade_QEquipIndex();
};

Handle Object::CombatBehaviorContextGrenade_QEquipIndex()
{
    return Handle(handle);
}
}   // namespace ns_CombatBehaviorContextGrenade_QEquipIndex

// @f4 0x14088d8a0
namespace ns_CombatInventoryItemSlot_QEquipSlot {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatInventoryItemSlot_QEquipSlot(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatInventoryItemSlot_QEquipSlot

// @f4 0x14088d8b0
namespace ns_CombatBehaviorEquipContext_QEquippedItem {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorEquipContext_QEquippedItem(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_CombatBehaviorEquipContext_QEquippedItem

// @f4 0x14088d8c0
namespace ns_CombatEventT_CombatSuppressiveFireRequest_QEventID {
extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatSuppressiveFireRequest_QEventID()
{
    return CombatEventT_CombatSuppressiveFireRequest_uiEventID;
}
}   // namespace ns_CombatEventT_CombatSuppressiveFireRequest_QEventID

// @f4 0x14088d8d0
namespace ns_CombatBehaviorContextGrenade_QExplosionRadius {
// src: reasoned name. An object with a float field at +0x24.
struct FieldHolder_f32_24 {
    char unk00[0x24];
    float field;  // 24
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatBehaviorContextGrenade_QExplosionRadius(const FieldHolder_f32_24* holder)
{
    return holder->field;
}
}   // namespace ns_CombatBehaviorContextGrenade_QExplosionRadius

// @f4 0x14088d8e0
namespace ns_CombatAimController_QFlag {
// Stand-in for the object whose flag word at 0x34 is tested against a mask.
struct MaskedFlags
{
    uint8_t unk00[0x34];
    uint32_t unk34;                 // 0x34
};

// Reports whether any of the masked flag bits is set.
bool CombatAimController_QFlag(const MaskedFlags* self, uint32_t mask)
{
    return (self->unk34 & mask) != 0;
}
}   // namespace ns_CombatAimController_QFlag

// @f4 0x14088d8f0
namespace ns_CombatSuppressiveFireRequest_QFlag {
// Stand-in for the object whose flag word at 0x4c is tested against a mask.
struct MaskedFlags
{
    uint8_t unk00[0x4c];
    uint32_t unk4c;                 // 0x4c
};

// Reports whether any of the masked flag bits is set.
bool CombatSuppressiveFireRequest_QFlag(const MaskedFlags* self, uint32_t mask)
{
    return (self->unk4c & mask) != 0;
}
}   // namespace ns_CombatSuppressiveFireRequest_QFlag

// @f4 0x14088d900
namespace ns_CombatProjectileAimController_QImpactLocation {
// src: reasoned name. An owner with an embedded member at +0x80.
struct MemberOwner80 {
    char unk00[0x80];
    char member[1];  // 80
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatProjectileAimController_QImpactLocation(MemberOwner80* owner)
{
    return owner->member;
}
}   // namespace ns_CombatProjectileAimController_QImpactLocation

// @f4 0x14088d910
namespace ns_CombatProjectileAimController_QImpactTime {
// src: reasoned name. An object with a float field at +0xa4.
struct FieldHolder_f32_a4 {
    char unk00[0xa4];
    float field;  // a4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatProjectileAimController_QImpactTime(const FieldHolder_f32_a4* holder)
{
    return holder->field;
}
}   // namespace ns_CombatProjectileAimController_QImpactTime

// @f4 0x14088d920
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGrenade();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_21;
extern uint32_t BSTSingletonImplicit_local_static_guard_26;
extern SingletonArray BSTSingletonImplicit_instance_21;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_21;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_21, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_21;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_26 & 1)) {
        BSTSingletonImplicit_local_static_guard_26 |= 1;
        BSTSingletonImplicit_instance_21.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGrenade);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_21 = 2;
    }
    return &BSTSingletonImplicit_instance_21;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade

// @f4 0x14088d9d0
namespace ns_BSTSingletonImplicit_CombatBlackboardManager_QInstance {
class CombatBlackboardMemberBase;
class CombatBlackboardFlag;

// The game's hash map: its allocator block, then the indexed table (counts, the end of the entry chain, the entries).
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap(const void* a_pEndOfChain)
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(a_pEndOfChain), m_table(0)
    {
    }

    void* m_pAllocator;             // 0x00  (the constructor leaves it alone)
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18  (the marker that ends a full chain)
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28  (the entries)
};

extern unsigned int BSTScatterTableKernel_deadbeef_174;                 // deadbeef: the member map's end-of-chain marker
extern unsigned int BSTScatterTableKernel_deadbeef_175;                 // deadbeef: the flag map's end-of-chain marker

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Keeps the combat data that scripts and combat styles can read.
class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager>
{
public:
    CombatBlackboardManager()
        : MemberMap(&BSTScatterTableKernel_deadbeef_174), FlagMap(&BSTScatterTableKernel_deadbeef_175)
    {
    }

    BSTHashMap<BSFixedString, const CombatBlackboardMemberBase*> MemberMap;   // 0x00
    BSTHashMap<unsigned int, const CombatBlackboardFlag*> FlagMap;            // 0x30
};

extern long BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;                         // initBarrier: 0 not built, 1 being built, 2 built
extern CombatBlackboardManager BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance;      // instance
extern unsigned int BSTSingletonImplicit_local_static_guard_25;                 // instance's constructed flag
extern void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGrenade_2();                       // destroys the instance at exit

// src: PC_PDB_2019 0x14088d9d0
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    // Q14: the construction flag and the exit registration are written out here in the order the bytes need.
    unsigned int flags = BSTSingletonImplicit_local_static_guard_25;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSTSingletonImplicit_local_static_guard_25 = flags;
        new (&BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance) CombatBlackboardManager();
        atexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGrenade_2);
    }

    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_CombatBlackboardManager_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_CombatBlackboardManager_QInstance_instance;
}

template class BSTSingletonImplicit<CombatBlackboardManager>;
}   // namespace ns_BSTSingletonImplicit_CombatBlackboardManager_QInstance

// @f4 0x14088db00
namespace ns_CombatInventoryItem_QItem {
extern "C" {
    void BGSObjectInstance_ctor_BGSObjectInstance(void* param1, void* param2);
}

void* CombatInventoryItem_QItem(void* param1, void* param2) {
    BGSObjectInstance_ctor_BGSObjectInstance(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace ns_CombatInventoryItem_QItem

// @f4 0x14088dca0
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorRangedGrenade {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatBehaviorRangedGrenade();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatBehaviorRangedGrenade() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorRangedGrenade

// @f4 0x14088dde0
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedGrenade {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextGrenade_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedGrenade(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextGrenade_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedGrenade

// @f4 0x14088de00
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade

// @f4 0x14088de10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGrenadeThrow_SaveGame

// @f4 0x14088de20
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade_2 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade_2()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedGrenade_2

// @f4 0x14088de30
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedGrenade {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorRangedGrenade(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorRangedGrenade(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedGrenade

// @f4 0x14088def0
namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject {
void AITimeStamp_SaveGame(void*, void*, void*);

void CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject(void* apArg1, void* apArg2, void* apArg3)
{
    AITimeStamp_SaveGame(apArg3, apArg2, apArg3);
}
}   // namespace ns_CombatBlackboardMember_CombatBlackboardMemberBase_AITimeStamp_SaveObject

// @f4 0x14088df00
namespace ns_BSTHashMapBase_SetAt_CombatBlackboardMemberBase_u_int {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_u_int(void*);

void BSTHashMapBase_SetAt_CombatBlackboardMemberBase_u_int(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_CombatBlackboardMemberBase_u_int(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_CombatBlackboardMemberBase_u_int

// @f4 0x14088df10
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorRangedGrenade(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_CombatBehaviorRangedGrenade(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorRangedGrenade_2
