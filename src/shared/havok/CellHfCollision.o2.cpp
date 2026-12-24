// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <math.h>
#include <cstdint>

// @f4 0x14005f020
namespace ns_NiRefObject_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;         // +0x00

    Cls* NiRefObject_scalar_deleting_dtor(int flags);
};

Cls* Cls::NiRefObject_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiRefObject_scalar_deleting_dtor

// @f4 0x14005f080
namespace ns_hknpBSHeightFieldShape_scalar_deleting_dtor {
extern uint8_t hknpBSHeightFieldShape_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Vtable {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Vtable* unk58;
};

struct Object {
    void* vtable;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c[0x24];
    uint8_t unk30[0x80];
    uint8_t unkB0[0x60];
};

void hknpMinMaxQuadTree_dtor(void* object);
void hknpSparseCompactMap_unsigned_short_dtor(void* object);
void hknpShape_dtor(void* object);

Object* hknpBSHeightFieldShape_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    object->vtable = (void*)&hknpBSHeightFieldShape_vftable;
    hknpMinMaxQuadTree_dtor(object->unkB0);
    hknpSparseCompactMap_unsigned_short_dtor(object->unk30);
    hknpShape_dtor(object);

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Vtable* vt = tls->unk58;
        vt->unk10(object, size);
    }

    return object;
}
}   // namespace ns_hknpBSHeightFieldShape_scalar_deleting_dtor

// @f4 0x14005f1a0
namespace ns_hknpConstraintCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkpConstraintData)
class hkpConstraintData : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpConstraintCinfo, Shared/Havok/CellHfCollision.cpp)
class hknpConstraintCinfo
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    hkRefPtr<hkpConstraintData> m_constraintData;  // 00
    hknpBodyId m_bodyA;                            // 08
    hknpBodyId m_bodyB;                            // 0c
    unsigned char m_flags;                         // 10
};

// src: PC_PDB_2019 0x14005f1a0 (hknpConstraintCinfo scalar deleting destructor)
void* hknpConstraintCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpConstraintCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpConstraintCinfo));
    return this;
}
}   // namespace ns_hknpConstraintCinfo_scalar_deleting_dtor

// @f4 0x14005f230
namespace ns_hknpMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

// src: PC_PDB_2019 0x14005f230
void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x50);
    }
    return self;
}
}   // namespace ns_hknpMaterial_scalar_deleting_dtor

// @f4 0x14005f280
namespace ns_hknpPhysicsSystemData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystemData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

// src: PC_PDB_2019 0x14005f280
hkObj* target(hkObj* self, uint32_t flags) {
    hknpPhysicsSystemData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPhysicsSystemData_scalar_deleting_dtor

// @f4 0x14005f300
namespace ns_BSTArray_AddUninitialized_CellHfCollision {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CellHfCollision(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_CellHfCollision

// @f4 0x14005f340
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_AddUninitialized {
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int n, unsigned int elem);
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    unsigned int AddUninitialized();
    char m_pad[8];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x14005f340
unsigned int BSTArray::AddUninitialized()
{
    unsigned int n = m_size;
    void* vt = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_AddUninitialized((char*)this + 0x10, &f, n, 8);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14005f380
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value7 = value6;
    }
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear

// @f4 0x14005f400
namespace ns_BSTArray_DestructItems_CellHfCollision {
// src: PC_PDB_2019 0x14005f400

// The reference-counted base of every engine object. The second vtable slot
// frees the object once its last reference is gone.
class NiRefObject
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1

    long refCount;             // 0x08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

class bhkNPCollisionObject;

// A pointer that keeps its target alive and releases it when the pointer dies.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject; // 0x00
};

class bhkNPCollisionObject : public NiRefObject
{
};

// The engine's dynamic array: the heap block first, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;

    if (aiCount == 0)
        return;

    size_t remaining = aiCount;
    do
    {
        item->~T();
        ++item;
    } while (--remaining);
}

template class BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_DestructItems_CellHfCollision

// @f4 0x14005f450
namespace ns_NiQuaternion_FromAngleAxisX {
extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

void NiQuaternion_FromAngleAxisX(Quaternion* quaternion, float angle)
{
    float halfAngle = angle * 0.5f;
    quaternion->x = sinf(halfAngle);
    quaternion->w = cosf(halfAngle);
    quaternion->y = 0.0f;
    quaternion->z = 0.0f;
}
}   // namespace ns_NiQuaternion_FromAngleAxisX

// @f4 0x14005f580
namespace ns_NiSinCos {
// src: PC_PDB_2019 0x14005f580 (function name)
// src: PDB 1.10.155 (parameter names)
void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}
}   // namespace ns_NiSinCos

// @f4 0x14005f600
namespace ns_NiAVObject_SetCollisionObject {
struct RefTarget
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140(void* owner);

    long refCount;
    void* owner;
};

struct Owner
{
    uint8_t unk000[0x100];
    RefTarget* target;
};

void NiAVObject_SetCollisionObject(Owner* owner, RefTarget* incoming)
{
    RefTarget* previous = owner->target;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        owner->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefTarget* target = owner->target;
    if (target != 0 && target->owner != owner)
        target->unk140(owner);
}
}   // namespace ns_NiAVObject_SetCollisionObject

// @f4 0x14005f660
namespace ns_hkArrayBase_unsigned_short_clearAndDeallocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    uint16_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    int32_t capacityAndFlags = _capacityAndFlags;
    _size = 0;
    if (capacityAndFlags >= 0)
    {
        int32_t byteCount = (capacityAndFlags & 0x3FFFFFFF) * sizeof(uint16_t);
        allocator.unknown020(_data, byteCount);
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArrayBase_unsigned_short_clearAndDeallocate

// @f4 0x14005f6c0
namespace ns_hkArrayBase_unsigned_int_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005f6c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_unsigned_int_clearAndDeallocate

// @f4 0x14005f720
namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        hkArray<uint32_t, hkContainerHeapAllocator> m_minMaxData;   // 00
        uint16_t m_xRes;   // 10
        uint16_t m_zRes;   // 12
        uint32_t m_pad14;
    };
};

// src: PC_PDB_2019 0x14005f720
template <>
void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clearAndDeallocate

// @f4 0x14005f8e0
namespace ns_hkArrayBase_hknpMotionCinfo_clearAndDeallocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct hknpMotionCinfo
{
    uint8_t unknown000[0x70];
};

class hkArrayBase
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    hknpMotionCinfo* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    int32_t capacity = _capacityAndFlags;
    _size = 0;
    if (capacity >= 0)
    {
        allocator.unknown020(_data, (capacity & kCapacityMask) * sizeof(hknpMotionCinfo));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_clearAndDeallocate

// @f4 0x14005f940
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_CellHfCollision {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14005f940
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_CellHfCollision

// @f4 0x14005fa10
namespace ns_hkArrayBase_hknpConstraintCinfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005fa10

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The constraint record an array holds: a counted constraint plus its ids.
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkReferencedObject> m_constraint;   // 0x00
    unsigned int m_constraintId;                 // 0x08
    unsigned int m_bodyIdA;                      // 0x0c
    unsigned int m_bodyIdB;                      // 0x10
    unsigned int m_flags;                        // 0x14
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArrayBase
{
public:
    // Destroys every element and releases the storage block.
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        T* data = m_data;
        int i = m_size - 1;
        for (; i >= 0; i--)
        {
            data[i].~T();
        }

        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            alloc.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

template class hkArrayBase<hknpConstraintCinfo>;
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_clearAndDeallocate

// @f4 0x14005fae0
namespace ns_hkArrayBase_hknpMaterial_clearAndDeallocate {
// src: PC_PDB_2019 0x14005fae0

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* blockRealloc(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hknpMaterial
{
public:
    hkStringPtr m_name;         // 0x00
    unsigned int unk08;         // 0x08
    unsigned int unk0C;         // 0x0C
    unsigned int unk10;         // 0x10
    unsigned int unk14;         // 0x14
    unsigned int unk18;         // 0x18
    unsigned int unk1C;         // 0x1C
    unsigned int unk20;         // 0x20
    unsigned int unk24;         // 0x24
    unsigned int unk28;         // 0x28
    unsigned int unk2C;         // 0x2C
    unsigned int unk30;         // 0x30
    unsigned int unk34;         // 0x34
    unsigned int unk38;         // 0x38
    unsigned int unk3C;         // 0x3C
    unsigned int unk40;         // 0x40
    unsigned int unk44;         // 0x44
    unsigned int unk48;         // 0x48
    unsigned int unk4C;         // 0x4C
};

template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpMaterial>
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    hknpMaterial* m_data;       // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hknpMaterial* data = m_data;
    int i = m_size;
    while (--i >= 0)
    {
        data[i].~hknpMaterial();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpMaterial));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hknpMaterial_clearAndDeallocate

// @f4 0x14005fb70
namespace ns_hkArrayBase_hknpMotionProperties_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005fb70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpMotionProperties_clearAndDeallocate

// @f4 0x14005fbd0
namespace ns_hkArrayBase_hknpMaterial_expandOne {
struct Object_14005fc30;

struct Object_14005fbd0
{
    uint8_t unk00[0x50];
};

struct EntryArray
{
    Object_14005fbd0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,Object_14005fc30*,int);
void hknpMaterial_ctor_void(Object_14005fbd0* entry);

Object_14005fbd0* hkArrayBase_hknpMaterial_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fbd0* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor_void(slot);

    Object_14005fbd0* result = array->data + array->size;
    array->size = array->size + 1;
    return result;
}
}   // namespace ns_hkArrayBase_hknpMaterial_expandOne

// @f4 0x14005fc30
namespace ns_hkArrayBase_hknpBodyCinfo_pushBack {
struct Element
{
    uint8_t unk00[0x60];
};

struct Object_14005fc30
{
    Element* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, Object_14005fc30* array, int itemSize);
void hknpBodyCinfo_ctor_hknpBodyCinfo(Element* dest, const void* source);

void hkArrayBase_hknpBodyCinfo_pushBack(Object_14005fc30* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    Element* slot = array->data + array->size;
    if (slot != 0)
        hknpBodyCinfo_ctor_hknpBodyCinfo(slot, source);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_pushBack

// @f4 0x14005fc90
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_pushBack {
// src: PC_PDB_2019 0x14005fc90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<const hkReferencedObject>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_pushBack

// @f4 0x14005fd20
namespace ns_hkArrayBase_hknpMaterial_pushBack {
struct Object_14005fc30;

struct Object_14005fd20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct EntryArray
{
    Object_14005fd20* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,Object_14005fc30*,int);
void hknpMaterial_ctor_hknpMaterial(Object_14005fd20* dest, const void* source);

void hkArrayBase_hknpMaterial_pushBack(EntryArray* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fd20* slot = &array->data[array->size];
    if (slot != 0)
        hknpMaterial_ctor_hknpMaterial(slot, source);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpMaterial_pushBack

// @f4 0x14005fdd0
namespace ns_hknpBSHeightFieldShape_calcSize {
struct Obj
{
    int hknpBSHeightFieldShape_calcSize();
};

int Obj::hknpBSHeightFieldShape_calcSize()
{
    return 0x110;
}
}   // namespace ns_hknpBSHeightFieldShape_calcSize

// @f4 0x14005fde0
namespace ns_hkArrayBase_unsigned_short_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_unsigned_short_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_unsigned_short_clear

// @f4 0x14005fdf0
namespace ns_hkArrayBase_unsigned_int_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_unsigned_int_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_unsigned_int_clear

// @f4 0x14005fe00
namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clear {
// src: PC_PDB_2019 0x14005fe00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14005fe00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel>;
}   // namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clear

// @f4 0x14005ff70
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_CellHfCollision {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x14005ff70
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_CellHfCollision
