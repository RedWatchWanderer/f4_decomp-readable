// Functions of Havok/common/base/system/stacktracer/hkStackTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1418e5010
namespace ns_hkStackTracer_scalar_deleting_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStackTracer_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Reporter* reporter;
};

void* hkStackTracer_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStackTracer_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkStackTracer_scalar_deleting_dtor

// @f4 0x1418e5060
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_clearAndDeallocate {
// src: PC_PDB_2019 0x1418e5060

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
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_clearAndDeallocate

// @f4 0x1418e50b0
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_expandOne {
// src: PC_PDB_2019 0x1418e50b0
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

namespace hkStackTracer
{
	namespace CallTree
	{
		struct Node
		{
			char m_pad[24];
		};
	}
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

// src: PC_PDB_2019 0x1418e50b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkStackTracer::CallTree::Node>;
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_expandOne

// @f4 0x1418e5100
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_insertAt {
// src: PC_PDB_2019 0x1418e5100
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;

namespace hkStackTracer
{
class CallTree
{
public:
    struct Node;
};
} // namespace hkStackTracer

typedef hkStackTracer::CallTree::Node CallTreeNode;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    CallTreeNode* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void hkArrayBase_hkStackTracer_CallTree_Node_spliceInto(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          CallTreeNode const* t, int count);

// Inserts a run of nodes at an index: the run is spliced in at the front.
void hkArrayBase_hkStackTracer_CallTree_Node_insertAt(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, CallTreeNode const* t,
                   int count)
{
    hkArrayBase_hkStackTracer_CallTree_Node_spliceInto(pArray, alloc, i, 0, t, count);
}
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_insertAt

// @f4 0x1418e5120
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_reserve {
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

HashSlot* hkArrayBase_hkStackTracer_CallTree_Node_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_reserve

// @f4 0x1418e5180
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_spliceInto {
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
    // src: PC_PDB_2019 0x1418e5180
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

namespace hkStackTracer { namespace CallTree {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} }

template void hkArrayBase<hkStackTracer::CallTree::Node>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkStackTracer::CallTree::Node const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_spliceInto

// @f4 0x1418e52a0
namespace ns_hkStackTracerImpl_ensureInitialized {
typedef uint64_t vfunc_t(...);

class hkStackTracerImpl;
class hkStackTracerImpl {
public:
    void ensureInitialized();
};

extern uint8_t * hkStackTracerDbghelpPath;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) vfunc_t * __stdcall GetProcAddress(uint8_t *, char *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall LoadLibraryA(char *);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(char *);

// src: PC_PDB_2019 0x1418e52a0
void hkStackTracerImpl::ensureInitialized()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t * v2;
    vfunc_t * v3;
    uint8_t * v4;

    if (self[0x2a] == (uint8_t)0x0) {
        EnterCriticalSection((uint8_t *)self);
        if (self[0x2a] == (uint8_t)0x0) {
            v2 = LoadLibraryA((char *)(hkStackTracerDbghelpPath));
            *(uint8_t * *)(self + 0x30) = v2;
            if (v2 == (uint8_t *)0x0) {
                OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load dbghelp.dll\r\n");
            }
            if (*(int64_t *)(self + 0x30) != 0) {
                v2 = LoadLibraryA("kernel32.dll");
                *(uint8_t * *)(self + 0x38) = v2;
                if (v2 == (uint8_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load kernel32.dll\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymInitialize");
                *(vfunc_t * *)(self + 0x40) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymRefreshModuleList");
                *(vfunc_t * *)(self + 0x48) = v3;
                if (v3 == (vfunc_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: Could not load symbol SymRefreshModuleList from dbghelp.dll, version too old, but will continue without it.\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetOptions");
                *(vfunc_t * *)(self + 0x50) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymSetOptions");
                *(vfunc_t * *)(self + 0x58) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFromAddr");
                *(vfunc_t * *)(self + 0x60) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"StackWalk64");
                *(vfunc_t * *)(self + 0x68) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFunctionTableAccess64");
                *(vfunc_t * *)(self + 0x70) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetModuleBase64");
                *(vfunc_t * *)(self + 0x78) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetLineFromAddr64");
                *(vfunc_t * *)(self + 0x80) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureContext");
                *(vfunc_t * *)(self + 0x88) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureStackBackTrace");
                *(vfunc_t * *)(self + 0x90) = v3;
                if (self[0x29] != (uint8_t)0x0) {
                    v1 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(self + 0x50)))());
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x58)))(v1 | 0x80000014);
                    v4 = GetCurrentProcess();
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x40)))(v4,0,1);
                }
                self[0x2a] = (uint8_t)0x1;
            }
        }

        LeaveCriticalSection((uint8_t *)self);
        return;
    }
    return;
}
}   // namespace ns_hkStackTracerImpl_ensureInitialized

// @f4 0x142ae3070
namespace ns_init_stackTracerWin32DataBuf {
extern unsigned char stackTracerWin32DataBuf[];
extern bool stackTracerWin32DataBuf_m_lockInitialized;

void atexit_atonexit(void (*)());
void atexit_stackTracerWin32DataBuf();
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void init_stackTracerWin32DataBuf()
{
    InitializeCriticalSection(stackTracerWin32DataBuf);
    stackTracerWin32DataBuf_m_lockInitialized = true;
    atexit_atonexit(atexit_stackTracerWin32DataBuf);
}
}   // namespace ns_init_stackTracerWin32DataBuf
