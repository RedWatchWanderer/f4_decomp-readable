// Functions of bsmain/BSCombinedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141d01030
namespace ns_CreateNS_BSCombinedTriShape_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSCombinedTriShape_CreateObject();

void CreateNS_BSCombinedTriShape_Create(void)
{
    BSCombinedTriShape_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSCombinedTriShape_Create

// @f4 0x141d01050
namespace ns_lambda_810dcafc_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_810dcafc_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_810dcafc_operator_call

// @f4 0x141d010e0
namespace ns_lambda_6c58e5f7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_6c58e5f7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_6c58e5f7_operator_call

// @f4 0x141d01100
namespace ns_lambda_6c58e5f7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_6c58e5f7_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_6c58e5f7_helper_func_cdecl

// @f4 0x141d01160
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& other) : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) {
        m_iRadiusAsInt = other.m_iRadiusAsInt;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};


class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        void* object;
    };
};
typedef BSCombinedTriShape::WorldData WorldData;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141d01160
void BSTArray<WorldData, BSTArrayHeapAllocator>::ConstructItems<const WorldData&>(
    unsigned aiStartIndex, unsigned aiCount, const WorldData& aP0)
{
    WorldData* next = static_cast<WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) WorldData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData

// @f4 0x141d012a0
namespace ns_BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown_Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown_Transform {
    __m128 rotate[3];
    Unknown_Point translate;
    float scale;
};

// A bounding sphere.  src: PC_PDB_2019 (NiBound)
struct Unknown_Bound {
    Unknown_Point center;
    float radius;
};

class NiNode;

// The world placement data of one combined shape.  src: PC_PDB_2019 (BSCombinedTriShape::WorldData layout)
struct Unknown_Record {
    Unknown_Transform NiLocalTransform;
    Unknown_Transform CachedParentWorldTransform;
    Unknown_Transform CachedParentPreviousWorldTransform;
    Unknown_Bound WorldBound;
    Unknown_Bound ModelBound;
    // operator= (folded with CopyVectorRecord).  src: f4decomp_symbols.json
    Unknown_Record& BSCombinedTriShape_WorldData_operator_assign(const Unknown_Record& other);

    const NiNode* pParentNode;
};
// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Record* item) : item(item) {}
    Unknown_Record& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Record* item;
};

class Unknown_Array;

// BSTArray<BSCombinedTriShape::WorldData>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);
void BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData(Unknown_Array* array, uint32_t index, uint32_t count, const Unknown_Record& item);

// A BSTArray<BSCombinedTriShape::WorldData> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Record*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Record*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Record& operator[](uint32_t index) { return static_cast<Unknown_Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator(Unknown_Array& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++].BSCombinedTriShape_WorldData_operator_assign(item);
        }
        BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++].BSCombinedTriShape_WorldData_operator_assign(item);
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Record));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator

// @f4 0x141d01420
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_u_int {
struct Object;
struct Localm18;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_u_int(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k10, &kLocalm18, (unsigned int)auiArg1, 8);
	return apThis;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x141d01480
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_void {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_void(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_ctor_void

// @f4 0x141d014a0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_u_int_u_int {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor

struct Array
{
    Array* BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_u_int_u_int(uint32_t count, uint32_t unk);
    void             BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(uint32_t count, uint32_t unk); // fills the array

    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x10
};

// Constructor: an empty array, then filled.
Array* Array::BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_u_int_u_int(uint32_t count, uint32_t unk)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(count, unk);
    return this;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_u_int_u_int

// @f4 0x141d014f0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_void {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_void: construct the array allocator and base, then return it.
void* BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_void(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_ctor_void

// @f4 0x141d017b0
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor {
struct BSGraphics_Texture;  // BSGraphics::Texture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGraphics_TexturePtrArray::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_dtor

// @f4 0x141d017f0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSCombinedTriShape_WorldDataArray::BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_dtor

// @f4 0x141d01850
namespace ns_BSTSmartPointer_dtor_BSCombinedTriShape {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSCombinedTriShape_TextureFileNameArray_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSCombinedTriShape(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSCombinedTriShape_TextureFileNameArray_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSCombinedTriShape

// @f4 0x141d018d0
namespace ns_BSCombinedTriShape_TextureFileNameArray_dtor {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* allocation, bool aligned);

    // src: reasoned name (returns the process-wide memory manager)
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x141b41e60
class BSFixedString {
public:
    ~BSFixedString();

private:
    // src: reasoned name (pointer to the interned string)
    const char* data;
};

// src: PC_PDB_2019 (base class of TextureFileNameArray)
class BSIntrusiveRefCounted {
protected:
    ~BSIntrusiveRefCounted() {}

    // src: reasoned name (intrusive reference count)
    mutable unsigned int refCount;
};

// src: PC_PDB_2019 0x141d018d0
class BSCombinedTriShape {
public:
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        ~TextureFileNameArray();

    private:
        BSFixedString* pData;
    };
};

namespace {

// src: reasoned name (array allocation metadata before the first element)
struct __declspec(align(8)) ArrayCookie {
    int count;
};

} // namespace

// src: PC_PDB_2019 0x141d018d0
BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray()
{
    BSFixedString* data = pData;
    if (!data) {
        return;
    }

    ArrayCookie* allocation = reinterpret_cast<ArrayCookie*>(data) - 1;
    int count = allocation->count;
    BSFixedString* end = data + count;
    while (--count >= 0) {
        (--end)->~BSFixedString();
    }
    MemoryManager::GetSingleton().Deallocate(allocation, false);
}
}   // namespace ns_BSCombinedTriShape_TextureFileNameArray_dtor

// @f4 0x141d01960
namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSCombinedTriShape_TextureFileNameArray_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSCombinedTriShape(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape

// @f4 0x141d019e0
namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape_TextureFileNameArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSCombinedTriShape_TextureFileNameArray_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSCombinedTriShape_TextureFileNameArray(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSCombinedTriShape_TextureFileNameArray

// @f4 0x141d01a50
namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_NiPointer_BSTextureArray_StaticTexture {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTextureArray_StaticTexture_operator_assign_NiPointer_BSTextureArray_StaticTexture(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_NiPointer_BSTextureArray_StaticTexture

// @f4 0x141d01a90
namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_BSTextureArray_StaticTexture {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTextureArray_StaticTexture_operator_assign_BSTextureArray_StaticTexture(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTextureArray_StaticTexture_operator_assign_BSTextureArray_StaticTexture

// @f4 0x141d01ad0
namespace ns_BSCombinedTriShape_WorldData_operator_assign {
namespace vector_record {
struct Triplet {
    float x, y, z;
};
struct Entry {
    uint32_t tag;
    Triplet value;
    void Set(uint32_t newTag, float newX, float newY, float newZ) {
        tag = newTag;
        value.x = newX;
        value.y = newY;
        value.z = newZ;
    }
    void Assign(const Entry& source) {
        Set(source.tag, source.value.x, source.value.y, source.value.z);
    }
};
struct Block {
    Entry entries[3];
    uint32_t words[4];
    void Assign(const Block& source) {
        for (unsigned i = 0; i < 3; ++i)
            entries[i].Assign(source.entries[i]);
        for (unsigned i = 0; i < 4; ++i)
            words[i] = source.words[i];
    }
};
struct Tail {
    uint32_t words[3];
    float value;
    void Assign(const Tail& source) {
        const float savedValue = source.value;
        for (unsigned i = 0; i < 3; ++i)
            words[i] = source.words[i];
        value = savedValue;
    }
};
struct Record {
    Block blocks[3];
    Tail tails[2];
    void* last;
};
}

// src: reasoned from copying the three repeated blocks, two trailers and final pointer-sized field.
vector_record::Record* CopyVectorRecord(vector_record::Record* to, const vector_record::Record* from) {
    to->blocks[0].Assign(from->blocks[0]);
    to->blocks[1].Assign(from->blocks[1]);
    to->blocks[2].Assign(from->blocks[2]);
    to->tails[0].Assign(from->tails[0]);
    to->tails[1].Assign(from->tails[1]);
    to->last = from->last;
    return to;
}
}   // namespace ns_BSCombinedTriShape_WorldData_operator_assign

// @f4 0x141d01d40
namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_ne

// @f4 0x141d01d50
namespace ns_BSStaticArray_unsigned_int_operator_index {
// src: reasoned - returns an indexed element from an indirect 32-bit value array.
unsigned int* GetIndirectDwordElement(unsigned int* const* values, unsigned int index)
{
    return *values + index;
}
}   // namespace ns_BSStaticArray_unsigned_int_operator_index

// @f4 0x141d01d60
namespace ns_BSTArray_operator_index_BSCombinedTriShape {
uint64_t BSTArray_operator_index_BSCombinedTriShape(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 0xf0) + value1);
}
}   // namespace ns_BSTArray_operator_index_BSCombinedTriShape

// @f4 0x141d01d70
namespace ns_BSTSmartPointer_operator_arrow_BSCombinedTriShape {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_operator_arrow_BSCombinedTriShape(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTSmartPointer_operator_arrow_BSCombinedTriShape

// @f4 0x141d01d80
namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_mul {
__int64 BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_mul

// @f4 0x141d01d90
namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_mul {
__int64 BSTArrayIterator_BSCombinedTriShape_WorldData_operator_mul(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_mul

// @f4 0x141d01da0
namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

Object* BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace ns_BSTArrayConstIterator_BSCombinedTriShape_WorldData_operator_inc

// @f4 0x141d01db0
namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

Object* BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace ns_BSTArrayIterator_BSCombinedTriShape_WorldData_operator_inc

// @f4 0x141d01dc0
namespace ns_BSCombinedTriShape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_dtor(void*, int);

void* BSCombinedTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCombinedTriShape_scalar_deleting_dtor

// @f4 0x141d01e20
namespace ns_BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCombinedTriShape_TextureFileNameArray_dtor(void*, int);

void* BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCombinedTriShape_TextureFileNameArray_scalar_deleting_dtor

// @f4 0x141d01ea0
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Add

// @f4 0x141d01f00
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add {
uint64_t BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xf0));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_u_int_u_int_BSCombinedTriShape_WorldData(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Add

// @f4 0x141d01f70
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_AddUninitialized {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGraphics_TexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGraphics_Texture*));
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141d01fb0
namespace ns_BSTArray_AddUninitialized_BSCombinedTriShape {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSCombinedTriShape_WorldDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSCombinedTriShape

// @f4 0x141d01ff0
namespace ns_BSStaticArray_unsigned_int_AllocateElements {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*,int*);
void* MemoryManager_Allocate(void*,size_t,uint32_t,bool);

struct ArrayOwner
{
    void* data;
    uint32_t count;
};

void BSStaticArray_unsigned_int_AllocateElements(ArrayOwner* owner)
{
    uint32_t count = owner->count;
    if (count != 0)
    {
        uint64_t bytes = (uint64_t)count << 2;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        owner->data = MemoryManager_Allocate((void*)&MemoryManager_Instance_cbuffer, bytes, 0, false);
    }
    else
    {
        owner->data = 0;
    }
}
}   // namespace ns_BSStaticArray_unsigned_int_AllocateElements
