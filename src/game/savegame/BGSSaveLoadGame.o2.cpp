// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <atomic>
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x140ce21d0
namespace ns_GatherChangedFormsFunctor_ctor {
// GatherChangedFormsFunctor_ctor: sets up an empty scrap array of pointer-sized entries and reserves room for
// a_capacity of them. Returns the array.

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, uint32_t a_capacity,
                   uint32_t a_valueSize);

struct ScrapPointerArray
{
    ScrapPointerArray* GatherChangedFormsFunctor_ctor(uint32_t a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapPointerArray* ScrapPointerArray::GatherChangedFormsFunctor_ctor(uint32_t a_capacity)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, &functor, a_capacity, sizeof(void*));
    return this;
}
}   // namespace ns_GatherChangedFormsFunctor_ctor

// @f4 0x140ce2240
namespace ns_GatherSaveFormsFunctor_ctor {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* GatherSaveFormsFunctor_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_GatherSaveFormsFunctor_ctor

// @f4 0x140ce22f0
namespace ns_SaveForm_ctor {
class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void* AsReference();
    char pad08[0x1a - 0x08];
    unsigned char formType;                 // 0x1a
};

struct BGSFormChanges {
    unsigned int iChangeFlags;
    unsigned int pad04;
    void* UnloadedFormBuffer;               // 0x08
};

namespace {
struct SaveForm {
    SaveForm(unsigned int aiFormID, const BGSFormChanges& arChanges);

    unsigned int uiType;                    // 0x00
    unsigned int uiFormID;                  // 0x04
};

// src: PC_PDB_2019 0x140ce22f0
SaveForm::SaveForm(unsigned int aiFormID, const BGSFormChanges& arChanges)
{
    uiFormID = aiFormID;
    if (!arChanges.UnloadedFormBuffer) {
        TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
        if (pForm) {
            unsigned int type = pForm->formType;
            uiType = type + (pForm->AsReference() ? 0x9f : 0);
            return;
        }
    }
    uiType = 0xFFFFFFFF;
}
}
}   // namespace ns_SaveForm_ctor

// @f4 0x140ce2350
namespace ns_SaveGameFormInfo_ctor {

struct SaveGameFormInfo_ctor_Struct {
    uint8_t unk00[0x64];
};

extern "C" void* SaveGameFormInfo_ctor(SaveGameFormInfo_ctor_Struct* self)
{
    memset(self, 0, 0x64);
    return self;
}
}   // namespace ns_SaveGameFormInfo_ctor

// @f4 0x140ce2370
namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_unsigned_int_unsigned_int_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_unsigned_int_unsigned_int_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_dtor

// @f4 0x140ce23a0
namespace ns_BSScrapArray_SaveForm_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_SaveForm_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_SaveForm_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_SaveForm_dtor

// @f4 0x140ce23d0
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_dtor {
struct BGSLoadFormData;  // BGSLoadFormData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator>
struct BGSLoadFormDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLoadFormDataPtrArray::BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_dtor

// @f4 0x140ce2410
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140ce2440
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_SaveForm_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_SaveForm_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_dtor

// @f4 0x140ce2490
namespace ns_BSTBTreePolicy_dtor_BGSSaveLoadGame {
struct Node {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSSaveLoadGame(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSSaveLoadGame();
};

void Tree::BSTBTreePolicy_dtor_BGSSaveLoadGame() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSSaveLoadGame(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSSaveLoadGame(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 4;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSSaveLoadGame

// @f4 0x140ce25a0
namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadGame {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_BGSSaveLoadGame(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadGame

// @f4 0x140ce2690
namespace ns_BGSSaveLoadUtilities_ScrapBuffer_4096_dtor {
void MemoryManager_UpdateInitState(char*, uint32_t*);
char* MemoryManager_GetThreadScrapHeap(char*);
void ScrapHeap_Deallocate(char*, char*);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadUtilities_ScrapBuffer_4096_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1000));
    if (value1 != arg0) {
        uint32_t value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        char* result4 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x1000));
        ScrapHeap_Deallocate(result4, value5);
    }
}
}   // namespace ns_BGSSaveLoadUtilities_ScrapBuffer_4096_dtor

// @f4 0x140ce2720
namespace ns_GatherChangedFormsFunctor_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void GatherChangedFormsFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::GatherChangedFormsFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GatherChangedFormsFunctor_dtor

// @f4 0x140ce2750
namespace ns_GatherSaveFormsFunctor_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void GatherSaveFormsFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::GatherSaveFormsFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GatherSaveFormsFunctor_dtor

// @f4 0x140ce28b0
namespace ns_GatherChangedFormsFunctor_operator_call {
// addr: 0x140ce28b0
// src: public PC_PDB_2019 0x140ce28b0

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSUnloadedFormBuffer
{
public:
    void* unk00;  // 0x00
};

class BGSFormChanges
{
public:
    uint32_t iChangeFlags;                                // 0x00
    uint32_t unk04;                                       // 0x04
    BGSUnloadedFormBuffer UnloadedFormBuffer;   // 0x08
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;   // 0x00
    T2 second;  // 0x04
};

class BSScrapArrayAllocator;

typedef BSTTuple<unsigned int, unsigned int> FormTuple;

unsigned int BGSUnloadedFormBuffer_QBufferOffset(const BGSUnloadedFormBuffer* apBuffer);

template <class T>
class BSScrapArray_140ce28b0
{
public:
    BSScrapArrayAllocator* allocator;  // 0x00
    void* data;                        // 0x08
    uint32_t capacity;                 // 0x10
    uint32_t unk14;                    // 0x14
    BSTArrayBase base;                 // 0x18
};

struct GatherChangedFormsFunctor
{
    BSScrapArray_140ce28b0<FormTuple> FormArray;  // 0x00

    BSContainer::ForEachResult GatherChangedFormsFunctor_operator_call(unsigned int auiFormID, const BGSFormChanges& arChanges);
};

BSContainer::ForEachResult GatherChangedFormsFunctor::GatherChangedFormsFunctor_operator_call(unsigned int auiFormID, const BGSFormChanges& arChanges)
{
    unsigned int uiFlags = BGSUnloadedFormBuffer_QBufferOffset(&arChanges.UnloadedFormBuffer);
    BSScrapArray_140ce28b0<FormTuple>* arr = &FormArray;
    uint32_t cap = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, cap, 8);
    if (index != 0xffffffff) {
        FormTuple* slot = &static_cast<FormTuple*>(arr->data)[index];
        if (slot != NULL) {
            slot->first = auiFormID; slot->second = uiFlags;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_GatherChangedFormsFunctor_operator_call

// @f4 0x140ce2940
namespace ns_GatherSaveFormsFunctor_operator_call {
void BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges(char*, char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GatherSaveFormsFunctor_operator_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        uint32_t f0;
        uint32_t unused4;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
    out1.f0 = value1;
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x8));
    out1.f8 = value2;
    BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges(arg0, arg1, &out1);
    return 1;
}
}   // namespace ns_GatherSaveFormsFunctor_operator_call

// @f4 0x140ce2970
namespace ns_BGSSaveLoadGameUtil_InitPackageLocationsFunctor_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void BGSSaveLoadChangesMap_GetChangeFlags(void* self, uint32_t* out, uint32_t a);
extern "C" int BGSSaveLoadInitialData_GetInitialDataType_TESForm_BGSChangeFlags(void* self, uint32_t a);
extern "C" void Actor_InitPackageLocations_bool(void* self, bool flag);
extern "C" void* pSaveLoadGame_2;

struct Cls {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x2e8];
    void* unk300;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int BGSSaveLoadGameUtil_InitPackageLocationsFunctor_operator_call(void* self, void* unused, void* handle)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        Cls* obj = reinterpret_cast<Cls*>(ptr);
        if (obj->unk300 != nullptr) {
            void* global = pSaveLoadGame_2;
            uint32_t val;
            BGSSaveLoadChangesMap_GetChangeFlags(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x350), &val, obj->unk14);
            if (BGSSaveLoadInitialData_GetInitialDataType_TESForm_BGSChangeFlags(obj, val) == 0) {
                Actor_InitPackageLocations_bool(obj, true);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_BGSSaveLoadGameUtil_InitPackageLocationsFunctor_operator_call

// @f4 0x140ce2a00
namespace ns_LoadReconstructedFormFunctor_operator_call {
struct Target
{
    virtual void v0();
};

struct Handler
{
    void* a;
    void* b;
};

void TESObjectCELL_AddReference_TESObjectREFR_bool(void* a, void* b, int c);
void BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(void* a, void* b, void* c);
extern void* pSaveLoadGame_2;

struct Obj
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void* GetThing();
};

struct Arg
{
    Obj* obj;
};

int LoadReconstructedFormFunctor_operator_call(Handler* self, Arg* arg)
{
    if (self->a)
    {
        if (arg->obj->GetThing())
            TESObjectCELL_AddReference_TESObjectREFR_bool(self->a, arg->obj, 0);
    }
    BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(pSaveLoadGame_2, arg->obj, self->b);
    return 1;
}
}   // namespace ns_LoadReconstructedFormFunctor_operator_call

// @f4 0x140ce2a80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadGame {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadGame(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadGame

// @f4 0x140ce2ad0
namespace ns_BGSSaveLoadChangesMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadChangesMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadChangesMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadChangesMap_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSSaveLoadChangesMap_scalar_deleting_dtor

// @f4 0x140ce2b30
namespace ns_BGSSaveLoadGame_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadGame_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadGame_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadGame_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSSaveLoadGame_scalar_deleting_dtor

// @f4 0x140ce2b90
namespace ns_ExpiredCellMapEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExpiredCellMapEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_ExpiredCellMapEntry_scalar_deleting_dtor

// @f4 0x140ce2be0
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame

// @f4 0x140ce2c40
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame_2 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Add_BGSSaveLoadGame_2

// @f4 0x140ce2de0
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_AddUninitialized {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140ce2e20
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_SaveForm;  // `anonymous_namespace'::SaveForm
class ScrapHeap;

// BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>
struct Anonymous_namespace_SaveFormArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_SaveFormArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140ce2e60
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame {
struct Output
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct SourceRecord
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    SourceRecord unknown000[4];
    uint64_t unknown040[4];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame(Output* output, SourceTable* source, uint32_t index)
{
    memcpy_s(output, 16, &source->unknown000[index], 16);
    output->unknown010 = source->unknown040[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame

// @f4 0x140ce2eb0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadGame {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadGame(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadGame

// @f4 0x140ce2fd0
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Clear {
struct BGSLoadFormData;  // BGSLoadFormData

// BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator>
struct BGSLoadFormDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLoadFormDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_Clear
