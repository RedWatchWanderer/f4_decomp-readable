// Functions of shared/pathfinding/navmesh/NavMesh_LoadSave in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <utility>
#include <cstdint>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140749cb0
namespace ns_NavMesh_Save {
// src: RTTI .?AVNavMesh@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class NavMesh {
public:
    virtual void Save();  // vtable slot 74
    virtual bool NavMesh_SavesBefore_FORM();  // vtable slot 75
    virtual bool NavMesh_SavesBefore_TESForm();  // vtable slot 76
    virtual bool NavMesh_ProcessBeforeSave();  // vtable slot 77
};

// Does nothing in this class.
void NavMesh::Save()
{
}
}   // namespace ns_NavMesh_Save

// @f4 0x140749cc0
namespace ns_NavMesh_SetDelete {
extern "C" void* TESForm_GetFile(void* self, int a);
extern "C" uint8_t TESFile_GetMaster(const uint8_t* p);
extern "C" void TESForm_SetDelete(void* self, uint32_t a);
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);
extern "C" void NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_DeleteNavMeshInfo(void* self, uint32_t a);
extern "C" void* tes_2;

struct Cls {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint32_t unk14;
    uint8_t unk18[0x10];
};

extern "C" void NavMesh_SetDelete(Cls* self, uint8_t flag)
{
    uint32_t bit = (self->flags >> 5) & 1;
    if (flag != (uint8_t)bit) {
        uint8_t sil = 1;
        void* file = TESForm_GetFile(self, 0);
        if (flag != 0) {
            if (file == nullptr || TESFile_GetMaster(static_cast<const uint8_t*>(file)) == 0) {
                sil = 0;
            }
        }
        TESForm_SetDelete(self, flag);
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x29])(self, sil);
    }
    if (flag != 0) {
        void* p = BSNavmesh_QNavmeshInfo(&self->unk18[0x10]);
        NavMesh_FixPortalsFromNavMeshDeletion_NavMeshInfo(p);
        uint32_t v = self->unk14;
        void* q = TES_GetNavMeshInfoMap(tes_2);
        NavMeshInfoMap_DeleteNavMeshInfo(q, v);
    }
}
}   // namespace ns_NavMesh_SetDelete

// @f4 0x140749d70
namespace ns_NavMesh_SetAltered {
// The object that carries the behaviour.  src: reasoned name
struct Actor {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Do(bool enable);  // slot 0x148
};

// The owner whose flags word lives at +0x10.  src: reasoned name
struct ActorOwner {
    char pad00[0x10];
    uint32_t flags;  // +0x10
};

// Sets the owner's active bit.  src: reasoned name
extern "C" void TESForm_SetAltered(ActorOwner* self, bool active);

// Returns the owner's actor, or NULL.  src: reasoned name
extern "C" Actor* NavMesh_GetParentCell(ActorOwner* self);

// Applies the active state to the owner's actor.  src: reasoned name
void NavMesh_SetAltered(ActorOwner* self, bool active)
{
    TESForm_SetAltered(self, active);

    uint32_t flags = self->flags;
    uint8_t high = (uint8_t)(flags >> 14);
    if ((high & 1) != 0)
        return;

    if (!active)
        return;

    if (NavMesh_GetParentCell(self) != NULL)
        NavMesh_GetParentCell(self)->Do(true);
}
}   // namespace ns_NavMesh_SetAltered

// @f4 0x140749dd0
namespace ns_NavMesh_SavesBefore_TESForm {
class NavMesh;

bool NavMesh_SavesBefore_TESForm(const NavMesh*)
{
    return false;
}
}   // namespace ns_NavMesh_SavesBefore_TESForm

// @f4 0x140749de0
namespace ns_NavMesh_SavesBefore_FORM {
class NavMesh;

bool NavMesh_SavesBefore_FORM(const NavMesh*)
{
    return false;
}
}   // namespace ns_NavMesh_SavesBefore_FORM

// @f4 0x140749ea0
namespace ns_NavMesh_CreateGroupData {
struct Context;

struct Info
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Result
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Input
{
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
};

extern Info* NavMesh_GetParentCell(Context* context);
extern uint32_t TESObjectCELL_GetGroupSubBlockKey(Info* info);
extern uint32_t formEnumString_2_iFormString;

void NavMesh_CreateGroupData(Context* context, Result* result, Input* input)
{
    if (!result)
        return;
    result->unk00 = 0;
    if (!input)
        return;

    Info* first = NavMesh_GetParentCell(context);
    Info* second = NavMesh_GetParentCell(context);
    uint32_t type = input->unk0c;
    uint32_t wanted = second->unk14;

    switch (type)
    {
    case 3:
    case 5:
        if (input->unk08 == TESObjectCELL_GetGroupSubBlockKey(first))
        {
            result->unk00 = formEnumString_2_iFormString;
            result->unk0c = 6;
            result->unk10 = 0;
            result->unk08 = wanted;
            result->unk04 = 0;
        }
        break;
    case 6:
        if (input->unk08 == wanted)
        {
            result->unk00 = formEnumString_2_iFormString;
            result->unk0c = 9;
            result->unk08 = NavMesh_GetParentCell(context)->unk14;
            result->unk10 = 0;
            result->unk04 = 0;
        }
        break;
    }
}
}   // namespace ns_NavMesh_CreateGroupData

// @f4 0x140749f70
namespace ns_NavMesh_ProcessBeforeSave {
class NavMesh;

bool NavMesh_ProcessBeforeSave(const NavMesh*)
{
    return false;
}
}   // namespace ns_NavMesh_ProcessBeforeSave

// @f4 0x14074a340
namespace ns_NavMesh_GetFormDetailedString {
extern "C" void* NavMesh_GetParentCell(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" const char str_NavMesh_08X_with_u_Triangles_in_Cell_s[];

struct Cls {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x48];
    uint32_t unk60;
};

extern "C" int NavMesh_GetFormDetailedString(Cls* self, char* buffer, uint32_t size)
{
    char text[0x200];
    void* obj = NavMesh_GetParentCell(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, uint32_t)>(vtbl[0x1a])(obj, text, 0x200);
    } else {
        text[0] = 0;
    }
    return BSsprintf_char_uint64(buffer, size, str_NavMesh_08X_with_u_Triangles_in_Cell_s,
                         self->unk14, self->unk60, text);
}
}   // namespace ns_NavMesh_GetFormDetailedString

// @f4 0x14074a3d0
namespace ns_NavMesh_FinishLoadGame {
void TESForm_FinishLoadGame();

void NavMesh_FinishLoadGame(void)
{
    TESForm_FinishLoadGame();
    return;
}
}   // namespace ns_NavMesh_FinishLoadGame

// @f4 0x14074a3e0
namespace ns_NavMesh_ForceSetFormID {
struct Factory
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void* Create(uint32_t id); // slot 2
};

extern Factory* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

struct Object;
void TESForm_SetFormID(Object* object, uint32_t id, void* extra);

struct Object
{
    void NavMesh_ForceSetFormID(uint32_t id);

    uint8_t unk000[0x210];
    void*   created; // 0x210
};

void Object::NavMesh_ForceSetFormID(uint32_t id)
{
    TESForm_SetFormID(this, id, NULL);
    if (id)
    {
        created = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Create(id);
    }
}
}   // namespace ns_NavMesh_ForceSetFormID

// @f4 0x14074a7b0
namespace ns_NavMesh_LoadSave_lambda_fef6a1d2_operator_call {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int NavMesh_LoadSave_lambda_fef6a1d2_operator_call(Alloc* self, void* unused, Alloc* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_NavMesh_LoadSave_lambda_fef6a1d2_operator_call

// @f4 0x14074a830
namespace ns_NavMesh_LoadSave_lambda_fef6a1d2_helper_func_cdecl {
// NavMesh_LoadSave_lambda_fef6a1d2_helper_func_cdecl: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int NavMesh_LoadSave_lambda_fef6a1d2_helper_func_cdecl(void* context, HeapArray* array)
{
    delete array;
    return 1;
}
}   // namespace ns_NavMesh_LoadSave_lambda_fef6a1d2_helper_func_cdecl

// @f4 0x14074a8d0
namespace ns_NavMesh_LoadSave_lambda_faefe99d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMesh_LoadSave_lambda_faefe99d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_NavMesh_LoadSave_lambda_faefe99d_operator_call

// @f4 0x14074a950
namespace ns_NavMesh_LoadSave_lambda_5d3ea0cc_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMesh_LoadSave_lambda_5d3ea0cc_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_NavMesh_LoadSave_lambda_5d3ea0cc_operator_call

// @f4 0x14074aa20
namespace ns_NavMesh_LoadSave_lambda_9c339363_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMesh_LoadSave_lambda_9c339363_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_NavMesh_LoadSave_lambda_9c339363_operator_call

// @f4 0x14074aa70
namespace ns_NavMesh_LoadSave_lambda_9c339363_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMesh_LoadSave_lambda_9c339363_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_NavMesh_LoadSave_lambda_9c339363_helper_func_cdecl

// @f4 0x14074aaf0
namespace ns_NavMesh_LoadSave_lambda_256f71bc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMesh_LoadSave_lambda_256f71bc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_NavMesh_LoadSave_lambda_256f71bc_operator_call

// @f4 0x14074ab10
namespace ns_NavMesh_LoadSave_lambda_256f71bc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMesh_LoadSave_lambda_256f71bc_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_NavMesh_LoadSave_lambda_256f71bc_helper_func_cdecl

// @f4 0x14074ab60
namespace ns_AddUnique_unsigned_short_BSScrapArrayAllocator {
// The scrap-heap block of a BSTArray: the scrap heap, then the data and its capacity.
class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

	uint32_t Find(const T& arValue)
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
		{
			if ((*this)[i] == arValue)
				uiIndex = i;
		}
		return uiIndex;
	}

	uint32_t Add(const T& arValue)
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		const uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
		if (uiIndex != (uint32_t)-1)
			new (&(*this)[uiIndex]) T(arValue);
		return uiIndex;
	}
};

// src: PC_PDB_2019 0x14074ab60
template <class T, class Allocator> unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue)
{
	unsigned int uiIndex = arArray.Find(arValue);
	if (uiIndex == (unsigned int)-1)
		uiIndex = arArray.Add(arValue);
	return uiIndex;
}

template unsigned int AddUnique<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                                                       const unsigned short& arValue);
}   // namespace ns_AddUnique_unsigned_short_BSScrapArrayAllocator

// @f4 0x14074ac10
namespace ns_ArrayPartitionRecursive_ushort {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    unsigned char* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned char* QBuffer() const { return this->pBuffer; }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(this->pBuffer)[index]; }
};
template<class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& value, const T& pivot) const;
};

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x14074ac10
unsigned ArrayPartitionRecursive(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<unsigned short>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(unsigned short);
    const unsigned short& pivot = *reinterpret_cast<unsigned short*>(arArray.QBuffer() + firstOffset);
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arArray[last] > pivot)
            --last;
        while (left < last && arArray[left] <= pivot)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    unsigned char* storage = arArray.QBuffer();
    unsigned short& first = *reinterpret_cast<unsigned short*>(storage + firstOffset);
    unsigned short& end = reinterpret_cast<unsigned short*>(storage)[last];
    std::swap(first, end);
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_ushort

// @f4 0x14074ace0
namespace ns_ArrayQuickSortRecursive_ushort {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_ushort(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_ushort(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_ushort(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_ushort(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_ushort

// @f4 0x14074ad70
namespace ns_Find_ushort_BSScrapArrayAllocator {
struct SearchObject
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchKey
{
    uint16_t value;
};

int Find_ushort_BSScrapArrayAllocator(SearchObject* object, SearchKey* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace ns_Find_ushort_BSScrapArrayAllocator

// @f4 0x14074adc0
namespace ns_Find_unsigned_short_BSScrapArrayAllocator_unsigned_short {
uint32_t Find_unsigned_short_BSScrapArrayAllocator_unsigned_short(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_unsigned_short_BSScrapArrayAllocator_unsigned_short

// @f4 0x14074ae20
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2 {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int32_t* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2();
};

// Frees every array value held in the table.
void EntryTable::BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fef6a1d2

// @f4 0x14074af10
namespace ns_BSTScatterTableBase_KillTable_BSTArray_ushort {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSTArray_ushort(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTArray_ushort

// @f4 0x14074afd0
namespace ns_QuickSort_ushort {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_ushort(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_ushort(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_ushort(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_ushort(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_ushort(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_ushort(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_ushort

// @f4 0x14074b050
namespace ns_QuickSort_unsigned_short_BSScrapArrayAllocator {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_unsigned_short_BSScrapArrayAllocator();
};

uint32_t ArrayPartitionRecursive_ushort(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_ushort(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_ushort(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_ushort(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_ushort(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_unsigned_short_BSScrapArrayAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_unsigned_short_BSScrapArrayAllocator

// @f4 0x14074b0d0
namespace ns_BSScrapArray_unsigned_short_ctor_NavMesh_LoadSave {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_unsigned_short_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_unsigned_short_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_unsigned_short_ctor_NavMesh_LoadSave

// @f4 0x14074b100
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_ctor_NavMesh_LoadSave {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_unsigned_short_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_unsigned_short_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_ctor_NavMesh_LoadSave

// @f4 0x14074b130
namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_ctor

// @f4 0x14074b150
namespace ns_BSScrapArray_unsigned_short_dtor {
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

    void BSScrapArray_unsigned_short_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_unsigned_short_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_unsigned_short_dtor

// @f4 0x14074b180
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_dtor {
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

    void BSTArray_unsigned_short_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_unsigned_short_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_dtor

// @f4 0x14074b1b0
namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_dtor {
struct NavMeshWarningData;  // NavMeshWarningData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshWarningDataArray::BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_dtor

// @f4 0x14074b250
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_unsigned_short_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x14074b2d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_ushort {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_ushort(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_ushort

// @f4 0x14074b320
namespace ns_NavMeshWarningData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshWarningData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_NavMeshWarningData_scalar_deleting_dtor

// @f4 0x14074b370
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_unsigned_short_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_unsigned_short_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Clear

// @f4 0x14074b3a0
namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_Clear {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshWarningDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NavMeshWarningData_BSTArrayHeapAllocator_Clear

// @f4 0x14074b430
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort

// @f4 0x14074b440
namespace ns_BSNavmeshCoverEdge_QContinuous_uint {
extern unsigned char BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];

uint32_t BSNavmeshCoverEdge_QContinuous_uint(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + static_cast<uint64_t>(static_cast<uint32_t>(arg2))) * 8));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (value1 & value2);
}
}   // namespace ns_BSNavmeshCoverEdge_QContinuous_uint

// @f4 0x14074b460
namespace ns_BSNavmeshCoverEdge_QData {
struct Self {
    int f00;
    unsigned int value;
};

// src: reasoned — field ANDed with the value behind the second pointer
unsigned int BSNavmeshCoverEdge_QData(Self* self, const unsigned int* other)
{
    return self->value & *other;
}
}   // namespace ns_BSNavmeshCoverEdge_QData

// @f4 0x14074b470
namespace ns_BSNavmeshCoverEdge_QVertexIndex {
struct BSNavmeshCoverEdge_QVertexIndex_Field
{
    uint32_t mask;
    uint32_t unk04[3];
};

extern BSNavmeshCoverEdge_QVertexIndex_Field BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];

// Reasoned: the 16-bit value of a field, 0xffff when its flag (bits at 0x04) is set.
struct BSNavmeshCoverEdge_QVertexIndex_Values
{
    uint16_t BSNavmeshCoverEdge_QVertexIndex(uint32_t field) const;

    union
    {
        uint16_t values[2]; // 0x00
        struct
        {
            uint32_t unk00;
            uint32_t flags; // 0x04
        };
    };
};

uint16_t BSNavmeshCoverEdge_QVertexIndex_Values::BSNavmeshCoverEdge_QVertexIndex(uint32_t field) const
{
    if (flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[field].mask)
        return 0xffff;
    return values[field];
}
}   // namespace ns_BSNavmeshCoverEdge_QVertexIndex

// @f4 0x14074b4a0
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Swap {
// An object holding a block of 16-bit indices at +0x08.  src: reasoned name
struct IndexList {
    void* owner;
    uint16_t* indices;

    void BSTArray_unsigned_short_BSScrapArrayAllocator_Swap(uint32_t first, uint32_t second);
};

// Swaps two entries of the index block.
void IndexList::BSTArray_unsigned_short_BSScrapArrayAllocator_Swap(uint32_t first, uint32_t second)
{
    uint16_t& a = indices[first];
    uint16_t& b = indices[second];
    uint16_t saved = a;
    a = b;
    b = saved;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Swap

// @f4 0x14074b4d0
namespace ns_BSTArrayInternal_SwapItems_unsigned_short_2_Swap {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
};

struct Object
{
	unsigned short u0;
};

void BSTArrayInternal_SwapItems_unsigned_short_2_Swap(Object* apThis, Arg1* apArg1)
{
	unsigned short v0 = apThis->u0;
	unsigned short v1 = apArg1->u0;
	apThis->u0 = (unsigned short)v1;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace ns_BSTArrayInternal_SwapItems_unsigned_short_2_Swap

// @f4 0x142a648f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave

// @f4 0x142a64920
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMesh_LoadSave {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMesh_LoadSave()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMesh_LoadSave

// @f4 0x142a64930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave

// @f4 0x142a64940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave

// @f4 0x142a64950
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave

// @f4 0x142a64960
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave

// @f4 0x142a64970
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave

// @f4 0x142a64980
namespace ns_init_DeletedNavMeshIDs {
void atexit_DeletedNavMeshIDs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DeletedNavMeshIDs()
{
    atexit_atonexit(atexit_DeletedNavMeshIDs);
}
}   // namespace ns_init_DeletedNavMeshIDs

// @f4 0x142a64990
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NavMesh_LoadSave {
extern unsigned char EmptyIdentifierSC_NavMesh_LoadSave[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMesh_LoadSave()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMesh_LoadSave, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NavMesh_LoadSave

// @f4 0x142a64a60
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMesh_LoadSave {
extern float fHk2BSScaleSC_NavMesh_LoadSave;
extern float fBS2HkScaleSC_NavMesh_LoadSave;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_NavMesh_LoadSave()
{
    fBS2HkScaleSC_NavMesh_LoadSave = 1.0f / fHk2BSScaleSC_NavMesh_LoadSave;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMesh_LoadSave

// @f4 0x142a64a80
namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMesh_LoadSave {
extern float fBS2HkScaleSC_NavMesh_LoadSave;
extern float vBS2HkScaleSC_NavMesh_LoadSave;
extern float vBS2HkScaleSC_m128_f32_1_NavMesh_LoadSave;
extern float vBS2HkScaleSC_m128_f32_2_NavMesh_LoadSave;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_NavMesh_LoadSave()
{
    vBS2HkScaleSC_NavMesh_LoadSave = fBS2HkScaleSC_NavMesh_LoadSave;
    vBS2HkScaleSC_m128_f32_1_NavMesh_LoadSave = fBS2HkScaleSC_NavMesh_LoadSave;
    vBS2HkScaleSC_m128_f32_2_NavMesh_LoadSave = fBS2HkScaleSC_NavMesh_LoadSave;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMesh_LoadSave

// @f4 0x142a64ab0
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMesh_LoadSave {
extern float fHk2BSScaleSC_NavMesh_LoadSave;
extern float vHk2BSScaleSC_NavMesh_LoadSave;
extern float vHk2BSScaleSC_m128_f32_1_NavMesh_LoadSave;
extern float vHk2BSScaleSC_m128_f32_2_NavMesh_LoadSave;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_NavMesh_LoadSave()
{
    vHk2BSScaleSC_NavMesh_LoadSave = fHk2BSScaleSC_NavMesh_LoadSave;
    vHk2BSScaleSC_m128_f32_1_NavMesh_LoadSave = fHk2BSScaleSC_NavMesh_LoadSave;
    vHk2BSScaleSC_m128_f32_2_NavMesh_LoadSave = fHk2BSScaleSC_NavMesh_LoadSave;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMesh_LoadSave

// @f4 0x142bbd970
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMesh_LoadSave

// @f4 0x142bbd9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMesh_LoadSave

// @f4 0x142bbd9e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMesh_LoadSave

// @f4 0x142bbd9f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMesh_LoadSave

// @f4 0x142bbda00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMesh_LoadSave

// @f4 0x142bbda10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMesh_LoadSave

// @f4 0x142bbda20
namespace ns_atexit_DeletedNavMeshIDs {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeletedNavMeshIDs_at_8;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *object);

void atexit_DeletedNavMeshIDs() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&DeletedNavMeshIDs_at_8); }
}   // namespace ns_atexit_DeletedNavMeshIDs
