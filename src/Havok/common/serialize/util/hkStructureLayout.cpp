// Functions of Havok/common/serialize/util/hkStructureLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417fa0a0
namespace ns_hkStructureLayout_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int hkStructureLayout_HostLayoutRules;

Object* hkStructureLayout_ctor(Object* apArg1)
{
    apArg1->m0 = hkStructureLayout_HostLayoutRules;
    return apArg1;
}
}   // namespace ns_hkStructureLayout_ctor

// @f4 0x1417fa0c0
namespace ns_hkStructureLayout_ctor_LayoutRules {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* hkStructureLayout_ctor_LayoutRules(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace ns_hkStructureLayout_ctor_LayoutRules

// @f4 0x1417fa0d0
namespace ns_hkStructureLayout_computeMemberOffsetsInplace {
// src: PC_PDB_2019 0x1417fa0d0 (declaration types; members are read and written at byte offsets)

uint8_t* hkMapBase_findKey_uint64(uint8_t*, uint64_t);
void retargetClassInplace(uint8_t*, uint8_t*, uint8_t*, uint32_t);

void hkStructureLayout_computeMemberOffsetsInplace(uint8_t* self, uint8_t* a1, uint8_t* a2, uint32_t a3)
{
    uint8_t* r0;
    r0 = hkMapBase_findKey_uint64(a2, (uint64_t)a1);
    if (((int32_t)r0 > (int32_t)*(uint32_t*)(a2 + 0xc))) {
        retargetClassInplace(a1, self, a2, a3);
    }
}
}   // namespace ns_hkStructureLayout_computeMemberOffsetsInplace

// @f4 0x1417fa330
namespace ns_getLayoutAlignment {
// src: Havok SDK (hkClass.h)
class hkClass {
public:
    int getNumMembers() const;
    const hkClassMember& getMember(int memberIndex) const;
};

const hkClass& hkClassMember_getStructClass(const hkClassMember& member);   // hkClassMember::getStructClass

// The alignment a member needs in a layout whose pointers are bytesInPointer bytes wide.
// src: PC_PDB_2019 0x1417fa330
int getLayoutAlignment(const hkClassMember& member, hkClassMember::Type memType, int bytesInPointer)
{
    int align = -1;
    switch (memType) {
    case hkClassMember::TYPE_VOID:
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
    case hkClassMember::TYPE_RELARRAY:
        align = member.getAlignment();
        break;
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_CSTRING:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_STRINGPTR:
        align = bytesInPointer;
        break;
    case hkClassMember::TYPE_ZERO:
        align = getLayoutAlignment(member, member.getSubType(), bytesInPointer);
        break;
    case hkClassMember::TYPE_STRUCT: {
        align = 1;
        const hkClass& k = hkClassMember_getStructClass(member);
        for (int i = 0; i < k.getNumMembers(); ++i) {
            const hkClassMember& m = k.getMember(i);
            int a = getLayoutAlignment(m, m.getType(), bytesInPointer);
            if (a > align)
                align = a;
        }
        break;
    }
    case hkClassMember::TYPE_INPLACEARRAY:
    default:
        break;
    }

    int forced = member.getFlags().get(hkClassMember::ALIGN_8 | hkClassMember::ALIGN_16 | hkClassMember::ALIGN_32);
    if (forced) {
        int a = forced == hkClassMember::ALIGN_32 ? 32 : (forced == hkClassMember::ALIGN_16 ? 16 : 8);
        if (a > align)
            align = a;
    }
    return align;
}
}   // namespace ns_getLayoutAlignment

// @f4 0x1417fa4a0
namespace ns_s_setOffset {
struct Obj
{
    char pad[30];
    short f;
};

void s_setOffset(Obj* p, short v)
{
    p->f = v;
}
}   // namespace ns_s_setOffset

// @f4 0x1417fa8b0
namespace ns_hkArray_hkClass_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417fa8b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkClass_hkContainerTempAllocator_dtor

// @f4 0x1417fa930
namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkStructureLayout {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkClass_clearAndDeallocate_hkStructureLayout(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkStructureLayout

// @f4 0x1417fa990
namespace ns_hkArrayBase_hkClass_insertAt_hkStructureLayout {
// src: PC_PDB_2019 0x1417fa990
// hkArrayBase<hkClass*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

class hkClass;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkClass*>::_insertAt(hkMemoryAllocator& alloc, int i, hkClass* const& t);
}   // namespace ns_hkArrayBase_hkClass_insertAt_hkStructureLayout

// @f4 0x1417fa9b0
namespace ns_hkArrayBase_hkClass_insertAt_hkStructureLayout_2 {
// src: PC_PDB_2019 0x1417fa9b0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;
class hkClass;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    hkClass** m_data;       // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void hkArrayBase_hkClass_spliceInto(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          hkClass* const* t, int count);

// Inserts a run of elements at an index: the run is spliced in at the front.
void hkArrayBase_hkClass_insertAt(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, hkClass* const* t, int count)
{
    hkArrayBase_hkClass_spliceInto(pArray, alloc, i, 0, t, count);
}
}   // namespace ns_hkArrayBase_hkClass_insertAt_hkStructureLayout_2

// @f4 0x1417fa9d0
namespace ns_hkArrayBase_hkClass_reserve_hkStructureLayout {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkClass_reserve_hkStructureLayout(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkClass_reserve_hkStructureLayout

// @f4 0x1417faa20
namespace ns_hkArrayBase_hkClass_spliceInto {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1417faa20
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkClass;

template void hkArrayBase<hkClass*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkClass* const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkClass_spliceInto

// @f4 0x1417fab00
namespace ns_hkArray_hkClass_hkContainerTempAllocator_clearAndDeallocate {
class hkClass;

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417fab00
template <>
void hkArray<hkClass*, hkContainerTempAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace ns_hkArray_hkClass_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417faba0
namespace ns_hkPointerMap_hkClass_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_hkClass_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_hkClass_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417fac10
namespace ns_hkArray_hkClass_hkContainerTempAllocator_reserve {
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
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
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
class hkClass;

// src: PC_PDB_2019 0x1417fac10
template <>
hkResult hkArray<hkClass*, hkContainerTempAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace ns_hkArray_hkClass_hkContainerTempAllocator_reserve

// @f4 0x142ae1e70
namespace ns_init_hkStructureLayout_HostLayoutRules {
extern int32_t endianChecker;
extern bool    hkStructureLayout_HostLayoutRules_m_littleEndian;

// Static initialiser: whether the configured mode is 1.
void init_hkStructureLayout_HostLayoutRules()
{
    hkStructureLayout_HostLayoutRules_m_littleEndian = endianChecker == 1;
}
}   // namespace ns_init_hkStructureLayout_HostLayoutRules
