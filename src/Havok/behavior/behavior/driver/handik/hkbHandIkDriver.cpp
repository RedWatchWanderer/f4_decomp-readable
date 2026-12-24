// Functions of Havok/behavior/behavior/driver/handik/hkbHandIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187d000
namespace ns_hkbHandle_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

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

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void operator=(const hkbHandle& handle);

    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

// src: PC_PDB_2019 0x14187d000
void hkbHandle::operator=(const hkbHandle& handle)
{
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
}
}   // namespace ns_hkbHandle_operator_assign

// @f4 0x14187d0e0
namespace ns_hkbHandIkDriver_InternalHandData_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkbHandIkDriver_InternalHandData_dtor(void* object, uint32_t flags);

struct Worker
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData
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
    uint64_t unk50;
    void* unk58;
};

void* hkbHandIkDriver_InternalHandData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkbHandIkDriver_InternalHandData_dtor(object, flags);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((Worker*)tls->unk58)->unk10(object, 0xf0);
    }

    return object;
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_scalar_deleting_dtor

// @f4 0x14187d130
namespace ns_hkbHandIkDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkDriver_dtor(void* self);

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

hkObj* target(hkObj* self, uint32_t flags) {
    hkbHandIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkDriver_scalar_deleting_dtor

// @f4 0x14187d190
namespace ns_hkbHandle_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x14187d190)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    Heap* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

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

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    const hkRefObj* m_nameReg;

    void* hkbHandle_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkbHandle_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkbHandle_scalar_deleting_dtor

// @f4 0x14187d240
namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[240];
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

// src: PC_PDB_2019 0x0x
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
template class hkArrayBase<hkbHandIkDriver::InternalHandData>;
}   // namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clearAndDeallocate

// @f4 0x14187d2d0
namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_reserve {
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

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbHandIkDriver_InternalHandData_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_reserve

// @f4 0x14187d430
namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clear {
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
    // src: PC_PDB_2019 0x14187d430
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbHandIkDriver { struct InternalHandData
{
    ~InternalHandData();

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
};
}

template void hkArrayBase<hkbHandIkDriver::InternalHandData>::clear();
}   // namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clear

// @f4 0x14187d490
namespace ns_hkbHandle_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void addReference() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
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
    void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void clear();

    const hkLocalFrame*           m_frame;
    hkRefPtr<hkReferencedObject>  m_rigidBody;
    hkbCharacter*                 m_character;
    short                         m_animationBoneIndex;
};

// Resets the handle so it refers to nothing.
// src: PC_PDB_2019 0x14187d490
void hkbHandle::clear()
{
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
}
}   // namespace ns_hkbHandle_clear

// @f4 0x14187d500
namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriver {
// src: PC_PDB_2019 0x14187d500

class hkbHandIkDriver
{
public:
    struct InternalHandData
    {
        char bytes[0xf0];
        ~InternalHandData();
    };
};

class hkMemoryAllocator
{
public:
    virtual void* bufAllocate();
    virtual void bufRelease();
    virtual void* bufResize();
    virtual void* blockAllocate();
    virtual void blockFree(void* block, int numBytes);
};

struct hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    T* data = this->m_data;
    int i = this->m_size - 1;
    for (; i >= 0; i--)
    {
        data[i].~T();
    }
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriver

// @f4 0x14187d5d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkVector4f_normalize3IfNotZero {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14187d5d0

hkResult& normalize3IfNotZeroResult(hkVector4f& vector, hkResult& result)
{
    result = vector.normalize3IfNotZero();
    return result;
}
}   // namespace ns_hkVector4f_normalize3IfNotZero
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187d660
namespace ns_hkArray_setSize_hkbHandIkDriver {
class hkLocalFrame;
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
};

// src: PC_PDB_2019 0x14187d660
void hkArray_setSize_hkbHandIkDriver(hkArray<hkbHandIkDriver::InternalHandData> *self, int n) {
  self->setSize(n);
}
}   // namespace ns_hkArray_setSize_hkbHandIkDriver
