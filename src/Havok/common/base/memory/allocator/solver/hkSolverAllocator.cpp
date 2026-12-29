// Functions of Havok/common/base/memory/allocator/solver/hkSolverAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkSolverAllocator.h"

// @f4 0x141e207d0
namespace ns_hkSolverAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void v0();
};

class hkCriticalSection {
public:
    hkCriticalSection(int32_t spinCount = 0);
    uint64_t data[5];
};

struct hkSolverAllocatorElement {
    uint64_t unk00;
    uint64_t unk08;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    hkArrayBase(T* buf, int32_t capacity)
        : m_data(buf), m_size(0), m_capacityAndFlags(capacity | 0x80000000) {}
};

class hkSolverAllocator : public hkMemoryAllocator {
public:
    hkSolverAllocator();
    virtual void v0();

    char* m_bufferStart;
    char* m_bufferEnd;
    char* m_currentEnd;
    int32_t m_numAllocatedBlocks;
    uint32_t pad24;
    uint64_t m_peakUse;
    hkArrayBase<hkSolverAllocatorElement> m_freeElems;
    hkSolverAllocatorElement m_elemsBuf[64];
    hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141e207d0
hkSolverAllocator::hkSolverAllocator()
    : m_bufferStart(0)
    , m_bufferEnd(0)
    , m_currentEnd(0)
    , m_numAllocatedBlocks(0)
    , m_peakUse(0)
    , m_freeElems(m_elemsBuf, 64)
    , m_criticalSection(0) {
}
}   // namespace ns_hkSolverAllocator_ctor

// @f4 0x141e20830
namespace ns_hkSolverAllocator_setBuffer {
struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
	void enter() { EnterCriticalSection(&m_section); }
	void leave() { LeaveCriticalSection(&m_section); }

	CRITICAL_SECTION m_section;
};

class hkCriticalSectionLock
{
public:
	hkCriticalSectionLock(hkCriticalSection* section) : m_section(section) { m_section->enter(); }
	~hkCriticalSectionLock() { m_section->leave(); }

	hkCriticalSection* m_section;
};

struct hkArrayBase
{
	enum
	{
		CAPACITY_MASK = 0x3fffffff,
		FLAG_MASK = 0xc0000000,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};
};

template <typename T, int N>
class hkInplaceArray
{
public:
	void* operator new(size_t, void* p) { return p; }
	void operator delete(void*, void*) {}
	hkInplaceArray() : m_data(m_storage), m_size(0), m_capacityAndFlags(N | hkArrayBase::DONT_DEALLOCATE_FLAG) {}
	void reset()
	{
		m_size = 0;
		m_capacityAndFlags = N | hkArrayBase::DONT_DEALLOCATE_FLAG;
		m_data = m_storage;
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	T m_storage[N];
};

class hkSolverAllocator
{
public:
	struct Element
	{
		char* m_start;
		char* m_end;
	};

	virtual ~hkSolverAllocator();
	void setBuffer(void* vbuffer, int bufferSize);

	char* m_bufferStart;
	char* m_bufferEnd;
	char* m_currentEnd;
	int m_numAllocatedBytes;
	int m_peakUse;
	int m_elementSize;
	hkInplaceArray<Element, 64> m_freeElems;
	hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141e20830
void hkSolverAllocator::setBuffer(void* vbuffer, int bufferSize)
{
	hkCriticalSectionLock lock(&m_criticalSection);
	m_freeElems.reset();
	char* buffer = static_cast<char*>(vbuffer);
	if (!buffer)
	{
		bufferSize = 0;
	}
	m_currentEnd = m_bufferStart = buffer;
	m_bufferEnd = buffer + bufferSize;
	m_numAllocatedBytes = 0;
}
}   // namespace ns_hkSolverAllocator_setBuffer

// @f4 0x141e208c0
namespace ns_hkSolverAllocator_dtor {
extern "C" void* hkSolverAllocator_vftable;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);
extern "C" void hkMemoryAllocator_dtor(void* self);

extern "C" void hkSolverAllocator_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &hkSolverAllocator_vftable;
    DeleteCriticalSection(p + 0x440);
    hkMemoryAllocator_dtor(self);
}
}   // namespace ns_hkSolverAllocator_dtor

// @f4 0x141e20900
namespace ns_hkSolverAllocator_blockAlloc {
int hkSolverAllocator_allocate(void* object, uint32_t* size, bool flag);

int hkSolverAllocator_blockAlloc(void* object, uint32_t size)
{
    if (size != 0)
    {
        uint32_t aligned = (size + 0x7f) & 0xffffff80;
        return hkSolverAllocator_allocate(object, &aligned, true);
    }
    return 0;
}
}   // namespace ns_hkSolverAllocator_blockAlloc

// @f4 0x141e20940
namespace ns_hkSolverAllocator_blockFree {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkSolverAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* address, int size);
};

void hkSolverAllocator_blockFree(hkSolverAllocator* allocator, void* address, int size)
{
    if (address != nullptr && size != 0)
        allocator->unknown020(address, (size + 0x7f) & 0xffffff80);
}
}   // namespace ns_hkSolverAllocator_blockFree

// @f4 0x141e20970
namespace ns_hkSolverAllocator_bufAlloc {
void hkSolverAllocator_allocate(void*, void*, int);

void hkSolverAllocator_bufAlloc(void* apArg1, void* apArg2)
{
    hkSolverAllocator_allocate(apArg1, apArg2, 0);
}
}   // namespace ns_hkSolverAllocator_bufAlloc

// @f4 0x141e20980
namespace ns_hkSolverAllocator_bufFree {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

class hkCriticalSection {
  __declspec(align(8)) char m_section[40];

public:
  void enter() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
  void leave() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
};
class hkCriticalSectionLock {
  hkCriticalSection *m_section;

public:
  hkCriticalSectionLock(hkCriticalSection *section) : m_section(section) {
    section->enter();
  }
  ~hkCriticalSectionLock() { m_section->leave(); }
};

class hkSolverAllocator : public hkMemoryAllocator {
public:
  struct Element {
    char *m_start;
    int m_size;
    char *getEnd() { return m_start + m_size; }
  };
  char *m_bufferStart, *m_bufferEnd, *m_currentEnd;
  int m_numAllocatedBlocks;
  hk_size_t m_peakUse;
  hkArrayBase<Element> m_freeElems;
  Element m_elemsBuf[64];
  hkCriticalSection m_criticalSection;
  virtual void bufFree(void *data, int size);
};

// src: PC_PDB_2019 0x141e20980
void hkSolverAllocator::bufFree(void *data, int size) {
  char *start = static_cast<char *>(data);
  hkCriticalSectionLock lock(&m_criticalSection);
  --m_numAllocatedBlocks;
  if (start + size == m_currentEnd) {
    m_currentEnd -= size;
    while (m_freeElems.getSize() && m_freeElems.back().getEnd() == start) {
      m_currentEnd = m_freeElems.back().m_start;
      m_freeElems.popBack();
    }
  } else if (!m_freeElems.getSize()) {
    Element &e = *m_freeElems.expandByUnchecked(1);
    e.m_start = start;
    e.m_size = size;
  } else {
    int i = m_freeElems.getSize() - 1;
    while (i >= 0 && m_freeElems[i].m_start >= start)
      --i;
    if (i >= 0) {
      Element &previous = m_freeElems[i];
      if (previous.getEnd() == start) {
        previous.m_size += size;
        if (i < m_freeElems.getSize() - 1 &&
            start + size == m_freeElems[i + 1].m_start) {
          previous.m_size += m_freeElems[i + 1].m_size;
          m_freeElems.removeAtAndCopy(i + 1);
        }
        return;
      }
    }
    if (i < m_freeElems.getSize() - 1) {
      Element &next = m_freeElems[i + 1];
      if (next.m_start == start + size) {
        next.m_start = start;
        next.m_size += size;
        return;
      }
    }
    {
      Element e = {start, size};
      m_freeElems.expandByUnchecked(1);
      for (int j = m_freeElems.getSize() - 1; j > i + 1; --j)
        m_freeElems[j] = m_freeElems[j - 1];
      m_freeElems[i + 1] = e;
    }
  }
}
}   // namespace ns_hkSolverAllocator_bufFree

// @f4 0x141e20bc0
namespace ns_hkSolverAllocator_canAllocSingleBlock {

// Solver-side allocator: a fixed buffer carved into blocks.
class hkSolverAllocator : public hkMemoryAllocator
{
public:
    bool canAllocSingleBlock(int numBytes);

private:
    char* m_bufferStart;          // +8
    char* m_bufferEnd;            // +16
    char* m_currentEnd;           // +24
    int m_numAllocatedBlocks;     // +32
};

// src: PC_PDB_2019 0x141e20bc0
bool hkSolverAllocator::canAllocSingleBlock(int numBytes)
{
    return numBytes <= (int)(m_bufferEnd - m_bufferStart);
}
}   // namespace ns_hkSolverAllocator_canAllocSingleBlock

// @f4 0x141e20be0
namespace ns_hkSolverAllocator_getMemoryStatistics {
void hkSolverAllocator_getMemoryStatistics(int64_t self,int64_t *u)
{
  *u = *(int64_t *)&((fields::hkSolverAllocator *)self)->m_bufferEnd - *(int64_t *)&((fields::hkSolverAllocator *)self)->m_bufferStart;
  u[3] = *(int64_t *)&((fields::hkSolverAllocator *)self)->m_bufferEnd - *(int64_t *)&((fields::hkSolverAllocator *)self)->m_currentEnd;
  u[1] = *(int64_t *)&((fields::hkSolverAllocator *)self)->m_currentEnd - *(int64_t *)&((fields::hkSolverAllocator *)self)->m_bufferStart;
  u[2] = *(int64_t *)&((fields::hkSolverAllocator *)self)->m_peakUse;
  return;
}
}   // namespace ns_hkSolverAllocator_getMemoryStatistics

// @f4 0x141e20c20
namespace ns_hkSolverAllocator_resetPeakMemoryStatistics {
struct BufferState
{
    uint64_t unk00;
    uint64_t begin;
    uint64_t unk10;
    uint64_t end;
    uint64_t unk20;
    uint64_t length;
};

void hkSolverAllocator_resetPeakMemoryStatistics(BufferState* state)
{
    state->length = state->end - state->begin;
}
}   // namespace ns_hkSolverAllocator_resetPeakMemoryStatistics

// @f4 0x141e20c40
namespace ns_hkSolverAllocator_allocate {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// Havok 2014.1 hkSolverAllocator.h
class hkSolverAllocator : public hkMemoryAllocator
{
public:
    hkSolverAllocator();
    void setBuffer(void* buffer, int bufferSize);
    virtual ~hkSolverAllocator();

    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int num);

    bool canAllocSingleBlock(int numBytes);

    struct Element
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        char* getEnd() { return m_start + m_size; }
        char* m_start;
        int m_size;
    };

    int getBufferSize() const { return int(m_bufferEnd - m_bufferStart); }

    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
    virtual int getAllocatedSize(const void* obj, int nbytes) const { return nbytes; }

    virtual void resetPeakMemoryStatistics();

public:
    char* m_bufferStart;
    char* m_bufferEnd;
    char* m_currentEnd;
    int m_numAllocatedBlocks;
    hk_size_t m_peakUse;

    hkArrayBase<Element> m_freeElems;
    Element m_elemsBuf[64];
    mutable hkCriticalSection m_criticalSection;

private:
    void* allocate(int& numBytesIn, bool useExactSize);
};

// src: PC_PDB_2019 0x141e20c40
void* hkSolverAllocator::allocate(int& numBytesIn, bool useExactSize)
{
    hkCriticalSectionLock lock(&m_criticalSection);
    const int numBytes = numBytesIn;
    int bestSize = 0x7ffffff;
    int bestIndex = -1;
    if (m_numAllocatedBlocks + 1 >= 2 * m_freeElems.getCapacity() - m_freeElems.getSize())
    {
        return 0;
    }

    for (int i = m_freeElems.getSize() - 1; i >= 0; i--)
    {
        int size = m_freeElems[i].m_size;
        if (size >= numBytes && size < bestSize)
        {
            bestSize = size;
            bestIndex = i;
        }
    }

    char* result;
    if (bestIndex >= 0)
    {
        Element& e = m_freeElems[bestIndex];
        result = e.m_start;
        if ((useExactSize && bestSize != numBytes) || (2 * bestSize > 3 * numBytes && numBytes > 1024))
        {
            e.m_size -= numBytes;
            e.m_start = result + numBytes;
        }
        else
        {
            numBytesIn = m_freeElems[bestIndex].m_size;
            m_freeElems.removeAtAndCopy(bestIndex);
        }
    }
    else
    {
        if (int(m_bufferEnd - m_currentEnd) < numBytes)
        {
            return 0;
        }
        result = m_currentEnd;
        m_currentEnd = result + numBytes;
        numBytesIn = numBytes;
    }

    m_numAllocatedBlocks++;
    hk_size_t use = m_currentEnd - m_bufferStart;
    if (use > m_peakUse)
    {
        m_peakUse = use;
    }
    return result;
}
}   // namespace ns_hkSolverAllocator_allocate

// @f4 0x141e20e30
namespace ns_hkSolverAllocator_scalar_deleting_dtor {
void hkSolverAllocator_dtor(void*);

void* hkSolverAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkSolverAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkSolverAllocator_scalar_deleting_dtor

// @f4 0x141e20ea0
namespace ns_hkSolverAllocator_getAllocatedSize {
// Returns the third integer argument.
int hkSolverAllocator_getAllocatedSize(int a, int b, int c) {
    return c;
}
}   // namespace ns_hkSolverAllocator_getAllocatedSize

// @f4 0x141e20eb0
namespace ns_hkArrayBase_hkSolverAllocator_Element_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hkSolverAllocator_Element_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkSolverAllocator_Element_getCapacity

// @f4 0x141e20ec0
namespace ns_hkSolverAllocator_Element_getEnd {
class hkSolverAllocator
{
public:
    struct Element
    {
        char* m_start;
        int m_size;

        char* getEnd();
    };
};

// One past the last byte of the element's block.
// src: PC_PDB_2019 0x141e20ec0
char* hkSolverAllocator::Element::getEnd()
{
    return m_start + m_size;
}
}   // namespace ns_hkSolverAllocator_Element_getEnd

// @f4 0x141e20ed0
namespace ns_hkArrayBase_hkSolverAllocator_Element_getSize {
namespace hkSolverAllocator {
struct Element {
    int unk00;
};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int popBack(int numToRemove);
};

template <typename T>
int hkArrayBase<T>::popBack(int numToRemove) {
    return m_size;
}

// src: PC_PDB_2019 0x141e20ed0
template int hkArrayBase<hkSolverAllocator::Element>::popBack(int numToRemove);
}   // namespace ns_hkArrayBase_hkSolverAllocator_Element_getSize

// @f4 0x141e20ee0
namespace ns_hkArrayBase_hkSolverAllocator_Element_popBack {
namespace hkSolverAllocator
{
    struct Element
    {
        int value;
    };
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141e20ee0
template <typename T>
void hkArrayBase<T>::popBack(int numToRemove)
{
    m_size -= numToRemove;
}

template class hkArrayBase<hkSolverAllocator::Element>;
}   // namespace ns_hkArrayBase_hkSolverAllocator_Element_popBack

// @f4 0x141e20ef0
namespace ns_hkArrayBase_hkSolverAllocator_Element_removeAtAndCopy {
namespace hkMemUtil
{
    // Copies forward in 8-byte words; safe for overlapping ranges when dst is below src.
    inline void memCpy8(void* dst, const void* src, int nbytes)
    {
        int64_t* d = (int64_t*)dst;
        const int64_t* s = (const int64_t*)src;
        for (int i = 0, j = 0; i < nbytes; i += sizeof(int64_t), j++)
            d[j] = s[j];
    }
}

class hkSolverAllocator
{
public:
    struct Element
    {
        int64_t m_start;
        int64_t m_size;
    };
};

template <typename T>
class hkArrayBase
{
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e20ef0
template <>
void hkArrayBase<hkSolverAllocator::Element>::removeAtAndCopy(int index)
{
    m_size--;
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * sizeof(hkSolverAllocator::Element));
}
}   // namespace ns_hkArrayBase_hkSolverAllocator_Element_removeAtAndCopy

// @f4 0x141e20f40
namespace ns_hkArrayBase_hkSolverAllocator_Element_setDataUserFree {
struct HkSolverAllocatorElement
{
    char* m_start; // 0x00
    int m_size;    // 0x08
};

class HkArrayBaseElement
{
public:
    HkSolverAllocatorElement* m_data; // 0x00
    int m_size;                       // 0x08
    int m_capacityAndFlags;           // 0x0c
};

// src: PC_PDB_2019 0x141e20f40
void hkArrayBase_hkSolverAllocator_Element_setDataUserFree(HkArrayBaseElement* apThis, HkSolverAllocatorElement* apPtr, int aiSize, int aiCapacity)
{
    apThis->m_data = apPtr;
    apThis->m_size = aiSize;
    apThis->m_capacityAndFlags = aiCapacity | static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkSolverAllocator_Element_setDataUserFree
