// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141885030
namespace ns_hknpEaseConstraintsAction_operator_delete {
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

void hknpEaseConstraintsAction_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpEaseConstraintsAction_operator_delete

// @f4 0x141885120
namespace ns_hknpEaseConstraintsAction_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEaseConstraintsAction_dtor(void* self);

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
    hknpEaseConstraintsAction_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpEaseConstraintsAction_scalar_deleting_dtor

// @f4 0x141885180
namespace ns_hkArrayBase_float_expandBy {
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
    // src: PC_PDB_2019 0x141885180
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


template float* hkArrayBase<float>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_float_expandBy

// @f4 0x1418851f0
namespace ns_hkArray_float_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_float_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_float_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_float_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_expandBy

// @f4 0x141885260
namespace ns_hknpArrayAction_getBodies {
// Havok physics action types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141885260

struct hknpBodyId
{
    unsigned int m_value; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacityAndFlags; // 0x0c
};

class hknpAction
{
public:
    virtual ~hknpAction();

private:
    void* m_reserved[2]; // 0x08
};

class hknpArrayAction : public hknpAction
{
public:
    virtual void getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const;

private:
    hkArray<hknpBodyId> m_bodyIds; // 0x18
};

void hknpArrayAction::getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = (const hknpBodyId*)m_bodyIds.m_data;
    numBodiesOut = m_bodyIds.m_size;
}
}   // namespace ns_hknpArrayAction_getBodies

// @f4 0x141885270
namespace ns_hknpArrayAction_removeBody {
struct hknpBodyId
{
	unsigned int unk00;
};

struct BodyIdArray_hy73
{
	hknpBodyId* m_data;
	int m_size;

	int indexOf(hknpBodyId id) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i].unk00 == id.unk00)
				return i;
		}
		return -1;
	}
};

struct hknpArrayAction
{
	void* unk00;
	void* unk08;
	void* unk10;
	BodyIdArray_hy73 m_bodyIds;

	void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141885270
void hknpArrayAction::removeBody(hknpBodyId bodyId)
{
	for (;;)
	{
		int i = m_bodyIds.indexOf(bodyId);
		if (i == -1)
			return;
		m_bodyIds.m_data[i].unk00 = 0x7fffffff;
	}
}
}   // namespace ns_hknpArrayAction_removeBody
