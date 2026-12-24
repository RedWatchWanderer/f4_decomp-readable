// Functions of Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eef010
namespace ns_hkbManualSelectorTransitionEffect_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbManualSelectorTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbManualSelectorTransitionEffect_operator_delete

// @f4 0x141eef060
namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141eef060
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_operator_assign

// @f4 0x141eef130
namespace ns_hkbManualSelectorTransitionEffect_scalar_deleting_dtor {
// Destructor and deletion of one manual-selector transition effect: the
// effect is released and its block returned to the thread's scrap memory.

// Windows thread-local storage, and the slot the engine's thread state lives in.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

// Memory router the engine allocates and frees through.
class hkMemoryRouter
{
public:
    virtual ~hkMemoryRouter();
    virtual void* Allocate(int numBytes);
    virtual void Deallocate(void* p, int numBytes);
};

// Header every reference-counted Havok object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

class hkbManualSelectorTransitionEffect : public hkReferencedObject
{
public:
    virtual ~hkbManualSelectorTransitionEffect();

    // Block size the allocator reserves for one effect.
    static const unsigned int kBlockSize = 232;
};

// src: PC_PDB_2019 0x141eef130
void* hkbManualSelectorTransitionEffect_scalar_deleting_dtor(hkbManualSelectorTransitionEffect* pThis, unsigned int flags)
{
    pThis->hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect();

    if (flags & 1)
    {
        unsigned int size = hkbManualSelectorTransitionEffect::kBlockSize;
        if (pThis->m_memSizeAndFlags != 0xffff)
            size = pThis->m_memSizeAndFlags;

        void* pThreadState = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter* pRouter = *(hkMemoryRouter**)((char*)pThreadState + 0x58);
        pRouter->Deallocate(pThis, size);
    }
    return pThis;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_scalar_deleting_dtor

// @f4 0x141eef190
namespace ns_hkArrayBase_hkbTransitionEffect_clearAndDeallocate {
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

void hkArrayBase_hkbTransitionEffect_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkbTransitionEffect_clearAndDeallocate

// @f4 0x141eef1f0
namespace ns_hkbManualSelectorTransitionEffect_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbManualSelectorTransitionEffect_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_canRecycleOutput

// @f4 0x141eef200
namespace ns_hkArrayBase_hkbTransitionEffect_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkbTransitionEffect_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkbTransitionEffect_clear

// @f4 0x141eef210
namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141eef210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141eef2a0
namespace ns_hkArrayBase_hkbTransitionEffect_copyFromArray {
// src: PC_PDB_2019 0x141eef2a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbTransitionEffect_copyFromArray
