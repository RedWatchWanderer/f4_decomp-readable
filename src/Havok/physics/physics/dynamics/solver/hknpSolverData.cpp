// Functions of Havok/physics/physics/dynamics/solver/hknpSolverData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418f6090
namespace ns_hknpSolverData_ThreadData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_ThreadData_dtor(void* self);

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
    hknpSolverData_ThreadData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x500);
    }
    return self;
}
}   // namespace ns_hknpSolverData_ThreadData_scalar_deleting_dtor

// @f4 0x1418f60e0
namespace ns_hknpSingleThreadedSolverData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_dtor(void* self);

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
    hknpSolverData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x160);
    }
    return self;
}
}   // namespace ns_hknpSingleThreadedSolverData_scalar_deleting_dtor

// @f4 0x1418f6130
namespace ns_hknpSolverData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_dtor(void* self);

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
    hknpSolverData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x160);
    }
    return self;
}
}   // namespace ns_hknpSolverData_scalar_deleting_dtor

// @f4 0x1418f6180
namespace ns_hkArrayBase_hknpSolverData_ThreadData_clearAndDeallocate {
// src: PC_PDB_2019 0x1418f6180
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418f6180
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hknpSolverData::ThreadData>;
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_clearAndDeallocate

// @f4 0x1418f6210
namespace ns_hkArrayBase_hknpCsAtomJacRange_clearAndDeallocate {
class hknpCsAtomJacRange;

class hkMemoryAllocator
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpCsAtomJacRange>
{
public:
    hknpCsAtomJacRange* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418f6210
void hkArrayBase<hknpCsAtomJacRange>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    int capacityAndFlags = m_capacityAndFlags;
    m_size = 0;
    if (capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (capacityAndFlags & 0x3fffffff) * 64);
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_clearAndDeallocate

// @f4 0x1418f6270
namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpSolverData {
// src: PC_PDB_2019 0x1418f6270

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpSolverData

// @f4 0x1418f62c0
namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData

// @f4 0x1418f6390
namespace ns_hkArrayBase_hknpSolverData_ThreadData_reserve {
struct HashSlot_1418f6390
{
    uint32_t value;
};

struct HashTable_1418f6390
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1418f6390* slot, void* key, HashTable_1418f6390* table, int capacity, int mode);

HashSlot_1418f6390* hkArrayBase_hknpSolverData_ThreadData_reserve(HashTable_1418f6390* table, HashSlot_1418f6390* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x500);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_reserve

// @f4 0x1418f63e0
namespace ns_hkArrayBase_hknpCsAtomJacRange_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f63e0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_reserve

// @f4 0x1418f6430
namespace ns_hkArrayBase_hknpCsContactJacRange_reserve {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f6430
{
    uint32_t value;
};

struct HashTable_1418f6430
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f6430* hkArrayBase_hknpCsContactJacRange_reserve(HashTable_1418f6430* table, HashSlot_1418f6430* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_reserve

// @f4 0x1418f65f0
namespace ns_hkArrayBase_hknpCsAtomJacRange_setSize {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1418f65f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

// A constraint-solver Jacobian range (64 bytes): a linked block-stream range plus solver data.
class hknpConstraintSolverJacobianRange2 : public hkBlockStreamBase::LinkedRange
{
public:
    hknpConstraintSolverJacobianRange2() : m_solverId(1), unk3c(0) {}

    unsigned char m_solverId;
    unsigned char unk21;
    unsigned short unk22;
    unsigned int  unk24;
    uint64_t      unk28;
    uint64_t      unk30;
    unsigned int  unk38;
    unsigned int  unk3c;
};

class hknpCsAtomJacRange : public hknpConstraintSolverJacobianRange2
{
};

template void hkArrayBase<hknpCsAtomJacRange>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_setSize

// @f4 0x1418f6720
namespace ns_hkArrayBase_hknpSolverData_ThreadData_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1418f6720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpSolverData { struct ThreadData
{
    ~ThreadData();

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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
};
}

template void hkArrayBase<hknpSolverData::ThreadData>::clear();
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_clear

// @f4 0x1418f67a0
namespace ns_hkArray_clearAndDeallocate_hknpSolverData {
// src: PC_PDB_2019 0x1418f67a0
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

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418f67a0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolverData::ThreadData, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverData

// @f4 0x1418f6830
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f6830)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418f6890
namespace ns_hkArray_clearAndDeallocate_hknpSolverData_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f6890)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverData_2

// @f4 0x1418f6970
namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2

// @f4 0x1418f6be0
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpCsAtomJacRange
{
    int m_a;
    int m_b;
    int m_c;
    int m_offsetC;
    unsigned __int64 m_offset10;
    unsigned char m_pad18[8];
    unsigned char m_offset20;
    unsigned char m_pad21[27];
    int m_offset3C;

    hknpCsAtomJacRange()
        : m_offsetC(0), m_offset10(0), m_offset20(1), m_offset3C(0)
    {
    }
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
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418f6be0
template <>
void hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hknpCsAtomJacRange));
    }
    int count = size - m_size;
    hknpCsAtomJacRange* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hknpCsAtomJacRange();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_setSize

// @f4 0x1418f6c70
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

// The first two initialized fields of hknpCsContactJacRange form a packed
// sub-record: a 32-bit range field followed by a 64-bit range field at +4.
#pragma pack(push, 4)
struct hknpCsJacRange
{
    int m_first;
    unsigned __int64 m_second;

    hknpCsJacRange() : m_first(0), m_second(0) {}
};
#pragma pack(pop)

struct hknpCsContactJacRange
{
    int m_a;
    int m_b;
    int m_c;
    hknpCsJacRange m_range;
    unsigned char m_pad18[8];
    unsigned char m_offset20;
    unsigned char m_pad21[27];
    int m_offset3C;
    int m_offset40;
    int m_offset44;
    unsigned char m_pad48[8];

    hknpCsContactJacRange()
        : m_offset20(0), m_offset3C(0), m_offset40(0), m_offset44(0)
    {
    }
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
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418f6c70
template <>
void hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hknpCsContactJacRange));
    }
    int count = size - m_size;
    hknpCsContactJacRange* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hknpCsContactJacRange();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_setSize

// @f4 0x1418f6d10
namespace ns_hknpGrid_hknpCsAtomJacRange_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    int32_t iEnum;
    hkResult(int32_t aiEnum) : iEnum(aiEnum) {}
};

hkResult hkArrayUtil_reserve(hkMemoryAllocator& arAlloc, void* apArray, int32_t aiCapacity, int32_t aiElemSize);

struct hknpCsAtomJacRange {
    void* pBlock;          // 0x00
    int32_t iCount;        // 0x08
    int32_t iTotal;        // 0x0c
    void* pBodyData;       // 0x10
    void* pBodyOther;      // 0x18
    uint8_t ucFlag;        // 0x20
    uint8_t ucPad21[0x1b]; // 0x21
    int32_t iLast;         // 0x3c

    hknpCsAtomJacRange()
        : iTotal(0), pBodyData(0), ucFlag(1), iLast(0) {}

    void Clear() {
        pBlock = 0;
        iTotal = 0;
        pBodyData = 0;
    }
};

template <class T>
inline void ConstructArray(T* apBase, int32_t aiCount) {
    for (int32_t i = 0; i < aiCount; ++i) {
        new (apBase + i) T();
    }
}

struct RangeArray {
    hknpCsAtomJacRange* pData;
    int32_t iSize;
    int32_t iCapacityAndFlags;

    void Reserve(int32_t aiMinCapacity) {
        int32_t iCap = iCapacityAndFlags & 0x3fffffff;
        if (iCap < aiMinCapacity) {
            int32_t iDouble = iCap * 2;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, aiMinCapacity < iDouble ? iDouble : aiMinCapacity, sizeof(hknpCsAtomJacRange));
        }
    }

    void SetSize(int32_t aiNewSize) {
        Reserve(aiNewSize);
        ConstructArray(pData + iSize, aiNewSize - iSize);
        iSize = aiNewSize;
    }
};

struct hknpGridRanges {
    RangeArray kEntries;

    void hknpGrid_hknpCsAtomJacRange_setSize(int32_t aiSize);
};

void hknpGridRanges::hknpGrid_hknpCsAtomJacRange_setSize(int32_t aiSize) {
    kEntries.Reserve(aiSize);
    ConstructArray(kEntries.pData + kEntries.iSize, aiSize - kEntries.iSize);
    kEntries.iSize = aiSize;
    for (int32_t i = 0; i < kEntries.iSize; ++i) {
        kEntries.pData[i].Clear();
    }
}
}   // namespace ns_hknpGrid_hknpCsAtomJacRange_setSize

// @f4 0x1418f6dd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpGrid_hknpCsContactJacRange_setSize {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setSize@?$hknpGrid@VhknpCsContactJacRange@@@@QEAAXH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Solver/hknpSolverData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hknpGrid;
template<class T0> class hkBlockStream;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	void setSize(int size);
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
		SolveStateInfo() throw() : totalBytes(0), maxNumPoints(0) {}
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
		Range() throw() : m_numElements(0) {}
	};
}
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		LinkedRange() throw() : m_next(0) {}
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	hknpCsJacRange() throw() : m_solverId(0) {}
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned int m_numElementsAndBytesUsed;
		int m_blockIndexInStream;
		hkBlockStreamBase::Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		hkBlockStreamBase::Stream* m_blockStream;
		unsigned char m_data[4064];
	};
}
void hknpGrid<hknpCsContactJacRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        hknpCsContactJacRange& e = m_entries[i];
        e.m_startBlock = 0;
        e.m_numElements = 0;
        e.m_next = 0;
    }
}
}   // namespace ns_hknpGrid_hknpCsContactJacRange_setSize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
