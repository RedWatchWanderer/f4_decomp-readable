// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x14114d000
namespace ns_CombatBlackboardMember_LoadObject_CombatBehaviorFlee {
struct TESForm; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct BGSLoadGameBuffer; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t BGSLoadGameBuffer_LoadFormID(void *apLoadGameBuffer, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * TESForm_GetFormByNumericID(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESObjectREFR * RTDynamicCast(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// The blackboard value holds the referenced object followed by its AITimeStamp // src: PDB 1.10.155
struct CombatBlackboardValue
{
    TESObjectREFR *object;
    float timeStamp;
};

// Load an AITimeStamp from the save buffer // src: PDB 1.10.155
void AITimeStamp_LoadGame(void *thisPtr, void *apLoadGameBuffer);

// RTTI type descriptors
extern void * TESForm_RTTI_Type_Descriptor; // TESForm RTTI Type Descriptor
extern void * TESObjectREFR_RTTI_Type_Descriptor; // TESObjectREFR RTTI Type Descriptor

// CombatBlackboardMember<CombatBlackboardMemberBase,BSTTuple<TESObjectREFR*,AITimeStamp>>::LoadObject  // src: PDB 1.10.155
void CombatBlackboardMember_LoadObject(void *thisPtr, void *apLoadGameBuffer, CombatBlackboardValue *apObject)
{
    TESForm *form;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        form = TESForm_GetFormByNumericID(formID);
    }
    apObject->object = RTDynamicCast(form, 0, (void *)&TESForm_RTTI_Type_Descriptor, (void *)&TESObjectREFR_RTTI_Type_Descriptor, 0);
    return AITimeStamp_LoadGame(&apObject->timeStamp, apLoadGameBuffer);
}
}   // namespace ns_CombatBlackboardMember_LoadObject_CombatBehaviorFlee

// @f4 0x14114d090
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee

// @f4 0x14114d0a0
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee_2 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee_2(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorFlee_2

// @f4 0x14114d0b0
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee {
struct CombatNavmeshSearchT_QGoalPolicy_CombatCoverUtilities_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee

// @f4 0x14114d0c0
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee_2 {
struct CombatNavmeshSearchT_QGoalPolicy_CombatCoverUtilities_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee_2(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorFlee_2

// @f4 0x14114d0d0
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorFlee {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorFlee(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorFlee

// @f4 0x14114d0e0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorFlee {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorFlee();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_36;
extern uint32_t BSTSingletonImplicit_local_static_guard_42;
extern SingletonArray BSTSingletonImplicit_instance_36;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_36;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_36, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_36;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_42 & 1)) {
        BSTSingletonImplicit_local_static_guard_42 |= 1;
        BSTSingletonImplicit_instance_36.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorFlee);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_36 = 2;
    }
    return &BSTSingletonImplicit_instance_36;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorFlee

// @f4 0x14114d1f0
namespace ns_CombatPathRequest_Queue_CombatBehaviorFlee {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee,CombatPathingSearchPolicyStandard> >::Queue  // src: PDB 1.10.155

// The intrusive-refcounted pathing request; its first word is the vtable.  // src: PDB 1.10.155
struct CombatPathRequest
{
    void** __vftable;            // +0x00
    volatile long m_uiRefCount;  // +0x08
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathRequestPtr
{
    CombatPathRequest* pPtr;     // +0x00
};

// The owning request whose first member is the smart pointer.  // src: PDB 1.10.155
struct CombatPathRequestOwner
{
    PathRequestPtr spRequest;    // +0x00
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_112;

// CombatPathManager::QueuePath  // src: PDB 1.10.155
bool __fastcall CombatPathManager_QueuePath(unsigned __int64 manager, void* path, const PathRequestPtr* request);

// CombatPathRequest<...>::Queue  // src: PDB 1.10.155
bool __fastcall CombatPathRequest_Queue_CombatBehaviorFlee(CombatPathRequestOwner* self, void* apPath)
{
    PathRequestPtr request;
    request.pPtr = self->spRequest.pPtr;

    if (request.pPtr != nullptr)
        _InterlockedIncrement(&request.pPtr->m_uiRefCount);

    bool queued = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, apPath, &request);

    CombatPathRequest* released = request.pPtr;
    if (released != nullptr && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        ((void(__fastcall*)(CombatPathRequest*, int))released->__vftable[0])(released, 1);

    return queued;
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorFlee

// @f4 0x14114d240
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFlee(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee

// @f4 0x14114d2a0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_2 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFlee_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_2

// @f4 0x14114d300
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_3 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFlee_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_3

// @f4 0x14114d360
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_4 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFlee_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFlee_4

// @f4 0x14114d3f0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatStaticBlackboard_SaveGame_CombatBehaviorFlee(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorFlee(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_SaveGame

// @f4 0x14114d410
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame {
// Reasoned: a growable byte buffer a save writes into.
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t capacity); // grows the buffer

    void WriteFloat(float value)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    uint8_t* data;     // 0x08
    uint32_t capacity; // 0x10
    uint32_t size;     // 0x14
};

// The current record (a float at 0x18).
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record
{
    void CombatStaticBlackboard_SaveGame_CombatBehaviorFlee(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);
    void BGSWorldLocation_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);

    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records
{
    uint8_t* data;    // 0x00
    uint8_t  unk08[0x118];
    uint32_t current; // 0x120
};

// Reasoned: a save handler that does not use its own state: writes the current record, then its float.
struct CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Handler
{
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records* records, CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer);
};

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Handler::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame(CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Records* records, CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Buffer* buffer)
{
    CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record* record = reinterpret_cast<CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame_Record*>(records->data + records->current);
    record->CombatStaticBlackboard_SaveGame_CombatBehaviorFlee(buffer);
    record->BGSWorldLocation_SaveGame(buffer);
    buffer->WriteFloat(record->value);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_SaveGame

// @f4 0x14114d480
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFlee {
// Per-node storage: the entry table base and the index of the selected entry.
struct CombatBehaviorNodeData {
    void* entries;          // +0x00
    char pad[0x118];
    uint32_t entryIndex;    // +0x120
};

extern "C" void CombatBehaviorEnableBlackboardFlag_SaveGame(void* entry, void* array);

// CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFlee: CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>
// virtual function slot 6.  Appends the node's selected entry to the given array.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFlee(void*, CombatBehaviorNodeData* node, void* array) {
    CombatBehaviorEnableBlackboardFlag_SaveGame(reinterpret_cast<char*>(node->entries) + node->entryIndex, array);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFlee

// @f4 0x14114d4a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFaceAngle_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFaceAngle_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_SaveGame

// @f4 0x14114d4c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame {
struct SavedObject;
struct SaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};
struct SavedPair
{
    SavedObject* first;
    SavedObject* second;
    float weight;
};
struct SaveContext
{
    const uint8_t* data;
    uint8_t contextState[0x118];
    uint32_t recordOffset;
};
struct RecordSerializer;

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(SaveBuffer* buffer, const SavedObject* object);
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredCapacity);

inline void AppendFloat(SaveBuffer* buffer, float value)
{
    const uint32_t newSize = buffer->size + sizeof(value);
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
    buffer->size = newSize;
}

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame(RecordSerializer*, const SaveContext* context, SaveBuffer* buffer)
{
    const SavedPair* pair = reinterpret_cast<const SavedPair*>(context->data + context->recordOffset);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, pair->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, pair->second);
    AppendFloat(buffer, pair->weight);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_SaveGame

// @f4 0x14114d530
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_SaveGame

// @f4 0x14114d570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_SaveGame

// @f4 0x14114d5b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame {
struct Item;
struct Visitor;

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(Visitor* visitor, Item* item); // visits one item

// The five items of a record.
struct Record
{
    Item* items[5];
};

// A growable byte buffer with the current record's offset.
struct Buffer
{
    uint8_t* data;          // 0x00
    uint8_t  unk08[0x118];
    uint32_t recordOffset;  // 0x120
};

struct Walker
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame(Buffer* buffer, Visitor* visitor);
};

// Visits the five items of the buffer's current record.
void Walker::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame(Buffer* buffer, Visitor* visitor)
{
    Record* record = reinterpret_cast<Record*>(buffer->data + buffer->recordOffset);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(visitor, record->items[0]);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(visitor, record->items[1]);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(visitor, record->items[2]);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(visitor, record->items[3]);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(visitor, record->items[4]);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_SaveGame

// @f4 0x14114d610
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_SaveGame

// @f4 0x14114d620
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_SaveGame {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_SaveGame(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_SaveGame

// @f4 0x14114d660
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFollowPath_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_SaveGame

// @f4 0x14114d680
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_SaveGame

// @f4 0x14114d690
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorTrackTarget_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorTrackTarget_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_SaveGame

// @f4 0x14114d6b0
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlee {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorFlee(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlee

// @f4 0x14114d710
namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct RefCounted {
    void** vtable;
    long referenceCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    RefCounted* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void PathingStreamSaveGame_ctor(ScopeObject* scope, void* key);
void PathingStreamSaveGame_dtor(ScopeObject* scope);
void CombatPathingGoalPolicyRetreat_SaveGame(void* member, void* key);
int CombatPathingSearchPolicyStandard_SaveGame(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(Owner* owner, void* key)
{
    {
        ScopeObject scope;
        PathingStreamSaveGame_ctor(&scope, key);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->referenceCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        RefCounted* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->referenceCount) == 0) {
                reinterpret_cast<void (*)(RefCounted*, int)>(held->vtable[0])(held, 1);
            }
        }

        PathingStreamSaveGame_dtor(&scope);
    }
    CombatPathingGoalPolicyRetreat_SaveGame(&owner->unk_08, key);
    return CombatPathingSearchPolicyStandard_SaveGame(&owner->unk_20, key);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee

// @f4 0x14114d7a0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlee(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee

// @f4 0x14114d870
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_2 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlee_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_2

// @f4 0x14114d940
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_3 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlee_3(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_3

// @f4 0x14114da10
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_4 {
struct SaveBuffer;
struct PathingManager;
struct MemoryManager;
struct PathingRequest;
struct PathingReference
{
    long references;
};

struct PathingStream;
struct PathingStreamDispatch
{
    const void* writeMethods[13];
    void (*writeReference)(PathingStream* stream, PathingReference* const& reference);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatch;
    SaveBuffer* buffer;
};

struct PathingHandle
{
    void* object;
};

struct PathingRequest
{
    const void* dispatch;
    void* owner;
    uint32_t ownerHandle;
    uint32_t state;
    uint8_t requestState[0x40 - 0x18];
    PathingHandle handle;

    void CombatPathT_SaveGame_CombatBehaviorFlee_4(SaveBuffer* buffer);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern PathingManager* BSTSingletonSDMBase_pinstanceS_112;

void CombatPath_SaveGame(PathingRequest* request, SaveBuffer* buffer);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(PathingHandle* handle, SaveBuffer* buffer);
PathingStream* PathingStreamSaveGame_ctor(PathingStream* stream, SaveBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStream* stream);
bool CombatPathManager_GetPath_CombatPath(PathingManager* manager, PathingRequest* request, PathingReference** reference);
void BSPathingSolution_dtor(PathingReference* reference);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseReference(PathingReference* reference)
{
    if (reference && !_InterlockedDecrement(&reference->references))
    {
        BSPathingSolution_dtor(reference);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reference, false);
    }
}

void PathingRequest::CombatPathT_SaveGame_CombatBehaviorFlee_4(SaveBuffer* buffer)
{
    CombatPath_SaveGame(this, buffer);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlee(&handle, buffer);
    if (state == 8)
    {
        PathingStream stream;
        PathingStreamSaveGame_ctor(&stream, buffer);
        PathingReference* reference = 0;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &reference);
        stream.dispatch->writeReference(&stream, reference);
        ReleaseReference(reference);
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlee_4

// @f4 0x14114dae0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlee {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_SaveGame(Object* self);
void CombatPathingGoalPolicyRetreat_SaveGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlee(Object* self, void* arg)
{
    CombatPathingRequest_SaveGame(self);
    CombatPathingGoalPolicyRetreat_SaveGame((char*)self + 0x168, arg);
    CombatPathingSearchPolicyStandard_SaveGame((char*)self + 0x180, arg);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlee

// @f4 0x14114db20
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorFlee {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorFlee(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorFlee(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorFlee(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorFlee

// @f4 0x14114dbe0
namespace ns_CombatBlackboardMember_SaveObject_CombatBehaviorFlee {
// src: RTTI (BSTTuple<TESObjectREFR*, AITimeStamp>)
struct BlackboardTuple
{
    void* m_ref;                         // 0x00
    float m_time;                        // 0x08
};

// src: reasoned name — appends a reference and its timestamp to the arrays.
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void* array, void* ref, int32_t unused) throw();
extern "C" int32_t AITimeStamp_SaveGame(float* time, void* array) throw();

int32_t CombatBlackboardMember_SaveObject_CombatBehaviorFlee(void* self, void* array, BlackboardTuple* value)
{
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(array, value->m_ref, 0);
    return AITimeStamp_SaveGame(&value->m_time, array);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_CombatBehaviorFlee

// @f4 0x14114dc20
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlee {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dc20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlee

// @f4 0x14114dd90
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlee_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dd90
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlee_2
