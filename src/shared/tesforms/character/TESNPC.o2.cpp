// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <stdlib.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ScatterEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/ValueChainNode.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiAVObject.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiRTTI.h"
#include "BSFixedString.h"
#include "types/NiNode.h"
#include "SEX.h"
#include "types/BGSKeyword.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "types/TESNPC.h"
#include "layout/BSTArray_BGSHeadPart.h"
#include "layout/BSTBTreePolicy_Group.h"

namespace BGSCharacterMorph { struct Transform; }
template <class T, class Allocator> class BSTArray;
class BGSHeadPart;
namespace BGSCharacterMorph { struct BoneBaseScales; }

// @f4 0x1405cdfb0
namespace ns_TESNPC_HeadRelatedData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESNPC_HeadRelatedData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_TESNPC_HeadRelatedData_scalar_deleting_dtor

// @f4 0x1405ce000
namespace ns_TESNPC_InstanceData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESNPC_InstanceData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESNPC_InstanceData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESNPC_InstanceData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESNPC_InstanceData_scalar_deleting_dtor

// @f4 0x1405ce060
namespace ns_TESActorBase_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESActorBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESActorBase_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESActorBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESActorBase_scalar_deleting_dtor

// @f4 0x1405ce0c0
namespace ns_TESNPC_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESNPC_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESNPC_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESNPC_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESNPC_scalar_deleting_dtor

// @f4 0x1405ce120  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_Add

// @f4 0x1405ce180  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Add_TESNPC {
// src: RTTI (class key)
class BGSHeadPart;

class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BGSHeadPart*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BGSHeadPartPtrArrayScrap::Add(BGSHeadPart*&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
    new (&static_cast<BGSHeadPart**>(data)[iindex]) BGSHeadPart*(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Add_TESNPC

// @f4 0x1405ce1e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Add_TESNPC_2 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Add_TESNPC_2

// @f4 0x1405ce240  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSRelationship_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_Add

// @f4 0x1405ce2a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Add

// @f4 0x1405ce300  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESNPC_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[iindex];
        if (slot) {
            *slot = *element;
        }
    }
    return iindex;
}

// @f4 0x1405ce370  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESNPC_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESNPC_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESNPC_AddHead

// @f4 0x1405ce410  shared/tesforms/character/BGSKeyword.h:506
namespace ns_BGSTypedKeywordValueArray_2_AddKeyword {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct BGSTypedKeywordValue_2 {
    uint16_t KeywordIndex;   // 00

    BGSTypedKeywordValue_2() : KeywordIndex(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(block, false);
    }
};

// A list of form indices.
struct BGSTypedKeywordValueArray_2 {
    BGSTypedKeywordValue_2* pArray;   // 00
    uint32_t uiSize;       // 08
};

class E410Form;

bool BGSTypedKeywordValueArray_2_HasKeyword(BGSTypedKeywordValueArray_2* list, E410Form* form);      // whether the form is listed
uint16_t BGSKeyword_GetIndexForTypedKeyword(E410Form* form, uint32_t unk);     // the form's index

// src: reasoned name (adds a form to an index list; the real name is not known yet).
// Unless already listed: makes a list one longer, copies the indices over, appends the form's index and frees the old
// list.
void BGSTypedKeywordValueArray_2_AddKeyword(BGSTypedKeywordValueArray_2* list, E410Form* apKeyword)
{
    if (!apKeyword || BGSTypedKeywordValueArray_2_HasKeyword(list, apKeyword)) {
        return;
    }
    BGSTypedKeywordValue_2* indices = new BGSTypedKeywordValue_2[list->uiSize + 1];
    for (uint32_t i = 0; i < list->uiSize; ++i) {
        indices[i] = list->pArray[i];
    }
    BGSTypedKeywordValue_2* added = &indices[list->uiSize];
    added->KeywordIndex = BGSKeyword_GetIndexForTypedKeyword(apKeyword, BGSKeyword::AttachPoint);
    delete[] list->pArray;
    ++list->uiSize;
    list->pArray = indices;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_AddKeyword

// @f4 0x1405ce540  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MenuOpenCloseEvent {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuOpenCloseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MenuOpenCloseEvent

// @f4 0x1405ce580  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_AddUninitialized {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSHeadPartPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405ce5c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_AddUninitialized {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRelationshipPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSRelationship*));
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405ce600  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_AddUninitialized {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESBoundObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405ce640  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_AddUninitialized {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405ce680  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph

// @f4 0x1405ce6d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_float_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_float_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_float_BSTScatterTableDefaultKVStorage

// @f4 0x1405ce720  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Transform {
extern uint8_t  MemoryManager_Instance_cbuffer; // src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence; // src: reasoned

void  MemoryManager_UpdateInitState( void* heap, uint32_t* state );                                    // src: reasoned
void* MemoryManager_Allocate( void* heap, size_t size, uint32_t alignment, uint32_t zeroFlag ); // src: reasoned

void* BSTScatterTableHeapAllocator_Allocate_Transform( void*, uint32_t auiCount ) // src: reasoned
{
    if ( MemoryManager_Instance_uiinitFence != 2 )
    {
        MemoryManager_UpdateInitState( &MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence );
    }
    return MemoryManager_Allocate( &MemoryManager_Instance_cbuffer, static_cast<size_t>( auiCount ) * 48, 0, 0 );
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Transform

// @f4 0x1405ce770  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_float {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESNPC_float(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_float

// @f4 0x1405ce7c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BGSHeadPart {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESNPC_BGSHeadPart(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BGSHeadPart

// @f4 0x1405ce810  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_Actor {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESNPC_Actor(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_Actor

// @f4 0x1405ce860  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BODY_MORPH_REGION {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BODY_MORPH_REGION(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BODY_MORPH_REGION

// @f4 0x1405ce9b0  shared/tesforms/objects/BGSMod_Bridge.h:105
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct TBO_InstanceData
{
    virtual void unknown000();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual void GetColorRemappingIndex();
    virtual void PostAttach3D();
    virtual void PostApplyMods(void* value);
};

struct ArgList
{
    void* apData;
    void* apObj;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_01f69bba(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESNPC_InstanceData_ApplyMods(void* owner, TBO_InstanceData* apData, void* arExtra, void* apObj)
{
    ArgList args;
    args.apData = &apData;
    args.apObj = &apObj;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_01f69bba(arExtra, &args, apObj, true);
    if (apData != 0)
        apData->PostApplyMods(apObj);
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x1405cea10  shared/tesforms/objects/BGSMod_Bridge.h:127
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_ApplyMods_Mod {
class TESBoundObject;

namespace BGSMod
{
	namespace Property
	{
		struct Mod
		{
			unsigned __int64 Data;
			unsigned int uiTarget : 11;
			unsigned int eOp : 2;
			unsigned int eType : 3;
			short sStep;
		};

		class BridgeI
		{
		public:
			virtual ~BridgeI();
			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const = 0;
		};

		template <class T> class Bridge : public BridgeI
		{
		public:
			struct TargetInfo
			{
				void (*pApply)(T* apData, const Mod* apMod, const TESBoundObject* apObj, bool abApply);
				char pad08[0x30 - 0x8];
			};

			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const;
		};
	}
}

class TESNPC
{
public:
	class InstanceData
	{
	public:
		virtual void V00();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void V10();
		virtual void V11();
		virtual void V12();
		virtual void V13();
		virtual void V14();
		virtual void V15();
		virtual void V16();
		virtual void V17();
		virtual void PostApplyMods(const TESBoundObject* apObj);
	};
};

extern BGSMod::Property::Bridge<TESNPC::InstanceData>::TargetInfo BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[6]; // TESNPC::InstanceData's mod targets

// src: PC_PDB_2019 0x1405cea10 (Shared/TESForms/Character/TESNPC.cpp)
template <> void BGSMod::Property::Bridge<TESNPC::InstanceData>::ApplyMods(void* apData, const Mod* aModA,
	const TESBoundObject* apObj, unsigned int auiCount) const
{
	TESNPC::InstanceData* pData = static_cast<TESNPC::InstanceData*>(apData);
	const Mod* pMod = aModA;
	for (unsigned int i = 0; i < auiCount; ++i, ++pMod)
	{
		const unsigned int uiTarget = pMod->uiTarget;
		if (uiTarget < 6 && BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[uiTarget].pApply)
			BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[uiTarget].pApply(pData, pMod, apObj, true);
	}
	if (pData)
		pData->PostApplyMods(apObj);
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_ApplyMods_Mod

// @f4 0x1405ceab0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Begin

// @f4 0x1405cebf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_Clear {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRelationshipPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_Clear

// @f4 0x1405cec20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Clear_TESNPC {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESBoundObjectPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Clear_TESNPC

// @f4 0x1405cecb0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t cBuffer[6];
    Page* pNext;
};

struct BSTObjectArena_NiAVObject_ptr_BSTObjectArenaScrapAlloc_6 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Clears queued 64-bit entries and optionally frees active and free-list pages.
// src: reasoned name
void BSTObjectArena_NiAVObject_ptr_BSTObjectArenaScrapAlloc_6::Clear(bool abFreeMemory) {
    while (Size != 0) {
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[6]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Clear

// @f4 0x1405cedf0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ClearFront {



// src: PC_PDB_2019 (class name)

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    pCurrHeadPos->~T();
    ++pCurrHeadPos;
    Page* page = pHead;
    Page** link = &page->pNext;
    if (pCurrHeadPos >= link) {
        Page* next = *link;
        if (page == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            this->Deallocate(page);
            pHead = next;
        } else {
            *link = this->pAvail;
            this->pAvail = pHead;
            pHead = next;
        }
    }
    --Size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (Size) {
        ClearFront(freePages);
    }
    while (pHead) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = this->pAvail;
            this->pAvail = pHead;
        }
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (freePages) {
        while (this->pAvail) {
            Page* next = this->pAvail->pNext;
            this->Deallocate(this->pAvail);
            this->pAvail = next;
        }
    }
}

// src: PC_PDB_2019 0x1405cedf0
template <>
void BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::ClearFront(bool freePages)
{
    pCurrHeadPos->~value_type();
    ++pCurrHeadPos;
    Page* page = pHead;
    Page** link = &page->pNext;
    if (pCurrHeadPos >= reinterpret_cast<value_type*>(link)) {
        Page* next = *link;
        if (page == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            this->Deallocate(page);
            pHead = next;
        } else {
            *link = this->pAvail;
            this->pAvail = pHead;
            pHead = next;
        }
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ClearFront

// @f4 0x1405cee70  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BGSCharacterMorph {
extern void BSTBTreePolicy_ClearNode_BGSCharacterMorph(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BGSCharacterMorph(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BGSCharacterMorph(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSCharacterMorph

// @f4 0x1405cef50  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_Transform(uint32_t *apEntry,uint64_t apNext,uint32_t *aKey,uint32_t *aValue)

{

  if (apEntry != (uint32_t *)0x0) {

    *apEntry = *aKey;

    apEntry[1] = *aValue;

    apEntry[2] = aValue[1];

    apEntry[3] = aValue[2];

    apEntry[4] = aValue[3];

    apEntry[5] = aValue[4];

    apEntry[6] = aValue[5];

    apEntry[7] = aValue[6];

    apEntry[8] = aValue[7];

    apEntry[9] = aValue[8];

    *(uint64_t *)(apEntry + 10) = apNext;

  }

  return;

}

// @f4 0x1405cefa0  bscore/BSTScatterTable.h:209
struct BSTScatterTableKernel_ConstructEntry_TESNPC_float_Target
{
    uint64_t Key;
    uint32_t Value;
    uint8_t unk0c[0x04];
    uint64_t pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_TESNPC_float(BSTScatterTableKernel_ConstructEntry_TESNPC_float_Target* apEntry, uint64_t apNext, uint32_t* aKey, uint32_t* aValue)
{
    if (apEntry != nullptr)
    {
        uint64_t r8_val = *(uint64_t*)aKey;
        apEntry->Key = r8_val;
        uint32_t r9_val = *aValue;
        apEntry->Value = r9_val;
        apEntry->pNext = apNext;
    }
}

// @f4 0x1405cefc0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BGSHeadPart(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        void* ptr = *(void**)aKey;
        *(void**)apEntry = ptr;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x1405cefe0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_TESNPC_Actor(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        void* ptr = *(void**)aKey;
        *(void**)apEntry = ptr;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x1405cf000  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint32_t Value;
    uint32_t pad0c;
    void* pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(BSFixedString* apEntry, void* apNext, const void* aKey, uint32_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    uint32_t value = *aValue;
    apEntry->pNext = apNext;
    apEntry->Value = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION

// @f4 0x1405cf0d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESNPC_45_Create {
class MemoryManager;
class TESNPC;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESNPC* TESNPC_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESNPC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESNPC* ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x308;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return TESNPC_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_Create

// @f4 0x1405cf120  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_float

// @f4 0x1405cf160  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Transform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Transform(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Transform

// @f4 0x1405cf1a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESNPC_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_float

// @f4 0x1405cf1e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_BGSHeadPart {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESNPC_BGSHeadPart(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_BGSHeadPart

// @f4 0x1405cf220  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_Actor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESNPC_Actor(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_Actor

// @f4 0x1405cf260  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BODY_MORPH_REGION {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BODY_MORPH_REGION(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BODY_MORPH_REGION

// @f4 0x1405cf2a0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BGSCharacterMorph {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BGSCharacterMorph(layout::BSTBTreePolicy_Group* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_Group* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSCharacterMorph

// @f4 0x1405cf4e0  shared/tesforms/character/TESActorBase.h:110
namespace ns_TESActorBase_GetAsForm {
class TESActorBase;

TESActorBase* TESActorBase_GetAsForm(TESActorBase* self)
{
    return self;
}
}   // namespace ns_TESActorBase_GetAsForm

// @f4 0x1405cf4f0  bscore/BSTArray.inl:481
// Returns the address of the element at an index in an array of 32-bit values.

struct UInt32Array
{
	uint32_t* BSTArray_float_BSTArrayHeapAllocator_GetAt(uint32_t a_index);

	uint32_t* data;  // 00
};

uint32_t* UInt32Array::BSTArray_float_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
	return &data[a_index];
}

// @f4 0x1405cf500  bscore/BSTArray.inl:481
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetAt {
// BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct BSTArray_BGSHeadPart_ptr {
    uint64_t* pBuffer;  // 00

    uint64_t* BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* BSTArray_BGSHeadPart_ptr::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_GetAt

// @f4 0x1405cf510  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_uint_float {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_uint_float(void*, const unsigned int&, float&);

void BSTHashMapBase_GetAt_uint_float(Object* apArg1, const unsigned int& aKey, float& aValue)
{
    BSTScatterTableBase_GetAtImpl_uint_float(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_uint_float

// @f4 0x1405cf520  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_Transform {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_Transform(void*, const unsigned int&, BGSCharacterMorph::Transform&);

void BSTHashMapBase_GetAt_Transform(Object* apArg1, const unsigned int& aKey, BGSCharacterMorph::Transform& aValue)
{
    BSTScatterTableBase_GetAtImpl_Transform(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_Transform

// @f4 0x1405cf530  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TESNPC_float {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_TESNPC_float(void*, const TESNPC* const&, float&);

void BSTHashMapBase_GetAt_TESNPC_float(Object* apArg1, const TESNPC* const& aKey, float& aValue)
{
    BSTScatterTableBase_GetAtImpl_TESNPC_float(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_TESNPC_float

// @f4 0x1405cf540  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSHeadPart {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_TESNPC_BGSHeadPart(void*, const TESNPC* const&, BSTArray<BGSHeadPart*,BSTArrayHeapAllocator>*&);

void BSTHashMapBase_GetAt_BGSHeadPart(Object* apArg1, const TESNPC* const& aKey, BSTArray<BGSHeadPart*,BSTArrayHeapAllocator>*& aValue)
{
    BSTScatterTableBase_GetAtImpl_TESNPC_BGSHeadPart(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSHeadPart

// @f4 0x1405cf550  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TESNPC_Actor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_TESNPC_Actor(void*, const TESNPC* const&, Actor*&);

void BSTHashMapBase_GetAt_TESNPC_Actor(Object* apArg1, const TESNPC* const& aKey, Actor*& aValue)
{
    BSTScatterTableBase_GetAtImpl_TESNPC_Actor(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_TESNPC_Actor

// @f4 0x1405cf560  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BoneBaseScales {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BoneBaseScales(void*, const BSFixedString&, BGSCharacterMorph::BoneBaseScales*&);

void BSTHashMapBase_GetAt_BoneBaseScales(Object* apArg1, const BSFixedString& aKey, BGSCharacterMorph::BoneBaseScales*& aValue)
{
    BSTScatterTableBase_GetAtImpl_BoneBaseScales(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BoneBaseScales

// @f4 0x1405cf570  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiPoint3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_NiPoint3(void*, const BSFixedString&, NiPoint3&);

void BSTHashMapBase_GetAt_BSFixedString_NiPoint3(Object* apArg1, const BSFixedString& aKey, NiPoint3& aValue)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_NiPoint3(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiPoint3

// @f4 0x1405cf580  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BODY_MORPH_REGION {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BODY_MORPH_REGION(void*);

void BSTHashMapBase_GetAt_BODY_MORPH_REGION(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BODY_MORPH_REGION(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BODY_MORPH_REGION

// @f4 0x1405cf590  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_float_BSTScatterTableHeapAllocator {
// A slot of the table: the key and the chain link (null while the slot is free).
struct BSTScatterTableEntry_unsigned_int_float {
    uint32_t Key;
    BSTScatterTableEntry_unsigned_int_float* pNext;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct BSTScatterTableKernel {
    BSTScatterTableEntry_unsigned_int_float* BSTScatterTableKernel_GetAt_float_BSTScatterTableHeapAllocator(BSTScatterTableEntry_unsigned_int_float* entries, uint32_t hash, const uint32_t& key) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_float* pTerminator;
};

// Looks the key up: starts at the slot the hash selects and follows the chain to its end. Returns the entry, or
// null when the key is not in the table.
BSTScatterTableEntry_unsigned_int_float* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_float_BSTScatterTableHeapAllocator(BSTScatterTableEntry_unsigned_int_float* apTable, uint32_t aHashValue, const uint32_t& aKey) const
{
    BSTScatterTableEntry_unsigned_int_float* found = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_float* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == aKey) {
                    found = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_float_BSTScatterTableHeapAllocator

// @f4 0x1405cf5e0  bscore/BSTScatterTable.h:301
struct HashEntryLarge {
    uint32_t Key;
    float Value_kPosition_x;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    HashEntryLarge* pNext;
};

struct HashTableLarge {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    HashEntryLarge* pTerminator;
};

HashEntryLarge* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC_2(HashTableLarge* table, HashEntryLarge* buckets, uint32_t hash, const uint32_t* key)
{
    HashEntryLarge* presult = 0;
    if (buckets != 0) {
        HashEntryLarge* pentry = &buckets[(table->uiSize - 1) & hash];
        if (pentry != 0 && pentry->pNext != 0) {
            uint32_t wanted = *key;
            do {
                if (pentry->Key == wanted) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != 0 && pentry != table->pTerminator);
        }
    }
    return presult;
}

// @f4 0x1405cf640  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESNPC_float {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESNPC_ptr_float {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESNPC_ptr_float* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESNPC_ptr_float* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESNPC_ptr_float* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_float* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESNPC_ptr_float* BSTScatterTableKernel_GetAt_TESNPC_float(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_float* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESNPC_ptr_float* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESNPC_ptr_float* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC_float

// @f4 0x1405cf6a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC_2(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC_2

// @f4 0x1405cf700  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESNPC_ptr_Actor_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2

// @f4 0x1405cf760  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESNPC_3 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry* BSTScatterTableKernel_GetAt_TESNPC_3(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t aHashValue, const BSFixedString* aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC_3

// @f4 0x1405cf810  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESNPC_4 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry* BSTScatterTableKernel_GetAt_TESNPC_4(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t aHashValue, const BSFixedString* aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC_4

// @f4 0x1405cf880  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_float {
// src: PC_PDB_2019 0x1405cf880

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    unsigned int Key;           // +0x00
    float Value;                // +0x04
    BSTScatterTableEntry* pNext; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(unsigned int const& aKey, float& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, unsigned int const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(uiSize - 1)] : nullptr;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->Key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t uiSize;                       // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiLastFree;                        // +0x0C
    const BSTScatterTableEntry* pTerminator; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(unsigned int const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_float

// @f4 0x1405cf910  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Transform {
void BSCRC32_GenerateCRC_2(uint32_t *hash, uint32_t key, uint32_t unk);
void BGSCharacterMorph_Transform_operator_assign(void*,void*);

struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform {
    uint32_t Key;
    float Value_kPosition_x;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *pNext;
};

struct BSTScatterTableBase {
    uint32_t unk000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *pTerminator;
    uint64_t unk018;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *pTable;
};

bool BSTScatterTableBase_GetAtImpl_Transform(BSTScatterTableBase *table, const uint32_t *aKey, void *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *found = 0;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BGSCharacterMorph_Transform_operator_assign(aValue, (void*)((const uint8_t *)found + 4));

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Transform

// @f4 0x1405cf9b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_float {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct BSTScatterTableEntry_TESNPC_ptr_float
{
    uint64_t Key;                     // 0x00
    float Value;                      // 0x08
    BSTScatterTableEntry_TESNPC_ptr_float* pNext;            // 0x10: null when the slot is empty
};

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04
    char pad08[0x8];
    BSTScatterTableEntry_TESNPC_ptr_float* pTerminator;        // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_TESNPC_ptr_float* pTable;         // 0x20

    bool BSTScatterTableBase_GetAtImpl_TESNPC_float(const uint64_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x1405cf9b0 (BSTScatterTableBase<...TESNPC const*,float...>::GetAtImpl)
bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_TESNPC_float(const uint64_t& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    BSTScatterTableEntry_TESNPC_ptr_float* result = 0;
    if (pTable)
    {
        BSTScatterTableEntry_TESNPC_ptr_float* entry = &pTable[hash & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_float

// @f4 0x1405cfa50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_BGSHeadPart {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESNPC_BGSHeadPart(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry *found = 0;
    BSTScatterTableEntry *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_BGSHeadPart

// @f4 0x1405cfaf0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_Actor {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_TESNPC_Actor(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_Actor

// @f4 0x1405cfb90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BoneBaseScales {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BoneBaseScales(BSTScatterTableBase* map, const BSFixedString* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BoneBaseScales

// @f4 0x1405cfc30  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiPoint3 {
struct NiPoint3
{
    float x;
    float y;
    float z;
    NiPoint3& operator=(NiPoint3 const& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct BSTScatterTableEntry_BSFixedString_NiPoint3
{
    BSFixedString Key;
    NiPoint3 Value;
    uint8_t pad14[4];
    BSTScatterTableEntry_BSFixedString_NiPoint3* pNext;
};
struct BSTScatterTableBase
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    BSTScatterTableEntry_BSFixedString_NiPoint3* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_BSFixedString_NiPoint3* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1405cfc30
bool BSTScatterTableBase_GetAtImpl_BSFixedString_NiPoint3(BSTScatterTableBase const* table, BSFixedString const& aKey, NiPoint3& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey.pData, 0);

    BSTScatterTableEntry_BSFixedString_NiPoint3* found = nullptr;
    BSTScatterTableEntry_BSFixedString_NiPoint3* entries = table->pTable;
    if (entries)
    {
        BSTScatterTableEntry_BSFixedString_NiPoint3* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            void* const keyData = aKey.pData;
            do
            {
                if (entry->Key.pData == keyData)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        aValue = found->Value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiPoint3

// @f4 0x1405cfcd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BODY_MORPH_REGION {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BODY_MORPH_REGION(uint8_t* self, const uint64_t* aKey, uint32_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *aKey;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BODY_MORPH_REGION

// @f4 0x1405cfd70  shared/tesforms/character/TESActorBase.h:105
namespace ns_TESActorBase_GetBaseActorValue {
struct TESActorBase {
    virtual void s0();
    virtual void s1();
};


void TESActorBase_GetBaseActorValue(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((TESActorBase*)((__int64)(self)))->s1();
    return;
}
}   // namespace ns_TESActorBase_GetBaseActorValue

// @f4 0x1405cfd80  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:928
struct BSFlattenedBoneTree_GetBoneRotate_Data
{
    uint8_t unk00[0x30];
    uint8_t part[8]; // 0x30
};

struct BSFlattenedBoneTree_GetBoneRotate_Entry
{
    uint8_t             unk00[0x88];
    BSFlattenedBoneTree_GetBoneRotate_Data* spGBNode; // 0x88
    uint8_t             unk90[0x10];
};

// Reasoned: the part (0x30) of an entry's data, or the entry itself without data.
struct BSFlattenedBoneTree_GetBoneRotate_Object
{
    void* BSFlattenedBoneTree_GetBoneRotate(int32_t index) const;

    uint8_t              unk00[0x148];
    BSFlattenedBoneTree_GetBoneRotate_Entry* pBoneA; // 0x148
};

void* BSFlattenedBoneTree_GetBoneRotate_Object::BSFlattenedBoneTree_GetBoneRotate(int32_t index) const
{
    BSFlattenedBoneTree_GetBoneRotate_Entry* entry = &pBoneA[index];
    void* result = entry;
    if (entry->spGBNode)
        result = entry->spGBNode->part;
    return result;
}

// @f4 0x1405cfdb0  shared/tesforms/character/TESActorBase.h:90
namespace ns_TESActorBase_GetCombatStyle {
class TESActorBase;

int TESActorBase_GetCombatStyle(const TESActorBase*)
{
    return 0;
}
}   // namespace ns_TESActorBase_GetCombatStyle

// @f4 0x1405cfdc0  shared/tesforms/character/TESNPC.h:435
namespace ns_TESNPC_GetData {
    struct TESNPC { char m_pad[1];
    TESNPC* GetData();
};
TESNPC* TESNPC::GetData() { return (TESNPC*)(this + 0x238); }
}   // namespace ns_TESNPC_GetData

// @f4 0x1405cfdd0  shared/tesforms/character/TESRace.h:490
namespace ns_TESRace_GetDefaultVoiceType {
class BGSVoiceType;
struct TESRace
{
    void* TESRace_GetDefaultVoiceType(int32_t index) const;

    uint8_t unk00[0x368];
    void* items[1]; // 0x368
};

// Returns the item at the index.
void* TESRace::TESRace_GetDefaultVoiceType(int32_t aeSex) const
{
    return items[aeSex];
}
}   // namespace ns_TESRace_GetDefaultVoiceType

// @f4 0x1405cfde0  game/ai/AIProcess.h:771
// The part at 0x18 (it is in use while its pointer at +0x08 is set).
struct AIProcess_GetEditorActorPackage_Part
{
    uint64_t PackageLock;
    void*    pPackage; // 0x08
};

// Reasoned: the part when it is in use, else NULL.
struct AIProcess_GetEditorActorPackage_Owner
{
    AIProcess_GetEditorActorPackage_Part* AIProcess_GetEditorActorPackage();

    uint8_t            unk00[0x18];
    AIProcess_GetEditorActorPackage_Part part; // 0x18
};

AIProcess_GetEditorActorPackage_Part* AIProcess_GetEditorActorPackage_Owner::AIProcess_GetEditorActorPackage()
{
    return part.pPackage ? &part : NULL;
}

// @f4 0x1405cfdf0  shared/tesforms/character/TESNPC.h:428
namespace ns_TESNPC_GetFarSkin {
class TESObjectARMO;
struct TESNPC {
    char m_pad_0x0[0x2a0];
    TESObjectARMO* pFarSkin;
    TESObjectARMO* GetFarSkin();
};

TESObjectARMO* TESNPC::GetFarSkin() { return pFarSkin; }
}   // namespace ns_TESNPC_GetFarSkin

// @f4 0x1405cfe00  game/ai/ActorPackage.h:109
struct ActorPackage
{
    unsigned __int64 PackageLock;
    unsigned __int64 pPackage;
    unsigned __int64 pData;
    unsigned __int64 unk18;
    unsigned int fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned char GetForceUnequipWeapon() const;
};
unsigned char ActorPackage::GetForceUnequipWeapon() const
{
    unsigned char bits = static_cast<unsigned char>(iModifiedPackageFlag >> 21);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1405cfe10  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESNPC_45_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESNPC;

const ENUM_FORM_ID kNPC_ = static_cast<ENUM_FORM_ID>(0x2D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESNPC, kNPC_>*)
{
    return kNPC_;
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_GetFormID

// @f4 0x1405cfe20  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESNPC_45_GetFormName {
struct ConcreteFormFactory_TESNPC_45 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESNPC_45_GetFormName(ConcreteFormFactory_TESNPC_45* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_GetFormName

// @f4 0x1405cfe30  shared/tesforms/character/TESActorBase.h:87
namespace ns_TESActorBase_GetHasPLSpecTex {
class TESActorBase;

bool TESActorBase_GetHasPLSpecTex(const TESActorBase*)
{
    return false;
}
}   // namespace ns_TESActorBase_GetHasPLSpecTex

// @f4 0x1405cfe40  shared/tesforms/character/TESRace.h:484
namespace ns_TESRace_GetHeight {
class TESRace
{
public:
    float TESRace_GetHeight(int index) const;

    char pad00[0x180];
    float Data_fHeight[2];    // 0x180
};

float TESRace::TESRace_GetHeight(int aeSex) const
{
    if ((uint32_t)aeSex <= SEX_FEMALE)
        return Data_fHeight[aeSex];
    return 0.0f;
}
}   // namespace ns_TESRace_GetHeight

// @f4 0x1405cfe60  bscore/BSTArray.inl:865
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_GetIndex {
typedef uint8_t Entry[8];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count8ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[1];
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_GetIndex

// @f4 0x1405cfe70  shared/formcomponents/TESActorBaseData.h:311
struct TESActorBaseData
{
    unsigned __int64 unk00;
    unsigned int actorData_iActorBaseFlags;
    unsigned char GetIsBleedoutOverridden() const;
};
unsigned char TESActorBaseData::GetIsBleedoutOverridden() const
{
    unsigned char bits = static_cast<unsigned char>(actorData_iActorBaseFlags >> 18);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1405cfe80  bscore/bstscrapset.h:56
void BSTBTreePolicy_QContainsKeyImpl_BGSCharacterMorph();

void BSTScrapSet_BGSCharacterMorph_Group_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl_BGSCharacterMorph();
    return;
}

// @f4 0x1405cfef0  shared/tesforms/character/BGSHeadPart.h:126
// Reasoned: whether bit 1 or bit 2 of the signed flag byte at 0x70 is clear, chosen by the argument.
struct BGSHeadPart_GetIsValidForSex_Object
{
    bool BGSHeadPart_GetIsValidForSex(int32_t which) const;
    bool IsBit(int n) const { return (((uint32_t)flags >> n) & 1) ? true : false; }

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

bool BGSHeadPart_GetIsValidForSex_Object::BGSHeadPart_GetIsValidForSex(int32_t which) const
{
    if (which == 0)
        return IsBit(2) ? false : true;
    return IsBit(1) ? false : true;
}

// @f4 0x1405cff10  shared/tesforms/character/TESRace.h:784
struct TESRace_GetNeckFatFacialBoneRegion_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1];
};

struct TESRace_GetNeckFatFacialBoneRegion_Data {
    uint8_t unk00[0x48];
    void* unk48;
};

extern "C" void* TESRace_GetNeckFatFacialBoneRegion(TESRace_GetNeckFatFacialBoneRegion_Struct* self, int32_t index)
{
    void** array = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x698);
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        TESRace_GetNeckFatFacialBoneRegion_Data* data = reinterpret_cast<TESRace_GetNeckFatFacialBoneRegion_Data*>(ptr);
        return data->unk48;
    }

    return nullptr;
}

// @f4 0x1405cff30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_float {
struct BSTScatterTableEntry_unsigned_int_float
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_int_float* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_int_float* BSTScatterTableKernel_GetNewEntry_uint_float(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_float* apTable)
{
    BSTScatterTableEntry_unsigned_int_float* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_float* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_float

// @f4 0x1405cff80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Transform {
namespace BGSCharacterMorph {
struct Transform {
    float components[9];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<unsigned, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage> MorphEntry;
typedef BSTScatterTableTraits<unsigned, BGSCharacterMorph::Transform,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<MorphEntry>, 8> MorphTraits;

// src: PC_PDB_2019 0x1405cff80
template <> MorphEntry* BSTScatterTableKernel<MorphTraits>::GetNewEntry(MorphEntry* apTable)
{
    Entry* presult = nullptr;
    if (uiFree) {
        const unsigned uimask = uiSize - 1;
        do {
            Entry* pentry = apTable + (uiLastFree = (uiLastFree - 1) & uimask);
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Transform

// @f4 0x1405cffe0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_float {
// One slot of a scatter table whose key and value are 8 bytes each.
struct BSTScatterTableEntry_TESNPC_ptr_float
{
    uint64_t           Key;
    uint64_t           value;
    BSTScatterTableEntry_TESNPC_ptr_float* pNext; // NULL when the slot is free
};

// Layout src: modding community (BSTScatterTable).
struct BSTScatterTableKernel
{
    BSTScatterTableEntry_TESNPC_ptr_float* BSTScatterTableKernel_GetNewEntry_TESNPC_float(BSTScatterTableEntry_TESNPC_ptr_float* entries);

    uint32_t pad00;
    uint32_t uiSize; // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;
};

// Takes a free slot, searching downwards from the last one handed out; null when the table is full.
BSTScatterTableEntry_TESNPC_ptr_float* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_TESNPC_float(BSTScatterTableEntry_TESNPC_ptr_float* apTable)
{
    BSTScatterTableEntry_TESNPC_ptr_float* presult = NULL;
    if (uiFree != 0)
    {
        uint32_t mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESNPC_ptr_float* pentry = &apTable[uiLastFree];
            if (pentry->pNext == NULL)
            {
                presult = pentry;
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_float

// @f4 0x1405d0040  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart

// @f4 0x1405d00a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_Actor {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESNPC_ptr_Actor_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* apTable)
{
    BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESNPC_ptr_Actor_ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_Actor

// @f4 0x1405d0100  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION

// @f4 0x1405d0160  shared/formcomponents/TESForm.h:235
// Returns zero.
int ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectCategory() { return CATEGORY_ACTOR; }

// @f4 0x1405d0170  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectName {
struct ConcreteObjectFormFactory_TESNPC_45_13_0 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectName(ConcreteObjectFormFactory_TESNPC_45_13_0* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectName

// @f4 0x1405d0180  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESNPC;

const OBJECT_TYPE kTESNPCObjectType = static_cast<OBJECT_TYPE>(13);
typedef ConcreteObjectFormFactory<
    TESNPC, static_cast<ENUM_FORM_ID>(0x2D),
    kTESNPCObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> TESNPCObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESNPCObjectFactory*)
{
    return kTESNPCObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_GetObjectType

// @f4 0x1405d0190  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint_float {
// BSTScatterTableKernel_GetOccupied_uint_float: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry_unsigned_int_float {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry_unsigned_int_float* a_it, const BSTScatterTableEntry_unsigned_int_float* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry_unsigned_int_float* BSTScatterTableKernel_GetOccupied_uint_float(BSTScatterTableEntry_unsigned_int_float* apStart, BSTScatterTableEntry_unsigned_int_float* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint_float

// @f4 0x1405d01b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSCharacterMorph {
// BSTScatterTableKernel_GetOccupied_BGSCharacterMorph: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    pNext;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* a_it, const BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* BSTScatterTableKernel_GetOccupied_BGSCharacterMorph(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* apStart, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSCharacterMorph

// @f4 0x1405d01d0  gamebryo/corelibs/nimain/NiAVObject.inl:23
namespace ns_NiAVObject_GetParent_TESNPC {
struct NiAVObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    NiNode* m_pkParent;
    const NiNode* GetParent();
};

const NiNode* NiAVObject::GetParent() {
    return m_pkParent;
}
}   // namespace ns_NiAVObject_GetParent_TESNPC

// @f4 0x1405d01e0  shared/tesforms/character/TESActorBase.h:104
namespace ns_TESActorBase_GetPermanentActorValue {
struct TESActorBase {
    virtual void s0();
    virtual void s1();
};


void TESActorBase_GetPermanentActorValue(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((TESActorBase*)((__int64)(self)))->s1();
    return;
}
}   // namespace ns_TESActorBase_GetPermanentActorValue

// @f4 0x1405d01f0  shared/tesforms/objects/TESObject.h:149
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_GetPropertyBridge {
struct ConcreteBoundObjectFormFactory_TESNPC_45_13_0 {
    uint64_t unk00;
    uint64_t pName;
    void* pBridge;
};

void* ConcreteBoundObjectFormFactory_TESNPC_45_13_0_GetPropertyBridge(ConcreteBoundObjectFormFactory_TESNPC_45_13_0* self) {
    return self->pBridge;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_GetPropertyBridge

// @f4 0x1405d0200  shared/tesforms/objects/BGSMod_Bridge.h:139
// Returns the fixed count of items this family of objects holds.
int32_t BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyCount()
{
    return 6;
}

// @f4 0x1405d0210  shared/tesforms/objects/BGSMod_Bridge.h:178
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayName {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0210
template <>
const char* Bridge<TESNPC::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[auiIndex];
    const char* pdisplayname = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = pdisplayname;
    if (pdisplayname) {
        if (!pdisplayname[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayName

// @f4 0x1405d0250  shared/tesforms/objects/BGSMod_Bridge.h:194
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pDisplayName[];
}

void* BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayNameGS(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pDisplayName[offset];
}

// @f4 0x1405d0270  shared/tesforms/objects/BGSMod_Bridge.h:206
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayScale {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader
{
	float BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader::BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayScale(uint32_t auiIndex) const
{
	return BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[auiIndex].GetFloat();
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyDisplayScale

// @f4 0x1405d02a0  shared/tesforms/objects/BGSMod_Bridge.h:218
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyHigherIsBad {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_bHigherIsBad[];

uint8_t BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyHigherIsBad(void* object, uint32_t auiIndex)
{
    return BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_bHigherIsBad[auiIndex].unknown000;
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyHigherIsBad

// @f4 0x1405d02c0  shared/tesforms/objects/BGSMod_Bridge.h:148
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyIndex {
extern uint8_t BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pName[];

uint32_t BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyIndex(uint64_t self,int64_t apProperty)

{

  int stricmp;

  uint32_t index;

  int64_t *value3;

  index = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pName);

  do {

    if ((*value3 != 0) && (apProperty != 0)) {

      stricmp = _stricmp((const char*)(*value3), (const char*)(apProperty));

      if (stricmp == 0) {

        return index;

      }

    }

    index = index + 1;

    value3 = value3 + 6;

  } while (index < 6);

  return 0xffffffff;

}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyIndex

// @f4 0x1405d0330  shared/tesforms/objects/BGSMod_Bridge.h:167
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pName[];
}

void* BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA_0_pName[offset];
}

// @f4 0x1405d0350  shared/tesforms/objects/BGSMod_Bridge.h:259
namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyValue {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0350
template <>
bool Bridge<TESNPC::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& arData, Filter::Value& arDest) const
{
    return ReadProperty<&PropertyEntry::get>(BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[auiIndex], arData, arDest);
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESNPC_InstanceData_GetPropertyValue

// @f4 0x1405d0380  gamebryo/corelibs/nimain/NiColor.h:262
// addr: 0x1405d0380
// src: public symbol name, PC_PDB_2019 0x1405d0380

// A colour with four float channels.
struct LocalNiColorA
{
    float r;  // 0x00
    float g;  // 0x04
    float b;  // 0x08
    float a;  // 0x0c
};

// NiColorA::GetRGBA: scales each channel to a byte and packs them with red
// in the lowest byte and alpha in the highest.
void NiColorA_GetRGBA(LocalNiColorA* self, unsigned int* auiOut)
{
    unsigned char aucChannel[4];
    unsigned int auiHigh[1];

    aucChannel[1] = (unsigned char)(unsigned int)(self->g * 255.0f);
    aucChannel[2] = (unsigned char)(unsigned int)(self->b * 255.0f);
    auiHigh[0] = (unsigned int)(self->a * 255.0f) << 8;
    *auiOut = (((auiHigh[0] | aucChannel[2]) << 8 | aucChannel[1]) << 8) | (unsigned char)(unsigned int)(self->r * 255.0f);
}

// @f4 0x1405d03e0  shared/misc/BSTransformExtra.h:30
extern const NiRTTI BSTransformExtra_ms_RTTI;

class BSTransformExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTransformExtra::GetRTTI() const
{
    return &BSTransformExtra_ms_RTTI;
}

// @f4 0x1405d03f0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:616
namespace ns_BSFlattenedBoneRef_GetRotate {
struct Data
{
    uint8_t unk00[0x30];
    uint8_t value[8]; // 0x30
};

extern uint8_t NiMatrix3_IDENTITY[]; // the default value

// A 0xa0-byte entry: its own value at 0, or an override at 0x88.
struct Entry
{
    uint8_t         value[0x88]; // 0x00
    Data* override;    // 0x88
    uint8_t         unk90[0x10];
};

struct Owner
{
    uint8_t          unk000[0x30];
    uint8_t          value[0x118]; // 0x30
    Entry* entries;      // 0x148
};

struct BSFlattenedBoneRef
{
    void* BSFlattenedBoneRef_GetRotate() const;

    Owner* spBaseObj; // 0x00
    int32_t          iBone; // 0x08
};

void* BSFlattenedBoneRef::BSFlattenedBoneRef_GetRotate() const
{
    if (spBaseObj)
    {
        if (iBone >= 0)
        {
            Entry* entry = &spBaseObj->entries[iBone];
            return entry->override ? entry->override->value : entry->value;
        }
        return spBaseObj->value;
    }
    return NiMatrix3_IDENTITY;
}
}   // namespace ns_BSFlattenedBoneRef_GetRotate

// @f4 0x1405d0430  shared/tesforms/character/TESRace.h:717
float TESRace_GetSexFaceOffset(int aeSex)
{
    if (aeSex == SEX_MALE)
    {
        return -2.0f;
    }
    return 2.0f;
}

// @f4 0x1405d0450  shared/tesforms/character/TESRace.h:734
namespace ns_TESRace_GetTintingTemplate {
// src: reasoned
struct TESRace
{
    void* TESRace_GetTintingTemplate(int32_t index) const;

    uint8_t unk000[0x698];
    void**  slots[1]; // 0x698, indexed
};

// The value in the indexed slot, or NULL when the slot is empty.
void* TESRace::TESRace_GetTintingTemplate(int32_t aeSex) const
{
    void** slot = slots[aeSex];
    return slot ? *slot : NULL;
}
}   // namespace ns_TESRace_GetTintingTemplate

// @f4 0x1405d0470  shared/tesforms/objects/BGSMod_Bridge.h:229
struct BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result
{
    uint8_t unknown000;
};

class BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* unknown010() = 0;
};

BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* BGSMod_Property_Bridge_TESNPC_InstanceData_GetViewablePropertyName(BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object* object)
{
    BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}

// @f4 0x1405d06d0  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BGSHeadPart_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}

// @f4 0x1405d0810  shared/tesforms/character/BGSHeadPart.h:137
struct PointerCollection
{
    uint8_t collectionState[0x78];
    const void** ExtraParts_pBuffer;
    uint32_t ExtraParts_iAllocSize;
    uint32_t growth;
    uint32_t ExtraParts_iSize;

    uint32_t Find(const void* key) const
    {
        const uint32_t entryCount = ExtraParts_iSize;
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < entryCount; ++index)
        {
            if (found != uint32_t(-1))
            {
                break;
            }
            if (ExtraParts_pBuffer[index] == key)
            {
                found = index;
            }
        }
        return found;
    }
};

bool BGSHeadPart_IsHeadPartInList(const PointerCollection* collection, const void* key)
{
    return collection->Find(key) != uint32_t(-1);
}

// @f4 0x1405d0880  shared/tesforms/character/TESActorBase.h:107
// Does nothing (an empty override or callback).
void TESActorBase_ModActorValue()
{
}

// @f4 0x1405d0890  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuOpenCloseEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405d08c0  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_BGSHeadPart_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x1405d08f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_MoveItems {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRelationshipPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSRelationship*));
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405d0920  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_MoveItems {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESBoundObjectPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESBoundObject*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405d0950  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BGSCharacterMorph(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x1405d09d0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BGSCharacterMorph {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BGSCharacterMorph(layout::BSTBTreePolicy_Group* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSCharacterMorph

// @f4 0x1405d0a20  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_float()
{
}

// @f4 0x1405d0a30  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Transform()
{
}

// @f4 0x1405d0a40  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESNPC_float()
{
}

// @f4 0x1405d0a50  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESNPC_BGSHeadPart()
{
}

// @f4 0x1405d0a60  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESNPC_Actor()
{
}

// @f4 0x1405d0a70  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BODY_MORPH_REGION()
{
}

// @f4 0x1405d0a80  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEnd {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* pNext;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEnd(UnkObject* apPage) {
    return &apPage->pNext;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEnd

// @f4 0x1405d0a90  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEndT {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* pNext;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEndT(UnkObject* apPage) {
    return &apPage->pNext;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_PageEndT

// @f4 0x1405d0aa0  shared/ai/ActorValue.h:192
namespace ns_ActorValue_QACTION_POINTS {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QACTION_POINTS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x8); }
}   // namespace ns_ActorValue_QACTION_POINTS

// @f4 0x1405d0b70  bscore/bstbtree.h:347
// A node of a sorted tree of 64-bit keys: up to six keys and seven children.
struct KeyTreeNode {
    uint64_t Entries[6];
    KeyTreeNode* pNodes[7];
    uint32_t uiUsedEntries;
};

struct KeyTree {
    void* pScrapHeap;
    void* unk08;
    KeyTreeNode* pRoot;

    bool Contains(const uint64_t& key) const;
};

// src: reasoned name (a bisecting membership test that returns found/not found)
// Returns whether the tree holds the key, bisecting each node's sorted keys and descending into the child that
// would hold it.
bool KeyTree::Contains(const uint64_t& key) const
{
    if (pRoot) {
        KeyTreeNode* node = pRoot;
        bool found = false;
        do {
            uint32_t count = node->uiUsedEntries;
            uint32_t low = 0;
            uint32_t high = count;
            while (low < high) {
                uint32_t middle = (low + high) >> 1;
                if (key <= node->Entries[middle]) {
                    high = middle;
                } else {
                    low = middle + 1;
                }
            }
            if (high < count && node->Entries[high] == key) {
                found = true;
                break;
            }
            node = node->pNodes[high];
        } while (node);
        return found;
    }
    return false;
}

// @f4 0x1405d0fc0  shared/ai/ActorValue.h:263
namespace ns_ActorValue_QSPEED_MULT {
// ActorValue_QSPEED_MULT: the pointer at +0x238 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    uint64_t pMORALITY;  // 158
    uint64_t pMOVEMENT_NOISE_MULT;  // 160
    uint64_t pNIGHT_EYE_BONUS;  // 168
    uint64_t pPERCEPTION;  // 170
    uint64_t pPERCEPTION_CONDITION;  // 178
    uint64_t pPICKPOCKET;  // 180
    uint64_t pPOISON_RESISTANCE;  // 188
    uint64_t pPOWER_ARMOR_BATTERY;  // 190
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;  // 198
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;  // 1A0
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 1A8
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 1B0
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 1B8
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 1C0
    uint64_t pRAD_HEALTH_MAX;  // 1C8
    uint64_t pRADS;  // 1D0
    uint64_t pFATIGUE_AP_MAX;  // 1D8
    uint64_t pFATIGUE;  // 1E0
    uint64_t pREFLECT_DAMAGE;  // 1E8
    uint64_t pRESTORE_CONDITION_RATE;  // 1F0
    uint64_t pRIGHT_ATTACK_CONDITION;  // 1F8
    uint64_t pRIGHT_ITEM_CHARGE;  // 200
    uint64_t pRIGHT_MOBILITY_CONDITION;  // 208
    uint64_t pROTATION_SPEED_CONDITION;  // 210
    uint64_t pSHIELD_PERKS;  // 218
    uint64_t pSHOUT_RECOVERY_MULT;  // 220
    uint64_t pSNEAK;  // 228
    uint64_t pSPEECHCRAFT;  // 230
    void*    pSPEED_MULT;  // 238
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QSPEED_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pSPEED_MULT;
}
}   // namespace ns_ActorValue_QSPEED_MULT

// @f4 0x1405d12a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_MenuOpenCloseEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_MenuOpenCloseEvent_RegisterSink

// @f4 0x1405d1450  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_float {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_float
{
    unsigned int Key;
    unsigned int pad04;
    BSTScatterTableEntry_unsigned_int_float* pNext;
};

struct Table_BSTScatterTableBase_Rehash_uint_float
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_float* entries;
};

void BSTScatterTableKernel_SetAt_float_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_float* table, BSTScatterTableEntry_unsigned_int_float* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_float* source);

void BSTScatterTableBase_Rehash_uint_float(Table_BSTScatterTableBase_Rehash_uint_float* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_float* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_float* entries = (BSTScatterTableEntry_unsigned_int_float*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_float), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_float* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_float_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_float

// @f4 0x1405d1560  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Transform {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform
{
    unsigned int Key;
    unsigned int pad04;
    void* value[4];
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* pNext;
};

struct Table_BSTScatterTableBase_Rehash_Transform
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entries;
};

void BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_Transform* table, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* source);

void BSTScatterTableBase_Rehash_Transform(Table_BSTScatterTableBase_Rehash_Transform* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entries = (BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Transform

// @f4 0x1405d1670  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESNPC_float {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESNPC_float_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_TESNPC_float();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESNPC_float() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESNPC_float_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESNPC_float

// @f4 0x1405d1780  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart

// @f4 0x1405d1890  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESNPC_Actor {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2(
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
    void BSTScatterTableBase_Rehash_TESNPC_Actor();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESNPC_Actor() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESNPC_Actor

// @f4 0x1405d19a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BODY_MORPH_REGION {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESNPC_2(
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
    void BSTScatterTableBase_Rehash_BODY_MORPH_REGION();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BODY_MORPH_REGION() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESNPC_2(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BODY_MORPH_REGION

// @f4 0x1405d1ab0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESNPC_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_TESNPC_ptr
{
    void* m_item;
    BSSimpleList_TESNPC_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_TESNPC_ptr* node, void* context);

void BSSimpleList_TESNPC_RemoveAll(BSSimpleList_TESNPC_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESNPC_Remove(BSSimpleList_TESNPC_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_TESNPC_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_TESNPC_ptr* prev = list;
    BSSimpleList_TESNPC_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESNPC_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_TESNPC_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESNPC_Remove

// @f4 0x1405d1be0  bscore/BSTArray.inl:1040
void BSTArray_BGSHeadPart_BSScrapArrayAllocator_Remove(layout::BSTArray_BGSHeadPart* self, uint32_t index, uint32_t count)
{
    layout::BSTArray_BGSHeadPart* raw = self;
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(raw) + 0x18);
    if (count == base->size) {
        if (raw->pBuffer != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(raw->pBuffer, index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}

// @f4 0x1405d1c50  bscore/BSTArray.inl:1040
void BSTArray_BGSRelationship_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405d1cb0  bscore/BSTArray.inl:1040
void BSTArray_TESBoundObject_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405d1d10  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSCharacterMorph {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSCharacterMorph(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSCharacterMorph

// @f4 0x1405d1d60  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESNPC_float {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESNPC_float(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESNPC_float

// @f4 0x1405d1db0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSCharacterMorph {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSCharacterMorph(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSCharacterMorph

// @f4 0x1405d1dd0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESNPC_float {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESNPC_float(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESNPC_float

// @f4 0x1405d1df0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESNPC_RemoveAll {
struct BSSimpleList_TESNPC_ptr { TESNPC* m_item; BSSimpleList_TESNPC_ptr* m_pkNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_TESNPC_RemoveAll(BSSimpleList_TESNPC_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_TESNPC_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self->m_pkNext, apArg);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_TESNPC_RemoveAll(reinterpret_cast<BSSimpleList_TESNPC_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_TESNPC_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_TESNPC_RemoveAll

// @f4 0x1405d1ec0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_RemoveAt {
class BGSHeadPart;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct HeadPartArray : BSScrapArrayAllocator, BSTArrayBase
{
    BGSHeadPart** RemoveAt(const struct BSTArrayIterator_BGSHeadPart_ptr& where);
};

// BSTArrayIterator<BGSHeadPart*>  // src: PDB 1.10.155
struct BSTArrayIterator_BGSHeadPart_ptr
{
    BGSHeadPart** pCurrent;
};

// Element position of an iterator, in elements.  src: reasoned
struct ElementIndex
{
    __int64 value;
    ElementIndex(const BSTArrayIterator_BGSHeadPart_ptr& where, const HeadPartArray* array)
        : value(((char*)where.pCurrent - (char*)array->data) >> 3) {}
};

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
BSTArrayIterator_BGSHeadPart_ptr* BSTArray_BGSHeadPart_BSScrapArrayAllocator_RemoveAt(HeadPartArray* array, BSTArrayIterator_BGSHeadPart_ptr* result, const BSTArrayIterator_BGSHeadPart_ptr& aWhere)
{
    ElementIndex index(aWhere, array);
    uint32_t iSize = array->size;
    BGSHeadPart** pBuffer = (BGSHeadPart**)array->data;
    if (iSize == 1)
    {
        if (pBuffer)
            array->size = 0;
    }
    else
    {
        array->MoveItems(pBuffer, (uint32_t)index.value, (uint32_t)index.value + 1u, iSize - (uint32_t)index.value - 1u, 8u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = 0;
    else
        result->pCurrent = (BGSHeadPart**)((char*)array->data + 8 * (uint64_t)(uint32_t)index.value);
    return result;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_RemoveAt

// @f4 0x1405d1f60  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_float {
// BSTHashMapBase_RemoveAt_uint_float: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_float(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_float(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_float

// @f4 0x1405d1fc0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSHeadPart {
// BSTHashMapBase_RemoveAt_BGSHeadPart: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSHeadPart(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSHeadPart(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSHeadPart

// @f4 0x1405d2020  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_TESNPC_Actor {
// BSTHashMapBase_RemoveAt_TESNPC_Actor: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_TESNPC_Actor(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_TESNPC_Actor(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESNPC_Actor

// @f4 0x1405d2080  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_float_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_float_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_float_BSTScatterTableHeapAllocator

// @f4 0x1405d20b0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSHeadPart {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSHeadPart(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSHeadPart

// @f4 0x1405d20e0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_Actor {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_Actor(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_Actor

// @f4 0x1405d2110  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_float_Iterator {
struct BSTScatterTableEntry_unsigned_int_float {
    uint32_t Key;
    float Value;
    BSTScatterTableEntry_unsigned_int_float* pNext;
};

struct BSTScatterTableBase_Iterator {
    BSTScatterTableEntry_unsigned_int_float* pCurr;
    BSTScatterTableEntry_unsigned_int_float* pEnd;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_float* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry_unsigned_int_float* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const BSTScatterTableEntry_unsigned_int_float* entry, const BSTScatterTableEntry_unsigned_int_float* end) {
    return entry < end && entry->pNext == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_float_Iterator(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* __restrict result, BSTScatterTableBase_Iterator* __restrict aWhere) {
    BSTScatterTableEntry_unsigned_int_float* current = aWhere->pCurr;
    if (current != 0) {
        BSTScatterTableEntry_unsigned_int_float* next = current->pNext;
        if (next != 0) {
            BSTScatterTableEntry_unsigned_int_float* vacated;
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->Key, 0);
                BSTScatterTableEntry_unsigned_int_float* bucket = &table->pTable[(table->uiSize - 1) & hash];
                if (bucket != current) {
                    BSTScatterTableEntry_unsigned_int_float* previous = bucket;
                    while (previous->pNext != current) {
                        previous = previous->pNext;
                    }
                    previous->pNext = table->pTerminator;
                }
                vacated = current;
                ++current;
            } else {
                current->Key = next->Key;
                current->Value = next->Value;
                current->pNext = next->pNext;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->pNext = 0;
            ++table->uiFree;
        }
        while (IsEmptyEntry(current, aWhere->pEnd)) {
            ++current;
        }
    }
    result->pCurr = current;
    result->pEnd = aWhere->pEnd;
    return result;
}

}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_float_Iterator

// @f4 0x1405d2200  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_float_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_RemoveAtImpl_uint_float: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_float(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_float(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_float_BSTScatterTableHeapAllocator

// @f4 0x1405d2260  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSHeadPart {
// BSTScatterTableBase_RemoveAtImpl_BGSHeadPart: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSHeadPart(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSHeadPart(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSHeadPart

// @f4 0x1405d22c0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESNPC_Actor {
// BSTScatterTableBase_RemoveAtImpl_TESNPC_Actor: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_TESNPC_Actor(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_TESNPC_Actor(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESNPC_Actor

// @f4 0x1405d2320  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MenuOpenCloseEvent {
void BSTArray_RemoveFast_MenuOpenCloseEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MenuOpenCloseEvent

// @f4 0x1405d2380  bscore/BSTArray.inl:1146
void BSTArray_BGSHeadPart_BSScrapArrayAllocator_RemoveFast(layout::BSTArray_BGSHeadPart* self, uint32_t index, uint32_t count)
{
    layout::BSTArray_BGSHeadPart* raw = self;
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(raw) + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(raw->pBuffer, index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}

// @f4 0x1405d23e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_RemoveHeadPage {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t cBuffer[0x30];
    Page* pNext;
};

struct BSTObjectArena_NiAVObject_ptr_BSTObjectArenaScrapAlloc_6 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint8_t* pCurrAddPos;
    uint8_t* pCurrHeadPos;
    uint32_t Size;
};

// src: reasoned name
void PopFrontPage(BSTObjectArena_NiAVObject_ptr_BSTObjectArenaScrapAlloc_6* queue, bool abFreeMemory) {
    Page* cur = queue->pHead;
    Page* next = cur->pNext;
    if (cur == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    } else {
        queue->pCurrHeadPos = next->cBuffer;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->pNext = queue->pAvail;
        queue->pAvail = queue->pHead;
    }
    queue->pHead = next;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_RemoveHeadPage

// @f4 0x1405d2450  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSCharacterMorph {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSCharacterMorph(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSCharacterMorph

// @f4 0x1405d24a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_float {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESNPC_float(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_float

// @f4 0x1405d24f0  shared/tesforms/character/BGSKeyword.h:534
namespace ns_BGSTypedKeywordValueArray_2_RemoveKeyword {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct BGSTypedKeywordValue_2 {
    uint16_t KeywordIndex;   // 00

    BGSTypedKeywordValue_2() : KeywordIndex(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
};

// A list of form indices.
struct BGSTypedKeywordValueArray_2 {
    BGSTypedKeywordValue_2* pArray;   // 00
    uint32_t uiSize;       // 08
};

class D24F0Form;

D24F0Form* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t index);   // the form an index names

// src: reasoned name (removes a form from an index list; the real name is not known yet).
// Finds the form's index and, when listed, makes a list one shorter without it and frees the old list.
void BGSTypedKeywordValueArray_2_RemoveKeyword(BGSTypedKeywordValueArray_2* list, D24F0Form* apKeyword)
{
    if (!apKeyword) {
        return;
    }
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->uiSize; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, list->pArray[i].KeywordIndex) == apKeyword) {
            found = i;
            i = list->uiSize;
        }
    }
    if (found == 0xFFFFFFFF) {
        return;
    }
    BGSTypedKeywordValue_2* indices = new BGSTypedKeywordValue_2[list->uiSize - 1];
    uint32_t uiindex = 0;
    for (uint32_t i = 0; i < list->uiSize; ++i) {
        if (i != found) {
            BGSTypedKeywordValue_2* slot = &indices[uiindex++];
            *slot = list->pArray[i];
        }
    }
    delete[] list->pArray;
    --list->uiSize;
    list->pArray = indices;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_RemoveKeyword

// @f4 0x1405d2650  bscore/BSTObjectArena.h:72
// A block of six 8-byte slots followed by the next-block link.
struct Block
{
    uint64_t         slots[6]; // 0x00
    Block* next;     // 0x30
};

// A queue of 8-byte slots kept in linked blocks.
struct SlotQueue
{
    uint64_t* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve();
    Block* BSTObjectArenaScrapAlloc_Allocate(uint64_t size); // allocates a block

    uint8_t           unk00[0x10];
    Block** ppTail;      // 0x10, link to fill with the next block
    Block*  pCurr;   // 0x18
    Block*  pAvail;  // 0x20
    uint64_t*         pCurrAddPos;    // 0x28
    Block*  pCurrHeadPos;     // 0x30
    uint32_t          Size;     // 0x38
};

// Reserves the next slot, starting a new block when the current one is full.
uint64_t* SlotQueue::BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve()
{
    if (!pCurr || pCurrAddPos == pCurr->slots + 6)
    {
        Block* block = pAvail;
        if (block)
        {
            pAvail = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(Block));
        }
        if (block)
        {
            block->next = NULL;
            *ppTail = block;
            ppTail = &block->next;
        }
        pCurr = block;
        pCurrAddPos = block->slots;
        if (!pCurrHeadPos)
        {
            pCurrHeadPos = block;
        }
    }
    ++Size;
    return pCurrAddPos++;
}

// @f4 0x1405d2700  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1405d27c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_float_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_BSTScatterTableHeapAllocator

// @f4 0x1405d2950  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator {
// An entry of the map (48 bytes): its key first and the chain link at +0x28 (the sentinel ends a chain; NULL marks a
// free entry).
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform {
    uint32_t Key;           // 00
    char unk04[0x24];       // 04
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* pNext;       // 28
};

// The map: its capacity (a power of two), free entry count, the free search position and the chain sentinel.
struct BSTScatterTableKernel {
    uint32_t unk00;              // 00
    uint32_t uiSize;           // 04
    uint32_t uiFree;          // 08
    uint32_t uiLastFree;          // 0C
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* pTerminator;        // 10
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // hashes a key

// Takes a free entry, searching backwards from the last position.
inline BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* C2950TakeFree(BSTScatterTableKernel* map, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entries)
{
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* found = NULL;
    if (map->uiFree) {
        do {
            map->uiLastFree = (map->uiLastFree - 1) & (map->uiSize - 1);
            BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entry = &entries[map->uiLastFree];
            if (!entry->pNext) {
                found = entry;
            }
        } while (!found);
        --map->uiFree;
    }
    return found;
}

// src: reasoned name (the insert of a scatter-table map with 48-byte entries; the real name is not known yet).
// Inserts a new entry under its hash: into an empty home entry directly; otherwise into a free entry chained after
// the home entry (when the entry there belongs to that chain) or into the home entry after moving the displaced
// entry to the free one. Returns false only when there are no entries.
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(BSTScatterTableKernel* map, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* entries, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* apEntry)
{
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* phead = &entries[auiHashValue & (map->uiSize - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform), apEntry, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform));
            phead->pNext = map->pTerminator;
            --map->uiFree;
            return true;
        }
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* freeEntry = C2950TakeFree(map, entries);
        uint32_t homeHash;
        BSCRC32_GenerateCRC_2(&homeHash, phead->Key, 0);
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* home = &entries[homeHash & (map->uiSize - 1)];
        if (phead == home) {
            memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform), apEntry, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform));
            freeEntry->pNext = phead->pNext;
            phead->pNext = freeEntry;
        } else {
            BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform* previous = home;
            while (previous->pNext != phead) {
                previous = previous->pNext;
            }
            memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform), phead, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform));
            previous->pNext = freeEntry;
            memcpy_s(phead, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform), apEntry, sizeof(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Transform));
            phead->pNext = map->pTerminator;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator

// @f4 0x1405d2af0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESNPC_float_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESNPC_float(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_BSTScatterTableHeapAllocator

// @f4 0x1405d2c40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator

// @f4 0x1405d2d90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC_2

// @f4 0x1405d2ee0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESNPC_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESNPC_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_2

// @f4 0x1405d3030  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    bool* rHandler;
    uint32_t uiUniqueKey;
};

BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, int* split, BSTBTreePolicy_EntryAccum* result, const uint64_t* key, void* value,
                   BSTBTreePolicy_PreviousValueInvokedDetect* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->pRoot) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        tree->pRoot = node;
        node->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* root = tree->pRoot;
    bool seen;
    BSTBTreePolicy_EntryAccum result;
    result.pNode = 0;
    int split = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 1;
        node->pNodes[0] = root;
        node->Entries[0] = result.Entry;
        node->pNodes[1] = result.pNode;
        tree->pRoot = node;
    }
    tree->uiActiveEntry += state.uiUniqueKey;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet

// @f4 0x1405d3150  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_float(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_float(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator

// @f4 0x1405d31e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_Transform(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_Transform(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator

// @f4 0x1405d3270  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESNPC_float(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESNPC_float(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableHeapAllocator

// @f4 0x1405d3300  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(map);
}

// @f4 0x1405d3390  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BODY_MORPH_REGION(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESNPC_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BODY_MORPH_REGION(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_2

// @f4 0x1405d3470  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:913
namespace ns_BSFlattenedBoneTree_SetBoneRotate {
// Sets the rotation of one slot: written to the attached object's local transform when the
// slot has an object, otherwise kept in the slot itself.
struct NiPoint4
{
    float v_x;
    float v_y;
    float v_z;
    float v_w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        float newW = other.v_w;
        float newZ = other.v_z;
        float newY = other.v_y;
        float newX = other.v_x;
        v_x = newX;
        v_y = newY;
        v_z = newZ;
        v_w = newW;
        return *this;
    }
};

struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

struct NiNode
{
    uint8_t unk00[0x30];
    NiMatrix3 m_kLocal;
};

struct FlattenedBone
{
    NiMatrix3 Local;
    uint8_t unk30[0x58];
    NiNode* spGBNode;
    uint8_t unk90[0x10];
};

struct BSFlattenedBoneTree
{
    uint8_t unk000[0x148];
    FlattenedBone* pBoneA;

    void BSFlattenedBoneTree_SetBoneRotate(int index, const NiMatrix3& rotate);
};

void BSFlattenedBoneTree::BSFlattenedBoneTree_SetBoneRotate(int aiBone, const NiMatrix3& kRot)
{
    FlattenedBone& rbone = pBoneA[aiBone];
    if (rbone.spGBNode)
        rbone.spGBNode->m_kLocal = kRot;
    else
        rbone.Local = kRot;
}
}   // namespace ns_BSFlattenedBoneTree_SetBoneRotate

// @f4 0x1405d3570  game/ai/PlayerCharacter.h:1274
namespace ns_PlayerCharacter_SetCharGenRace {
class TESRace;
struct PlayerCharacter {
    char m_pad_0x0[0xd10];
    void* pCharGenRace;
    void SetCharGenRace(TESRace* v);
};

void PlayerCharacter::SetCharGenRace(TESRace* apRace) { pCharGenRace = apRace; }
}   // namespace ns_PlayerCharacter_SetCharGenRace

// @f4 0x1405d3580  shared/tesforms/character/TESActorBase.h:91
namespace ns_TESActorBase_SetCombatStyle {
// src: RTTI .?AVTESActorBase@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESActorBase {
public:
    virtual void SetCombatStyle();  // vtable slot 105
};

// Does nothing in this class.
void TESActorBase::SetCombatStyle()
{
}
}   // namespace ns_TESActorBase_SetCombatStyle

// @f4 0x1405d3590  shared/tesforms/character/TESNPC.h:342
namespace ns_TESNPC_SetCrimeFaction {
class TESFaction;
struct TESNPC {
    char m_pad_0x0[0x2c8];
    void* pCrimeFaction;
    void SetCrimeFaction(TESFaction* v);
};

void TESNPC::SetCrimeFaction(TESFaction* apFaction) { pCrimeFaction = apFaction; }
}   // namespace ns_TESNPC_SetCrimeFaction

// @f4 0x1405d35a0  shared/tesforms/character/TESNPC.h:348
namespace ns_TESNPC_SetFaceNPC {
struct TESNPC {
    char m_pad_0x0[0x270];
    void* pFaceNPC;
    void SetFaceNPC(TESNPC* v);
};

void TESNPC::SetFaceNPC(TESNPC* apNPC) { pFaceNPC = apNPC; }
}   // namespace ns_TESNPC_SetFaceNPC

// @f4 0x1405d35b0  bscore/bstbtree.h:188
struct ValuePair
{
    uint64_t Entry;
    uint64_t pNode;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void BSTBTreePolicy_Node_SetFromAccum_BGSCharacterMorph(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->Entry;
    }
    uint64_t value = pair->pNode;
    ++index;
    container->unknown030[index] = value;
}

// @f4 0x1405d35d0  game/ai/PlayerCharacter.h:809
// Returns the value for the argument.  src: reasoned name
extern "C" void* Actor_GetActorHandle(void* a2, void* aOut);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0xd78];
    int hHelloActor;  // 0xD78
};

// Copies the argument's value into the object.
// src: reasoned name
void PlayerCharacter_SetHelloActor(Self* self, void* apActor)
{
    if (apActor == NULL)
        return;

    int value;
    int* result = (int*)Actor_GetActorHandle(apActor, &value);
    self->hHelloActor = *result;
}

// @f4 0x1405d3600  shared/tesforms/character/BGSKeyword.h:228
namespace ns_BGSTypedKeywordValue_2_SetKeyword {
struct BGSTypedKeywordValue_2;

struct BGSTypedKeywordValue_2
{
	unsigned short KeywordIndex;
};

unsigned short BGSKeyword_GetIndexForTypedKeyword(unsigned __int64, unsigned int);

void BGSTypedKeywordValue_2_SetKeyword(BGSTypedKeywordValue_2* apThis, unsigned __int64 apKeyword)
{
	unsigned short indexForTypedKeyword = BGSKeyword_GetIndexForTypedKeyword(apKeyword, BGSKeyword::AttachPoint);
	unsigned __int64 v0 = indexForTypedKeyword;
	apThis->KeywordIndex = (unsigned short)v0;
}
}   // namespace ns_BGSTypedKeywordValue_2_SetKeyword

// @f4 0x1405d3640  shared/tesforms/character/TESNPC.h:585
namespace ns_TESNPC_SetObjectVoiceType {
class BGSVoiceType;
struct TESNPC {
    char m_pad_0x0[0x90];
    void* pVoiceType;
};

void TESNPC_SetObjectVoiceType(TESNPC* self, BGSVoiceType* apType) { self->pVoiceType = apType; }
}   // namespace ns_TESNPC_SetObjectVoiceType

// @f4 0x1405d3650  bscore/bstbtree.h:186
void BSTBTreePolicy_Node_SetRightEntryNode_BGSCharacterMorph(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}

// @f4 0x1405d3660  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:568
namespace ns_BSFlattenedBoneRef_SetRotate {
// src: PC_PDB_2019 0x1405d3660

class NiPoint4
{
public:
    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        Set(arOther.x, arOther.y, arOther.z, arOther.w);
        return *this;
    }

    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0c
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (int i = 0; i < 3; i++)
        {
            m_pEntry[i] = arOther.m_pEntry[i];
        }
        return *this;
    }

    NiPoint4 m_pEntry[3]; // +0x00
};

class BSFlattenedBoneTree
{
public:
    void SetBoneRotate(int aiBone, const NiMatrix3& arRotate);

    uint32_t unk00; // +0x00
    uint32_t unk04; // +0x04
    uint32_t m_uiRefCount; // +0x08
    uint32_t unk0c; // +0x0c
    uint32_t unk10; // +0x10
    uint32_t unk14; // +0x14
    uint32_t unk18; // +0x18
    uint32_t unk1c; // +0x1c
    uint32_t unk20; // +0x20
    uint32_t unk24; // +0x24
    uint32_t unk28; // +0x28
    uint32_t unk2c; // +0x2c
    NiMatrix3 m_kLocal_m_Rotate; // +0x30
};

class BSFlattenedBoneRef
{
public:
    void SetRotate(const NiMatrix3& arRotate) const;

private:
    BSFlattenedBoneTree* spBaseObj; // +0x00
    int iBone;                      // +0x08
};

void BSFlattenedBoneRef::SetRotate(const NiMatrix3& arRotate) const
{
    if (!spBaseObj)
    {
        return;
    }

    if (iBone >= 0)
    {
        spBaseObj->SetBoneRotate(iBone, arRotate);
        return;
    }

    spBaseObj->m_kLocal_m_Rotate = arRotate;
}
}   // namespace ns_BSFlattenedBoneRef_SetRotate

// @f4 0x1405d36f0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:313
// Stand-in for the owner class until include/ defines it.
struct BSGeometrySegmentData {
    uint8_t unknown0[56];
    int uiSegToZeroMap;
    void SetSegToZeroMap(unsigned int auiValue);
};

// Stores the incoming value into the object's field.
void BSGeometrySegmentData::SetSegToZeroMap(unsigned int auiValue) { uiSegToZeroMap = auiValue; }

// @f4 0x1405d3700  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetSize {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSHeadPartPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BGSHeadPart*));
        } else {
            bres = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSHeadPart*));
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetSize

// @f4 0x1405d3790  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize

// @f4 0x1405d3820  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize

// @f4 0x1405d3a10  bscore/bstbtree.h:883
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BGSCharacterMorph(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}

// @f4 0x1405d3ad0  bscore/bstevent.h:166
namespace ns_BSTEventSource_MenuOpenCloseEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_MenuOpenCloseEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MenuOpenCloseEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(BSTEventSource_MenuOpenCloseEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_MenuOpenCloseEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_MenuOpenCloseEvent_UnregisterSink

// @f4 0x1405d3d30  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_begin

// @f4 0x1429d5dd0  shared/tesforms/character/TESNPC.cpp:207
namespace ns_init_TESNPC_AlternateHeadPartListMap {
extern uint8_t atexit_TESNPC_AlternateHeadPartListMap;
void* atexit_atonexit(void*);

void* init_TESNPC_AlternateHeadPartListMap(void) {
    return atexit_atonexit(&atexit_TESNPC_AlternateHeadPartListMap);
}
}   // namespace ns_init_TESNPC_AlternateHeadPartListMap

// @f4 0x1429d5de0  shared/tesforms/character/TESNPC.cpp:376
namespace ns_init_TESNPC_CharGenPresetFaceList {
extern uint8_t atexit_TESNPC_CharGenPresetFaceList;
void* atexit_atonexit(void*);

void* init_TESNPC_CharGenPresetFaceList(void) {
    return atexit_atonexit(&atexit_TESNPC_CharGenPresetFaceList);
}
}   // namespace ns_init_TESNPC_CharGenPresetFaceList

// @f4 0x1429d5df0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESNPC {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESNPC();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESNPC() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESNPC);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESNPC

// @f4 0x1429d5e20  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESNPC {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESNPC(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESNPC

// @f4 0x1429d5e30  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429d5e80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC

// @f4 0x1429d5e90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC

// @f4 0x1429d5ea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC

// @f4 0x1429d5eb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC

// @f4 0x1429d5ec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC

// @f4 0x1429d5ed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC

// @f4 0x1429d5ee0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC);
}

// @f4 0x1429d5ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC

// @f4 0x1429d5f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC

// @f4 0x1429d5f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC

// @f4 0x1429d5f20  shared/tesforms/character/TESNPC.cpp:380
namespace ns_init_TESNPC_fNPCGeneticVariation {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESNPC_fNPCGeneticVariation;
void SettingDestructor_fNPCGeneticVariation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fNPCGeneticVariation"
void InitGameSetting_fNPCGeneticVariation()
{
    GameSettingCollection::Register(&TESNPC_fNPCGeneticVariation, 0.5f);
    atexit_atonexit(SettingDestructor_fNPCGeneticVariation);
}
}   // namespace ns_init_TESNPC_fNPCGeneticVariation

// @f4 0x1429d5f90  shared/tesforms/character/TESNPC.cpp:174
namespace ns_init_AltActivateTextMap_TESNPC {
extern uint8_t atexit_AltActivateTextMap_TESNPC;
void* atexit_atonexit(void*);

void* init_AltActivateTextMap_TESNPC(void) {
    return atexit_atonexit(&atexit_AltActivateTextMap_TESNPC);
}
}   // namespace ns_init_AltActivateTextMap_TESNPC

// @f4 0x1429d5fa0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESNPC {
extern float DEG_1_TESNPC;
extern float DEG_15_TESNPC;

void init_DEG_15_TESNPC()
{
	DEG_15_TESNPC = 15.0f * DEG_1_TESNPC;
}
}   // namespace ns_init_DEG_15_TESNPC

// @f4 0x1429d5fc0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESNPC {
extern float DEG_TO_RAD_TESNPC;
extern float DEG_1_TESNPC;

void init_DEG_1_TESNPC()
{
    DEG_1_TESNPC = DEG_TO_RAD_TESNPC;
}
}   // namespace ns_init_DEG_1_TESNPC

// @f4 0x1429d5fe0  shared/tesforms/character/TESNPC.cpp:358
namespace ns_init_DefaultRace {
extern unsigned char DefaultRace[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultRace();

void init_DefaultRace()
{
    BGSDefaultObject_ctor(DefaultRace, "DefaultRace_DO", 0x11, "Default race for newly-created NPCs.");
    atexit_atonexit(atexit_DefaultRace);
}
}   // namespace ns_init_DefaultRace

// @f4 0x1429d6020  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESNPC[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESNPC()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESNPC, 0);
}

// @f4 0x1429d6030  shared/tesforms/character/TESNPC.cpp:172
namespace ns_init_FacialBoneMorphIntensityMap {
extern uint8_t atexit_FacialBoneMorphIntensityMap;
void* atexit_atonexit(void*);

void* init_FacialBoneMorphIntensityMap(void) {
    return atexit_atonexit(&atexit_FacialBoneMorphIntensityMap);
}
}   // namespace ns_init_FacialBoneMorphIntensityMap

// @f4 0x1429d6040  shared/tesforms/character/TESNPC.cpp:171
namespace ns_init_FemaleKeyword {
extern unsigned char FemaleKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FemaleKeyword();

void init_FemaleKeyword()
{
    BGSDefaultObject_ctor(FemaleKeyword, "FemaleKeyword_DO", 4, "This keyword gets used by TESNPC's HasKeyword to say the npc should load female anims.");
    atexit_atonexit(atexit_FemaleKeyword);
}
}   // namespace ns_init_FemaleKeyword

// @f4 0x1429d6080  shared/tesforms/character/TESNPC.cpp:5440
namespace ns_init_GenderSubTag {
class BSFixedString;

extern BSFixedString GenderSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_GenderSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_GenderSubTag()
{
    BSFixedString_ctor_char(&GenderSubTag, "Gender");
    atexit_atonexit(atexit_GenderSubTag);
}
}   // namespace ns_init_GenderSubTag

// @f4 0x1429d60b0  shared/tesforms/character/TESNPC.cpp:6998
namespace ns_init_MorphRegionMap {
extern uint8_t atexit_MorphRegionMap;
void* atexit_atonexit(void*);

void* init_MorphRegionMap(void) {
    return atexit_atonexit(&atexit_MorphRegionMap);
}
}   // namespace ns_init_MorphRegionMap

// @f4 0x1429d60c0  shared/tesforms/character/TESNPC.cpp:303
extern unsigned char NPCregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsNPC();

void init_NPCregister()
{
    RegisterComponentAccessFunction_ctor(NPCregister, 0x2d, GetComponentsNPC);
}

// @f4 0x1429d60e0  shared/tesforms/character/TESNPC.cpp:188
namespace ns_init_NoWorkbenchRename_DO {
extern unsigned char NoWorkbenchRename_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoWorkbenchRename_DO();

void init_NoWorkbenchRename_DO()
{
    BGSDefaultObject_ctor(NoWorkbenchRename_DO, "NoWorkbenchRename_DO", 4, "Keyword to designate a robot that cannot be renamed at a workbench, e.g. Codsworth.");
    atexit_atonexit(atexit_NoWorkbenchRename_DO);
}
}   // namespace ns_init_NoWorkbenchRename_DO

// @f4 0x1429d6120  shared/tesforms/character/TESNPC.cpp:186
namespace ns_init_PlayerChildKeyword {
extern unsigned char PlayerChildKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerChildKeyword();

void init_PlayerChildKeyword()
{
    BGSDefaultObject_ctor(PlayerChildKeyword, "PlayerChildKeyword_DO", 4, "Actors with this keyword use the player features combined with their opposite spouse NPC.");
    atexit_atonexit(atexit_PlayerChildKeyword);
}
}   // namespace ns_init_PlayerChildKeyword

// @f4 0x1429d6160  shared/tesforms/character/TESNPC.cpp:185
extern unsigned char PlayerSpouseFemale[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerSpouseFemale();

void init_PlayerSpouseFemale()
{
    BGSDefaultObject_ctor(PlayerSpouseFemale, "PlayerSpouseFemale_DO", 0x2d, "The player female spouse NPC.");
    atexit_atonexit(atexit_PlayerSpouseFemale);
}

// @f4 0x1429d61a0  shared/tesforms/character/TESNPC.cpp:184
namespace ns_init_PlayerSpouseMale {
extern unsigned char PlayerSpouseMale[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerSpouseMale();

void init_PlayerSpouseMale()
{
    BGSDefaultObject_ctor(PlayerSpouseMale, "PlayerSpouseMale_DO", 0x2d, "The player male spouse NPC.");
    atexit_atonexit(atexit_PlayerSpouseMale);
}
}   // namespace ns_init_PlayerSpouseMale

// @f4 0x1429d61e0  shared/tesforms/character/TESNPC.cpp:5436
namespace ns_init_PronounIntSubTag {
class BSFixedString;

extern BSFixedString PronounIntSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounIntSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounIntSubTag()
{
    BSFixedString_ctor_char(&PronounIntSubTag, "PronounInt");
    atexit_atonexit(atexit_PronounIntSubTag);
}
}   // namespace ns_init_PronounIntSubTag

// @f4 0x1429d6210  shared/tesforms/character/TESNPC.cpp:5420
namespace ns_init_PronounObjSubTag {
class BSFixedString;

extern BSFixedString PronounObjSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounObjSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounObjSubTag()
{
    BSFixedString_ctor_char(&PronounObjSubTag, "PronounObj");
    atexit_atonexit(atexit_PronounObjSubTag);
}
}   // namespace ns_init_PronounObjSubTag

// @f4 0x1429d6240  shared/tesforms/character/TESNPC.cpp:5428
namespace ns_init_PronounPosObjSubTag {
class BSFixedString;

extern BSFixedString PronounPosObjSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounPosObjSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounPosObjSubTag()
{
    BSFixedString_ctor_char(&PronounPosObjSubTag, "PronounPosObj");
    atexit_atonexit(atexit_PronounPosObjSubTag);
}
}   // namespace ns_init_PronounPosObjSubTag

// @f4 0x1429d6270  shared/tesforms/character/TESNPC.cpp:5424
namespace ns_init_PronounPosSubTag {
class BSFixedString;

extern BSFixedString PronounPosSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounPosSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounPosSubTag()
{
    BSFixedString_ctor_char(&PronounPosSubTag, "PronounPos");
    atexit_atonexit(atexit_PronounPosSubTag);
}
}   // namespace ns_init_PronounPosSubTag

// @f4 0x1429d62a0  shared/tesforms/character/TESNPC.cpp:5432
namespace ns_init_PronounRefSubTag {
class BSFixedString;

extern BSFixedString PronounRefSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounRefSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounRefSubTag()
{
    BSFixedString_ctor_char(&PronounRefSubTag, "PronounRef");
    atexit_atonexit(atexit_PronounRefSubTag);
}
}   // namespace ns_init_PronounRefSubTag

// @f4 0x1429d62d0  shared/tesforms/character/TESNPC.cpp:5416
namespace ns_init_PronounSubTag {
class BSFixedString;

extern BSFixedString PronounSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PronounSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_PronounSubTag()
{
    BSFixedString_ctor_char(&PronounSubTag, "Pronoun");
    atexit_atonexit(atexit_PronounSubTag);
}
}   // namespace ns_init_PronounSubTag

// @f4 0x1429d6300  shared/tesforms/character/TESNPC.cpp:5444
namespace ns_init_RaceSubTag {
class BSFixedString;

extern BSFixedString RaceSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_RaceSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_RaceSubTag()
{
    BSFixedString_ctor_char(&RaceSubTag, "Race");
    atexit_atonexit(atexit_RaceSubTag);
}
}   // namespace ns_init_RaceSubTag

// @f4 0x1429d6330  shared/tesforms/character/TESNPC.cpp:187
namespace ns_init_RemoveBeforeFastTravel_DO {
extern unsigned char RemoveBeforeFastTravel_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RemoveBeforeFastTravel_DO();

void init_RemoveBeforeFastTravel_DO()
{
    BGSDefaultObject_ctor(RemoveBeforeFastTravel_DO, "RemoveBeforeFastTravel_DO", 4, "Objects with this keyword will be removed from the player before fast travel");
    atexit_atonexit(atexit_RemoveBeforeFastTravel_DO);
}
}   // namespace ns_init_RemoveBeforeFastTravel_DO

// @f4 0x1429d6370  shared/tesforms/character/TESNPC.cpp:189
namespace ns_init_ScaleCustomCharController_DO {
extern unsigned char ScaleCustomCharController_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ScaleCustomCharController_DO();

void init_ScaleCustomCharController_DO()
{
    BGSDefaultObject_ctor(ScaleCustomCharController_DO, "ScaleCustomCharController_DO", 4, "Actors with this keyword will scale their custom character controller shape.");
    atexit_atonexit(atexit_ScaleCustomCharController_DO);
}
}   // namespace ns_init_ScaleCustomCharController_DO

// @f4 0x1429d63b0  shared/tesforms/character/TESNPC.cpp:5445
namespace ns_init_ShortNameSubTag {
class BSFixedString;

extern BSFixedString ShortNameSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ShortNameSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_ShortNameSubTag()
{
    BSFixedString_ctor_char(&ShortNameSubTag, "ShortName");
    atexit_atonexit(atexit_ShortNameSubTag);
}
}   // namespace ns_init_ShortNameSubTag

// @f4 0x1429d63e0  shared/tesforms/character/TESNPC.cpp:275
namespace ns_init_UniqueActorLock {
extern uint8_t UniqueActorLock;
void* BSReadWriteLock_ctor(void*);

void* init_UniqueActorLock(void) {
    return BSReadWriteLock_ctor(&UniqueActorLock);
}
}   // namespace ns_init_UniqueActorLock

// @f4 0x1429d63f0  shared/tesforms/character/TESNPC.cpp:274
namespace ns_init_UniqueActorMap {
extern uint8_t atexit_UniqueActorMap;
void* atexit_atonexit(void*);

void* init_UniqueActorMap(void) {
    return atexit_atonexit(&atexit_UniqueActorMap);
}
}   // namespace ns_init_UniqueActorMap

// @f4 0x1429d64c0  shared/tesforms/character/TESNPC.cpp:6474
namespace ns_init_cneckBoneName {
class BSFixedString;

extern BSFixedString cneckBoneName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_cneckBoneName();
extern int atexit_atonexit(void (*cleanup)());

void init_cneckBoneName()
{
    BSFixedString_ctor_char(&cneckBoneName, "Neck");
    atexit_atonexit(atexit_cneckBoneName);
}
}   // namespace ns_init_cneckBoneName

// @f4 0x1429d65d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESNPC {
extern float fHk2BSScaleSC_TESNPC;
extern float fBS2HkScaleSC_TESNPC;

float init_bhkConvert_fBS2HkScaleSC_TESNPC()
{
    fBS2HkScaleSC_TESNPC = 1.0f / fHk2BSScaleSC_TESNPC;
    return 1.0f / fHk2BSScaleSC_TESNPC;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESNPC

// @f4 0x1429d66d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESNPC;
extern float fMaxAngleToConsiderForwardC_TESNPC;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESNPC()
{
    fMaxAngleToConsiderForwardC_TESNPC = DEG_15_TESNPC;
}

// @f4 0x1429d66f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESNPC {
extern float DEG_15_TESNPC;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESNPC;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESNPC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESNPC = DEG_15_TESNPC;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESNPC

// @f4 0x1429d6710  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESNPC {
extern float DEG_1_TESNPC;
extern float fSmallAngleS_TESNPC;

void init_Movement_Constants_fSmallAngleS_TESNPC()
{
    fSmallAngleS_TESNPC = DEG_1_TESNPC;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESNPC

// @f4 0x1429d6730  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESNPC {
extern float DEG_1_TESNPC;
extern float fSmallAngleSpeedS_TESNPC;

void init_Movement_Constants_fSmallAngleSpeedS_TESNPC()
{
    fSmallAngleSpeedS_TESNPC = DEG_1_TESNPC;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESNPC

// @f4 0x1429d6a50  shared/tesforms/character/TESNPC.cpp:271
namespace ns_init_sActorFactory {
class TESNPC;
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory) throw();
int atexit_atonexit(void (*function)());
void atexit_sActorFactory();

// Creates forms of one type; registers itself for its form type on construction.  src: RTTI
class __declspec(novtable) IFormFactory
{
public:
    IFormFactory(uint8_t formType) { IFormFactory_RegisterFormFactory(formType, this); }

    virtual void* Create();
};

// Names a bound object's type for the editor.
struct FormTypeName
{
    const char* name;
};

extern FormTypeName NPCBridgeInstance;

// The factory for one bound-object form class.  src: RTTI
template <class T, int FormType, int Category, int Flags>
class ConcreteBoundObjectFormFactory : public IFormFactory
{
public:
    ConcreteBoundObjectFormFactory() : IFormFactory(FormType), typeName(&NPCBridgeInstance) {}

    virtual void* Create();

    void* reserved;              // 0x08
    FormTypeName* typeName;      // 0x10
};

extern ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0> sActorFactory;

// Dynamic initializer: builds the NPC form factory and registers its destruction at exit.
void init_sActorFactory()
{
    new (&sActorFactory) ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0>();
    atexit_atonexit(atexit_sActorFactory);
}
}   // namespace ns_init_sActorFactory

// @f4 0x1429d6a90  shared/tesforms/character/TESNPC.cpp:5442
namespace ns_init_sGenderFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sGenderFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sGenderFemale();
int atexit_atonexit(void (*callback)());

// src: string sGenderFemale; registers the game setting and its exit handler.
int RegisterSGenderFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sGenderFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sGenderFemale);
}
}   // namespace ns_init_sGenderFemale

// @f4 0x1429d6af0  shared/tesforms/character/TESNPC.cpp:5441
namespace ns_init_sGenderMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sGenderMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sGenderMale();
int atexit_atonexit(void (*callback)());

// src: string sGenderMale; registers the game setting and its exit handler.
int RegisterSGenderMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sGenderMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sGenderMale);
}
}   // namespace ns_init_sGenderMale

// @f4 0x1429d6b50  shared/tesforms/character/TESNPC.cpp:5418
namespace ns_init_sPronounFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounFemale; registers the game setting and its exit handler.
int RegisterSPronounFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounFemale);
}
}   // namespace ns_init_sPronounFemale

// @f4 0x1429d6bb0  shared/tesforms/character/TESNPC.cpp:5438
namespace ns_init_sPronounIntFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounIntFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounIntFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounIntFemale; registers the game setting and its exit handler.
int RegisterSPronounIntFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounIntFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounIntFemale);
}
}   // namespace ns_init_sPronounIntFemale

// @f4 0x1429d6c10  shared/tesforms/character/TESNPC.cpp:5437
namespace ns_init_sPronounIntMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounIntMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounIntMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounIntMale; registers the game setting and its exit handler.
int RegisterSPronounIntMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounIntMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounIntMale);
}
}   // namespace ns_init_sPronounIntMale

// @f4 0x1429d6c70  shared/tesforms/character/TESNPC.cpp:5417
namespace ns_init_sPronounMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounMale; registers the game setting and its exit handler.
int RegisterSPronounMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounMale);
}
}   // namespace ns_init_sPronounMale

// @f4 0x1429d6cd0  shared/tesforms/character/TESNPC.cpp:5422
namespace ns_init_sPronounObjFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounObjFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounObjFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounObjFemale; registers the game setting and its exit handler.
int RegisterSPronounObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounObjFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounObjFemale);
}
}   // namespace ns_init_sPronounObjFemale

// @f4 0x1429d6d30  shared/tesforms/character/TESNPC.cpp:5421
namespace ns_init_sPronounObjMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounObjMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounObjMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounObjMale; registers the game setting and its exit handler.
int RegisterSPronounObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounObjMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounObjMale);
}
}   // namespace ns_init_sPronounObjMale

// @f4 0x1429d6d90  shared/tesforms/character/TESNPC.cpp:5426
namespace ns_init_sPronounPosFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounPosFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounPosFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounPosFemale; registers the game setting and its exit handler.
int RegisterSPronounPosFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounPosFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounPosFemale);
}
}   // namespace ns_init_sPronounPosFemale

// @f4 0x1429d6df0  shared/tesforms/character/TESNPC.cpp:5425
namespace ns_init_sPronounPosMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounPosMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounPosMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounPosMale; registers the game setting and its exit handler.
int RegisterSPronounPosMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounPosMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounPosMale);
}
}   // namespace ns_init_sPronounPosMale

// @f4 0x1429d6e50  shared/tesforms/character/TESNPC.cpp:5430
namespace ns_init_sPronounPosObjFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounPosObjFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounPosObjFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounPosObjFemale; registers the game setting and its exit handler.
int RegisterSPronounPosObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounPosObjFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounPosObjFemale);
}
}   // namespace ns_init_sPronounPosObjFemale

// @f4 0x1429d6eb0  shared/tesforms/character/TESNPC.cpp:5429
namespace ns_init_sPronounPosObjMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounPosObjMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounPosObjMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounPosObjMale; registers the game setting and its exit handler.
int RegisterSPronounPosObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounPosObjMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounPosObjMale);
}
}   // namespace ns_init_sPronounPosObjMale

// @f4 0x1429d6f10  shared/tesforms/character/TESNPC.cpp:5434
namespace ns_init_sPronounRefFemale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounRefFemale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounRefFemale();
int atexit_atonexit(void (*callback)());

// src: string sPronounRefFemale; registers the game setting and its exit handler.
int RegisterSPronounRefFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounRefFemale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounRefFemale);
}
}   // namespace ns_init_sPronounRefFemale

// @f4 0x1429d6f70  shared/tesforms/character/TESNPC.cpp:5433
namespace ns_init_sPronounRefMale {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Add(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sPronounRefMale[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sPronounRefMale();
int atexit_atonexit(void (*callback)());

// src: string sPronounRefMale; registers the game setting and its exit handler.
int RegisterSPronounRefMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(sPronounRefMale);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sPronounRefMale);
}
}   // namespace ns_init_sPronounRefMale

// @f4 0x1429d6fd0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESNPC {
extern float fBS2HkScaleSC_TESNPC;
extern float vBS2HkScaleSC_TESNPC;
extern float vBS2HkScaleSC_m128_f32_1_TESNPC;
extern float vBS2HkScaleSC_m128_f32_2_TESNPC;

void init_bhkConvert_vBS2HkScaleSC_TESNPC()
{
	vBS2HkScaleSC_TESNPC = fBS2HkScaleSC_TESNPC;
	vBS2HkScaleSC_m128_f32_1_TESNPC = fBS2HkScaleSC_TESNPC;
	vBS2HkScaleSC_m128_f32_2_TESNPC = fBS2HkScaleSC_TESNPC;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESNPC

// @f4 0x1429d7000  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESNPC {
extern float fHk2BSScaleSC_TESNPC;
extern float vHk2BSScaleSC_TESNPC;
extern float vHk2BSScaleSC_m128_f32_1_TESNPC;
extern float vHk2BSScaleSC_m128_f32_2_TESNPC;

void init_bhkConvert_vHk2BSScaleSC_TESNPC()
{
	vHk2BSScaleSC_TESNPC = fHk2BSScaleSC_TESNPC;
	vHk2BSScaleSC_m128_f32_1_TESNPC = fHk2BSScaleSC_TESNPC;
	vHk2BSScaleSC_m128_f32_2_TESNPC = fHk2BSScaleSC_TESNPC;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESNPC

// @f4 0x142b6e450
namespace ns_atexit_TESNPC_AlternateHeadPartListMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESNPC_AlternateHeadPartListMap_at_8;
void BSTScatterTableBase_dtor_TESNPC_BGSHeadPart(void *object);

void atexit_TESNPC_AlternateHeadPartListMap() { BSTScatterTableBase_dtor_TESNPC_BGSHeadPart(&TESNPC_AlternateHeadPartListMap_at_8); }
}   // namespace ns_atexit_TESNPC_AlternateHeadPartListMap

// @f4 0x142b6e460
namespace ns_atexit_TESNPC_CharGenPresetFaceList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESNPC_CharGenPresetFaceList;
void BSSimpleList_TESNPC_dtor(void *object);

void atexit_TESNPC_CharGenPresetFaceList() { BSSimpleList_TESNPC_dtor(&TESNPC_CharGenPresetFaceList); }
}   // namespace ns_atexit_TESNPC_CharGenPresetFaceList

// @f4 0x142b6e470
struct RefStub
{
    virtual void v0();
    virtual void Release();
    long count;
};

struct EntryStub
{
    RefStub *ref;
    void *unk8;
};

extern "C" EntryStub BSTSingletonSDMBase_pinstanceS_Pathing[1];

// src: reasoned name - walks the global entry table backwards and releases every reference-counted pointer.
void ReleaseGlobalEntries()
{
    int i = 0x1fffff;
    EntryStub *e = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        EntryStub *cur = e - 1;
        RefStub *p = cur->ref;
        e = cur;
        if (p != 0) {
            long prev = _InterlockedExchangeAdd(&p->count, -1);
            if (((prev - 1) & 0x3ff) == 0)
                p->Release();
        }
    }
}

// @f4 0x142b6e4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESNPC

// @f4 0x142b6e4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESNPC

// @f4 0x142b6e4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESNPC

// @f4 0x142b6e500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESNPC

// @f4 0x142b6e510
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESNPC

// @f4 0x142b6e520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TESNPC

// @f4 0x142b6e530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESNPC

// @f4 0x142b6e540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESNPC

// @f4 0x142b6e550
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESNPC()
{
}

// @f4 0x142b6e560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESNPC

// @f4 0x142b6e570
namespace ns_atexit_TESNPC_fNPCGeneticVariation {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fNPCGeneticVariation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESNPC_fNPCGeneticVariation;

void SettingDestructor_fNPCGeneticVariation()
{
    TESNPC_fNPCGeneticVariation = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESNPC_fNPCGeneticVariation);

    Setting_dtor(&TESNPC_fNPCGeneticVariation);
}
}   // namespace ns_atexit_TESNPC_fNPCGeneticVariation

// @f4 0x142b6e5b0
namespace ns_atexit_AltActivateTextMap_TESNPC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AltActivateTextMap_at_8_TESNPC;
void BSTScatterTableBase_dtor_uint_BGSLocalizedString(void *object);

void atexit_AltActivateTextMap_TESNPC() { BSTScatterTableBase_dtor_uint_BGSLocalizedString(&AltActivateTextMap_at_8_TESNPC); }
}   // namespace ns_atexit_AltActivateTextMap_TESNPC

// @f4 0x142b6e5c0
namespace ns_atexit_DefaultRace {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultRace;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultRace() { BGSDefaultObject_dtor(&DefaultRace); }
}   // namespace ns_atexit_DefaultRace

// @f4 0x142b6e5d0
namespace ns_atexit_FacialBoneMorphIntensityMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FacialBoneMorphIntensityMap_at_8;
void BSTScatterTableBase_dtor_TESNPC_float(void *object);

void atexit_FacialBoneMorphIntensityMap() { BSTScatterTableBase_dtor_TESNPC_float(&FacialBoneMorphIntensityMap_at_8); }
}   // namespace ns_atexit_FacialBoneMorphIntensityMap

// @f4 0x142b6e5e0
namespace ns_atexit_FemaleKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FemaleKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_FemaleKeyword() { BGSDefaultObject_dtor(&FemaleKeyword); }
}   // namespace ns_atexit_FemaleKeyword

// @f4 0x142b6e5f0
namespace ns_atexit_GenderSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenderSubTag;
void BSFixedString_dtor(void *object);

void atexit_GenderSubTag() { BSFixedString_dtor(&GenderSubTag); }
}   // namespace ns_atexit_GenderSubTag

// @f4 0x142b6e600
namespace ns_atexit_MorphRegionMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MorphRegionMap_at_8;
void BSTScatterTableBase_dtor_BODY_MORPH_REGION(void *object);

void atexit_MorphRegionMap() { BSTScatterTableBase_dtor_BODY_MORPH_REGION(&MorphRegionMap_at_8); }
}   // namespace ns_atexit_MorphRegionMap

// @f4 0x142b6e610
namespace ns_atexit_NoWorkbenchRename_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoWorkbenchRename_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_NoWorkbenchRename_DO() { BGSDefaultObject_dtor(&NoWorkbenchRename_DO); }
}   // namespace ns_atexit_NoWorkbenchRename_DO

// @f4 0x142b6e620
namespace ns_atexit_PlayerChildKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerChildKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerChildKeyword() { BGSDefaultObject_dtor(&PlayerChildKeyword); }
}   // namespace ns_atexit_PlayerChildKeyword

// @f4 0x142b6e630
namespace ns_atexit_PlayerSpouseFemale {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSpouseFemale;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerSpouseFemale() { BGSDefaultObject_dtor(&PlayerSpouseFemale); }
}   // namespace ns_atexit_PlayerSpouseFemale

// @f4 0x142b6e640
namespace ns_atexit_PlayerSpouseMale {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSpouseMale;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerSpouseMale() { BGSDefaultObject_dtor(&PlayerSpouseMale); }
}   // namespace ns_atexit_PlayerSpouseMale

// @f4 0x142b6e650
namespace ns_atexit_PronounIntSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounIntSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounIntSubTag() { BSFixedString_dtor(&PronounIntSubTag); }
}   // namespace ns_atexit_PronounIntSubTag

// @f4 0x142b6e660
namespace ns_atexit_PronounObjSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounObjSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounObjSubTag() { BSFixedString_dtor(&PronounObjSubTag); }
}   // namespace ns_atexit_PronounObjSubTag

// @f4 0x142b6e670
namespace ns_atexit_PronounPosObjSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounPosObjSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounPosObjSubTag() { BSFixedString_dtor(&PronounPosObjSubTag); }
}   // namespace ns_atexit_PronounPosObjSubTag

// @f4 0x142b6e680
namespace ns_atexit_PronounPosSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounPosSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounPosSubTag() { BSFixedString_dtor(&PronounPosSubTag); }
}   // namespace ns_atexit_PronounPosSubTag

// @f4 0x142b6e690
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounRefSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounRefSubTag() { BSFixedString_dtor(&PronounRefSubTag); }

// @f4 0x142b6e6a0
namespace ns_atexit_PronounSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PronounSubTag;
void BSFixedString_dtor(void *object);

void atexit_PronounSubTag() { BSFixedString_dtor(&PronounSubTag); }
}   // namespace ns_atexit_PronounSubTag

// @f4 0x142b6e6b0
namespace ns_atexit_RaceSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RaceSubTag;
void BSFixedString_dtor(void *object);

void atexit_RaceSubTag() { BSFixedString_dtor(&RaceSubTag); }
}   // namespace ns_atexit_RaceSubTag

// @f4 0x142b6e6c0
namespace ns_atexit_RemoveBeforeFastTravel_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RemoveBeforeFastTravel_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_RemoveBeforeFastTravel_DO() { BGSDefaultObject_dtor(&RemoveBeforeFastTravel_DO); }
}   // namespace ns_atexit_RemoveBeforeFastTravel_DO

// @f4 0x142b6e6d0
namespace ns_atexit_ScaleCustomCharController_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScaleCustomCharController_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ScaleCustomCharController_DO() { BGSDefaultObject_dtor(&ScaleCustomCharController_DO); }
}   // namespace ns_atexit_ScaleCustomCharController_DO

// @f4 0x142b6e6e0
namespace ns_atexit_ShortNameSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShortNameSubTag;
void BSFixedString_dtor(void *object);

void atexit_ShortNameSubTag() { BSFixedString_dtor(&ShortNameSubTag); }
}   // namespace ns_atexit_ShortNameSubTag

// @f4 0x142b6e6f0
namespace ns_atexit_UniqueActorMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UniqueActorMap_at_8;
void BSTScatterTableBase_dtor_TESNPC_Actor(void *object);

void atexit_UniqueActorMap() { BSTScatterTableBase_dtor_TESNPC_Actor(&UniqueActorMap_at_8); }
}   // namespace ns_atexit_UniqueActorMap

// @f4 0x142b6e780
namespace ns_atexit_cneckBoneName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cneckBoneName;
void BSFixedString_dtor(void *object);

void atexit_cneckBoneName() { BSFixedString_dtor(&cneckBoneName); }
}   // namespace ns_atexit_cneckBoneName

// @f4 0x142b6eac0
namespace ns_atexit_sGenderFemale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sGenderFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sGenderFemale;

void SettingDestructor_sGenderFemale()
{
    sGenderFemale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sGenderFemale);

    Setting_dtor(&sGenderFemale);
}
}   // namespace ns_atexit_sGenderFemale

// @f4 0x142b6eb00
namespace ns_atexit_sGenderMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sGenderMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sGenderMale;

void SettingDestructor_sGenderMale()
{
    sGenderMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sGenderMale);

    Setting_dtor(&sGenderMale);
}
}   // namespace ns_atexit_sGenderMale

// @f4 0x142b6eb40
namespace ns_atexit_sPronounFemale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounFemale;

void SettingDestructor_sPronounFemale()
{
    sPronounFemale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounFemale);

    Setting_dtor(&sPronounFemale);
}
}   // namespace ns_atexit_sPronounFemale

// @f4 0x142b6eb80
namespace ns_atexit_sPronounIntFemale {
struct GameSetting
{
    const void* dispatch;
    uint64_t uValue;
    const char* pKey;
};

struct SettingRegistry
{
    virtual void Reset();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting sPronounIntFemale;
extern SettingRegistry* SettingT_GameSettingCollection_pCollection;
extern const void* SettingT_GameSettingCollection_vftable[];

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_sPronounIntFemale()
{
    sPronounIntFemale.dispatch = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounIntFemale);
    return Setting_dtor(&sPronounIntFemale);
}
}   // namespace ns_atexit_sPronounIntFemale

// @f4 0x142b6ebc0
namespace ns_atexit_sPronounIntMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounIntMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounIntMale;

void SettingDestructor_sPronounIntMale()
{
    sPronounIntMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounIntMale);

    Setting_dtor(&sPronounIntMale);
}
}   // namespace ns_atexit_sPronounIntMale

// @f4 0x142b6ec00
namespace ns_atexit_sPronounMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounMale;

void SettingDestructor_sPronounMale()
{
    sPronounMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounMale);

    Setting_dtor(&sPronounMale);
}
}   // namespace ns_atexit_sPronounMale

// @f4 0x142b6ec40
namespace ns_atexit_sPronounObjFemale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounObjFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounObjFemale;

void SettingDestructor_sPronounObjFemale()
{
    sPronounObjFemale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounObjFemale);

    Setting_dtor(&sPronounObjFemale);
}
}   // namespace ns_atexit_sPronounObjFemale

// @f4 0x142b6ec80
namespace ns_atexit_sPronounObjMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounObjMale;

void SettingDestructor_sPronounObjMale()
{
    sPronounObjMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounObjMale);

    Setting_dtor(&sPronounObjMale);
}
}   // namespace ns_atexit_sPronounObjMale

// @f4 0x142b6ecc0
namespace ns_atexit_sPronounPosFemale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounPosFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounPosFemale;

void SettingDestructor_sPronounPosFemale()
{
    sPronounPosFemale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounPosFemale);

    Setting_dtor(&sPronounPosFemale);
}
}   // namespace ns_atexit_sPronounPosFemale

// @f4 0x142b6ed00
namespace ns_atexit_sPronounPosMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounPosMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounPosMale;

void SettingDestructor_sPronounPosMale()
{
    sPronounPosMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounPosMale);

    Setting_dtor(&sPronounPosMale);
}
}   // namespace ns_atexit_sPronounPosMale

// @f4 0x142b6ed40
namespace ns_atexit_sPronounPosObjFemale {

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_GameSettingCollection_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> sPronounPosObjFemale;

// At-exit destructor of a game setting.
void atexit_sPronounPosObjFemale()
{
    sPronounPosObjFemale.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace ns_atexit_sPronounPosObjFemale

// @f4 0x142b6ed80
namespace ns_atexit_sPronounPosObjMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounPosObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounPosObjMale;

void SettingDestructor_sPronounPosObjMale()
{
    sPronounPosObjMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounPosObjMale);

    Setting_dtor(&sPronounPosObjMale);
}
}   // namespace ns_atexit_sPronounPosObjMale

// @f4 0x142b6edc0
namespace ns_atexit_sPronounRefFemale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounRefFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounRefFemale;

void SettingDestructor_sPronounRefFemale()
{
    sPronounRefFemale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounRefFemale);

    Setting_dtor(&sPronounRefFemale);
}
}   // namespace ns_atexit_sPronounRefFemale

// @f4 0x142b6ee00
namespace ns_atexit_sPronounRefMale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPronounRefMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sPronounRefMale;

void SettingDestructor_sPronounRefMale()
{
    sPronounRefMale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sPronounRefMale);

    Setting_dtor(&sPronounRefMale);
}
}   // namespace ns_atexit_sPronounRefMale
