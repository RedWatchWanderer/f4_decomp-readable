// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fed560
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fed560)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_dtor

// @f4 0x141fed5d0
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fed630
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil_2 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil_2

// @f4 0x141fed750
namespace ns_hkcdBspBooleanImpl_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdBspBooleanImpl_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkcdBspBooleanImpl_operator_new

// @f4 0x141fed780
namespace ns_hkcdConvexCellsTree2D_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdConvexCellsTree2D_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkcdConvexCellsTree2D_operator_new

// @f4 0x141fed7b0
namespace ns_hkcdBspBooleanImpl_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkcdBspBooleanImpl_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkcdBspBooleanImpl_operator_delete

// @f4 0x141fed960
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fed960
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fed9f0
namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkRefPtr_hkcdConvexCellsTree3D {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fed9f0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdConvexCellsTree3D_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdConvexCellsTree3D_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkRefPtr_hkcdConvexCellsTree3D

// @f4 0x141feda90
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkRefPtr_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141feda90)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdPlanarCsgOperand_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdPlanarCsgOperand_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkRefPtr_hkcdPlanarCsgOperand

// @f4 0x141fedb30
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_2 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fedb30
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_2

// @f4 0x141fedbc0
namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkRefPtr_hkcdPlanarSolid {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fedbc0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdPlanarSolid_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdPlanarSolid_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkRefPtr_hkcdPlanarSolid

// @f4 0x141fedc60
namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdPlanarCsgOperand_GeomSource_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_assign

// @f4 0x141fedd10
namespace ns_hkcdPlanarCsgOperand_operator_assign {
// Assigning a planar CSG operand: the geometry, dangling geometry and solid references, the geometry sources and the
// convex cell regions are copied member by member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // the three remaining fields' names are not known
        int m_unk0C;
        int m_unk10;
    };

    hkcdPlanarCsgOperand& operator=(const hkcdPlanarCsgOperand& other);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141fedd10
hkcdPlanarCsgOperand& hkcdPlanarCsgOperand::operator=(const hkcdPlanarCsgOperand& other)
{
    hkReferencedObject::operator=(other);
    m_geometry = other.m_geometry;
    m_danglingGeometry = other.m_danglingGeometry;
    m_solid = other.m_solid;
    m_geomSources = other.m_geomSources;
    m_regions = other.m_regions;
    return *this;
}
}   // namespace ns_hkcdPlanarCsgOperand_operator_assign

// @f4 0x141fee0d0
namespace ns_hkcdBspBooleanImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdBspBooleanImpl_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdBspBooleanImpl_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkcdBspBooleanImpl_scalar_deleting_dtor

// @f4 0x141fee120
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_clearAndDeallocate {
// src: PC_PDB_2019 0x141fee120

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_clearAndDeallocate

// @f4 0x141fee170
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141fee170
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspBooleanImpl {
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
}

template hkcdBspBooleanImpl::StackEntry* hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandBy

// @f4 0x141fee1e0
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandOne {
// src: PC_PDB_2019 0x141fee1e0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkcdBspBooleanImpl
{
	struct StackEntry
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fee1e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkcdBspBooleanImpl::StackEntry>;
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandOne

// @f4 0x141fee230
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_reserve {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot* hkArrayBase_hkcdBspBooleanImpl_StackEntry_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_reserve

// @f4 0x141fee2b0
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometryBooleanUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fee2b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fee310
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copy {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint16_t hkUint16;
typedef int16_t hkInt16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141fee310
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand
{
public:
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        hkUint32 m_flipPolygons;
    };
};

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copy(hkcdPlanarCsgOperand::GeomSource* dst, const hkcdPlanarCsgOperand::GeomSource* src, int n);
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copy

// @f4 0x141fee3e0
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copyFromArray {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkReferencedObject> m_geometry;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);
    };
};

// src: PC_PDB_2019 0x141fee3e0
template <>
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>&
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkcdPlanarCsgOperand::GeomSource>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkcdPlanarCsgOperand::GeomSource));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copyFromArray

// @f4 0x141fee540
namespace ns_hkcdPlanarSolid_createNode {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
			{
				// Check if space
				if ( m_firstFreeNodeId.isValid() )
				{
					const NodeId ret	= m_firstFreeNodeId;
					m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
					accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
					return ret;
				}
				else
				{
					m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
					return NodeId(m_storage.getSize() - 1);
				}
			}

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141fee540
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
{
	const NodeId nodeId = m_nodes->allocate();
	Node& node = accessNode(nodeId);

	node.m_planeId		= splitPlaneId;
	node.m_left			= leftChild;
	node.m_right		= rightChild;
	node.m_typeAndFlags	= NODE_TYPE_INTERNAL;
	node.m_data			= 0;
	return nodeId;
}
}   // namespace ns_hkcdPlanarSolid_createNode

// @f4 0x141fee660
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspBooleanImpl {
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fee660
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdBspBooleanImpl::StackEntry* hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandBy

// @f4 0x141fee6d0
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandOne {
class hkcdBspBooleanImpl
{
public:
    struct StackEntry
    {
        unsigned int m_nodeIdA;
        unsigned int m_nodeIdB;
        unsigned int m_parentNodeIdA;
        unsigned int m_parentNodeIdB;
        unsigned int m_regionId;
        unsigned int m_flags;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141fee6d0
template <>
hkcdBspBooleanImpl::StackEntry& hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdBspBooleanImpl::StackEntry));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandOne

// @f4 0x141fee770
namespace ns_hkcdBspBooleanImpl_mergeInPlace2d {
class hkcdPlanarCsgOperand;

namespace hkcdPlanarGeometryBooleanUtil {
enum Operation { OP_UNION, OP_INTERSECTION, OP_DIFFERENCE };
}

class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl {
public:
    void mergeInPlace2d(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op, bool flag);

protected:
    template <class T>
    void mergeInPlace(T* other, const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                      bool flag);

private:
    unsigned char m_head[0x10];
    hkcdConvexCellsTree2D* m_pTree;   // +0x10
};

// src: PC_PDB_2019 0x141fee770
void hkcdBspBooleanImpl::mergeInPlace2d(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                                       bool flag)
{
    mergeInPlace<hkcdConvexCellsTree2D>(m_pTree, operand, op, flag);
}
}   // namespace ns_hkcdBspBooleanImpl_mergeInPlace2d

// @f4 0x141fee790
namespace ns_hkcdBspBooleanImpl_mergeInPlace {
// src: PC_PDB_2019 0x141fee790

class hkcdPlanarCsgOperand;
class hkcdConvexCellsTree3D;

// The boolean operation to apply.
enum Operation
{
    OPERATION_UNION,
    OPERATION_INTERSECTION,
    OPERATION_DIFFERENCE
};

class hkcdBspBooleanImpl
{
public:
    void mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op, bool collapse);

private:
    unsigned char unknown_00[8];    // 0x00
    hkcdConvexCellsTree3D* m_pTree; // 0x08
};

// The typed merge, called by its original address.
extern void hkcdBspBooleanImpl_mergeInPlace_hkcdConvexCellsTree3D(hkcdBspBooleanImpl* pThis, hkcdConvexCellsTree3D* pTree,
                          hkcdPlanarCsgOperand const* operandToMergeWith, int op, bool collapse);

// Merges the operand into this tree through the typed helper.
void hkcdBspBooleanImpl::mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op,
                                      bool collapse)
{
    hkcdBspBooleanImpl_mergeInPlace_hkcdConvexCellsTree3D(this, m_pTree, operandToMergeWith, op, collapse);
}
}   // namespace ns_hkcdBspBooleanImpl_mergeInPlace

// @f4 0x141fee800
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fee800 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fee800
template <>
hkResult hkArray<Elem, Alloc_141fee800>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141fee800::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_reserve

// @f4 0x141fee8c0
namespace ns_hkcdConvexCellsTree2D_splitCell {
// src: PC_PDB_2019 0x141fee8c0

namespace hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPredicates
{
    // Which side of a plane a cell lies on.
    enum Orientation
    {
        ORIENTATION_INVALID,
        ORIENTATION_INSIDE,
        ORIENTATION_OUTSIDE,
        ORIENTATION_SPLIT
    };
}

// An index into one of the geometry's collections.
template <typename T, unsigned int MaxValue, typename Discriminant>
struct hkHandle
{
public:
    T m_value;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarSolid;

class hkcdPlanarGeometry
{
public:
    hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
    void split(PolygonId polygonId, PlaneId planeId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdConvexCellsTree2D
{
public:
    void splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                   PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut);

private:
    unsigned char m_pad0[0x18];
    hkcdPlanarGeometry* m_geometry;          // +0x18
    unsigned char m_pad1[0x08];
    PlaneId m_supportPlaneId;                // +0x28
    unsigned char m_pad2[0x04];
};

void hkcdConvexCellsTree2D::splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                                      PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut)
{
    hkcdPlanarGeometryPredicates::Orientation orientation = m_geometry->classify(cellId, splitPlaneId);

    switch (orientation)
    {
    case hkcdPlanarGeometryPredicates::ORIENTATION_INVALID:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = 0;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_INSIDE:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = cellId.m_value;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_OUTSIDE:
        insideCellIdOut.m_value = cellId.m_value;
        outsideCellIdOut.m_value = 0;
        break;
    default:
        m_geometry->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
        break;
    }
}
}   // namespace ns_hkcdConvexCellsTree2D_splitCell
