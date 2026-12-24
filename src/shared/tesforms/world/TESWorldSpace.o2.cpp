// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14049b0d0
namespace ns_BSTScatterTableBase_dtor_TESWorldSpace {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESWorldSpace(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESWorldSpace

// @f4 0x14049b190
namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSSimpleList_TESObjectREFR(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESWorldSpace_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSSimpleList_TESObjectREFR(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_2

// @f4 0x14049b250
namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_3 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESWorldSpace_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_3

// @f4 0x14049b310
namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_4 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESWorldSpace_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESWorldSpace_4

// @f4 0x14049b4a0
namespace ns_ConcreteFormFactory_TESWorldSpace_74_dtor {
class TESForm;
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory()
{
    UnregisterFormFactory(74);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_dtor

// @f4 0x14049b4d0
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_dtor {
// NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESFile_TESWorldSpaceOFFSET_DATA {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable[];
extern const void* const NiTMapBase_vftable_4[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_TESWorldSpace(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map);
// NiFree
void NiFree_void(void* memory);

// src: RTTI: destructor of NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESFile_TESWorldSpaceOFFSET_DATA(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map)
{
    map->vtable = NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable;
    NiTMapBase_RemoveAll_TESWorldSpace(map);
    map->vtable = NiTMapBase_vftable_4;
    NiTMapBase_RemoveAll_TESWorldSpace(map);
    NiFree_void(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_dtor

// @f4 0x14049b510
namespace ns_NiTMapBase_dtor_TESWorldSpace {
uint64_t NiTMapBase_RemoveAll_TESWorldSpace();
uint64_t NiFree_void(uint64_t);

extern unsigned char NiTMapBase_vftable_4[];

uint64_t NiTMapBase_dtor_TESWorldSpace(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_4);
    NiTMapBase_RemoveAll_TESWorldSpace();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_void(value3);
}
}   // namespace ns_NiTMapBase_dtor_TESWorldSpace

// @f4 0x14049b570
namespace ns_TESWorldSpace_OFFSET_DATA_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void TESWorldSpace_OFFSET_DATA_dtor(Cls* self)
{
    void* rdi = self->unk00;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    void* rbx = self->unk08;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_TESWorldSpace_OFFSET_DATA_dtor

// @f4 0x14049b7e0
namespace ns_CallFunctorForEachPerchInRefPtrArray_operator_call {
// src: PC_PDB_2019 0x14049b7e0

typedef struct {
    void** vtable;
    volatile long refCount;
} NiRefObject;

class TESObjectREFR {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xc];
    NiRefObject m_ref;

    bool IsPerch() const throw();
};

class FindClosestPerchFunctor {
public:
    bool operator()(TESObjectREFR* refr) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) { _InterlockedIncrement(&p->m_ref.refCount); }
    ~NiPointer() throw() {
        NiRefObject& ref = m_pObject->m_ref;
        long now = _InterlockedDecrement(&ref.refCount);
        if ((now & 0x3ff) == 0)
            ((void (*)(NiRefObject*))ref.vtable[1])(&ref);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSContainer {
    enum ForEachResult { kForEachResult_Stop = 0, kForEachResult_Continue = 1 };
}

template <class T>
class CallFunctorForEachPerchInRefPtrArray {
public:
    T& Functor;
    BSContainer::ForEachResult operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw();
};

template <class T>
BSContainer::ForEachResult CallFunctorForEachPerchInRefPtrArray<T>::operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw()
{
    BSContainer::ForEachResult result = BSContainer::kForEachResult_Continue;
    if (array) {
        unsigned int n = array->size;
        for (unsigned int i = 0; i < n; ++i) {
            TESObjectREFR* p = ((NiPointer<TESObjectREFR> const*)array->data)[i].m_pObject;
            if (p) {
                NiPointer<TESObjectREFR> sp(p);
                unsigned int f = p->flags;
                unsigned char a = (unsigned char)(f >> 11);
                unsigned char b = (unsigned char)(f >> 5);
                if ((a & 1) == 0 && (b & 1) == 0 && p->IsPerch()) {
                    if (!Functor(p)) { result = BSContainer::kForEachResult_Stop; break; }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachPerchInRefPtrArray<FindClosestPerchFunctor>;
}   // namespace ns_CallFunctorForEachPerchInRefPtrArray_operator_call

// @f4 0x14049b900
namespace ns_BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call {
class BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object
{
public:
    virtual ~BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object();
};

// Reasoned: functor; deletes the object if any, continues.
int32_t BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call(void* unused1, void* unused2, BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object* object)
{
    if (object)
        delete object;
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call

// @f4 0x14049b930
namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(void* entry);

// Releases the entry back to the cache after tearing it down.
int BSContainer_HashMapDeleter_operator_call_u_int_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator(void* a, void* b, void* entry)
{
    if (entry) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator

// @f4 0x14049b980
namespace ns_AddMapMarkersFunctor_operator_call {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList_TESObjectCELL(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersFunctor_operator_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersFunctor_operator_call(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->TESObjectCELL_AddMapMarkersToList_TESObjectCELL(argument);
	return 1;
}
}   // namespace ns_AddMapMarkersFunctor_operator_call

// @f4 0x14049b9d0
namespace ns_AddMapMarkersScrapFunctor_operator_call {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList_TESObjectCELL_2(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersScrapFunctor_operator_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersScrapFunctor_operator_call(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->TESObjectCELL_AddMapMarkersToList_TESObjectCELL_2(argument);
	return 1;
}
}   // namespace ns_AddMapMarkersScrapFunctor_operator_call

// @f4 0x14049ba20
namespace ns_AddSkyCellDataToArrayFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

class TESForm {
public:
    void* __vftable;
    void* SourceFiles;          // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
};

class TESObjectCELL : public TESForm {
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetSkyCell();

    char pad18[0x72];
    unsigned char cFlags;       // 0x8a
};

// The scrap-heap allocator of a BSTArray (not in the shared headers yet).
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }

    void Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pItem = GetData() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace {
    struct SkyCellData {
        TESWorldSpace* pWorldSpace;
        unsigned int uiSkyCellID;
    };

    class AddSkyCellDataToArrayFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        BSScrapArray<SkyCellData>& rArray;
    };
}

// src: PC_PDB_2019 0x14049ba20
BSContainer::ForEachResult AddSkyCellDataToArrayFunctor::operator()(TESForm* apForm)
{
    TESWorldSpace* pWorldSpace = static_cast<TESWorldSpace*>(apForm);
    TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
    if (pSkyCell && !(pWorldSpace->cFlags & 0x40)) {
        SkyCellData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->iFormID;
        rArray.Add(data);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_AddSkyCellDataToArrayFunctor_operator_call

// @f4 0x14049bad0
namespace ns_FindClosestLandingZoneFunctor_operator_call {
class TESObjectREFR
{
public:
    char pad00[0x18];
    unsigned short formFlagsByte;    // 0x18
    char pad19[0xd0 - 0x1a];
    __m128 location;                // 0xd0
    bool IsDragonCrashMarker();
    bool TestBit4() const { return (formFlagsByte >> 4) & 1; }
    bool TestBit4b() const { return ((formFlagsByte >> 4) & 1) == 1; }
};

bool TESObjectREFR_IsDragonCrashMarker(TESObjectREFR* apRef);

class FindClosestLandingZoneFunctor
{
public:
    bool operator()(TESObjectREFR* apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;
    float fClosestLandMarkerDistanceSquared;
    TESObjectREFR* pClosestLandMarker;
    float fClosestCrashMarkerDistanceSquared;
    TESObjectREFR* pClosestCrashMarker;
};

// src: PC_PDB_2019 0x14049bad0
bool FindClosestLandingZoneFunctor::operator()(TESObjectREFR* apLandingMarker)
{
    __m128 start;
    start.m128_f32[0] = StartLocation.x;
    start.m128_f32[1] = StartLocation.y;
    start.m128_f32[2] = StartLocation.z;
    __m128 d = _mm_sub_ps(apLandingMarker->location, start);
    float dx = d.m128_f32[0];
    float dy = d.m128_f32[1];
    float dz = d.m128_f32[2];
    float distSqr = dx * dx + dy * dy + dz * dz;
    bool isCrash = TESObjectREFR_IsDragonCrashMarker(apLandingMarker);
    float limit = isCrash ? fClosestCrashMarkerDistanceSquared : fClosestLandMarkerDistanceSquared;
    if (!(distSqr >= limit) && IsLandingAreaClear(apLandingMarker))
    {
        if (!isCrash)
        {
            fClosestLandMarkerDistanceSquared = distSqr;
            pClosestLandMarker = apLandingMarker;
        }
        else if (!apLandingMarker->TestBit4())
        {
            fClosestCrashMarkerDistanceSquared = distSqr;
            pClosestCrashMarker = apLandingMarker;
        }
    }
    return true;
}
}   // namespace ns_FindClosestLandingZoneFunctor_operator_call

// @f4 0x14049bd50
namespace ns_LargeRefDataUpdateFunc_operator_call {
extern "C" {
    void BGSLargeRefData_AddOverlapDataForRef(void* param_rcx);
}

int32_t LargeRefDataUpdateFunc_operator_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        BGSLargeRefData_AddOverlapDataForRef(val);
    }

    return 1;
}
}   // namespace ns_LargeRefDataUpdateFunc_operator_call

// @f4 0x14049bd70
namespace ns_PutWorldFullLODRefsInSkyFunc_operator_call {
struct CheckTarget {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint16_t reserved18;
    uint8_t  kindCode;
    uint8_t  reserved1b;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    void*    boundObject;
};

void* TESWorldSpace_GetSkyCell(CheckTarget* target);
void  TESObjectCELL_AssignPersistentRefsToCell(void* object, void* context);

int PutWorldFullLODRefsInSkyFunc_operator_call(void*, CheckTarget* target)
{
    if (!target || target->kindCode != 0x4a) return 1;
    void* object = target->boundObject;
    if (!object) return 1;
    void* context = TESWorldSpace_GetSkyCell(target);
    TESObjectCELL_AssignPersistentRefsToCell(object, context);
    return 1;
}
}   // namespace ns_PutWorldFullLODRefsInSkyFunc_operator_call

// @f4 0x14049bde0
namespace ns_BSTArray_scalar_deleting_dtor_TESWorldSpace {
struct EntryArray;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(EntryArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

EntryArray* BSTArray_scalar_deleting_dtor_TESWorldSpace(EntryArray* array, uint32_t flags)
{
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(array);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    return array;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_TESWorldSpace

// @f4 0x14049be40
namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_TESWorldSpace(void*, int);

void* BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_TESWorldSpace((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor

// @f4 0x14049bea0
namespace ns_BSTHashMap_scalar_deleting_dtor_TESWorldSpace {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_TESObjectCELL(void*, int);

void* BSTHashMap_scalar_deleting_dtor_TESWorldSpace(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_TESObjectCELL((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESWorldSpace

// @f4 0x14049bf00
namespace ns_BSTHashMap_scalar_deleting_dtor_TESWorldSpace_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_TESObjectCELL_6(void*, int);

void* BSTHashMap_scalar_deleting_dtor_TESWorldSpace_2(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_TESObjectCELL_6((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESWorldSpace_2

// @f4 0x14049bf60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
IntTESObjectCELLEntry* IntTESObjectCELLEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace

// @f4 0x14049bfb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace_2 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntry::BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESWorldSpace_2
