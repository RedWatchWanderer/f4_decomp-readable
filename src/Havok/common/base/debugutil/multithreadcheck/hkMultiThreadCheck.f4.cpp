// Functions of Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14175b1d0
namespace ns_hkMultiThreadCheck_markForWriteImpl {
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

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    void markForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b1d0
void hkMultiThreadCheck::markForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);

    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());

    // a write mark pushes a one bit
    m_markCount++;
    m_markBitStack = hkUint16((m_markBitStack << 1) | 1);
    if (m_threadId == hkUint32(UNMARKED))
    {
        m_threadId = threadId;
    }
}
}   // namespace ns_hkMultiThreadCheck_markForWriteImpl

// @f4 0x14175b240
namespace ns_hkMultiThreadCheck_isMarkedForWriteImpl {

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

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    bool isMarkedForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b240
bool hkMultiThreadCheck::isMarkedForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return true;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);
    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());
    if (m_threadId == threadId)
    {
        return true;
    }
    return false;
}
}   // namespace ns_hkMultiThreadCheck_isMarkedForWriteImpl

// @f4 0x14175b3b0
namespace ns_printStackTrace {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};
class hkStringBuf {
public:
    hkStringBuf(const char* s);
    int indexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int lastIndexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    void chompStart(int n);
    hkStringBuf& operator+=(const char* other);
    const char* cString() const { return m_string.m_data; }
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};
extern const char str_empty_3[];   // path separator string
void _printStackTrace(const char* text, void* context);

// src: PC_PDB_2019 0x14175b3b0
void _printStackTrace(const char* text, void* context) {
    hkStringBuf& out = *static_cast<hkStringBuf*>(context);
    hkStringBuf s(text);
    if (s.indexOf("Cannot find symbol") == -1) {
        int i = s.lastIndexOf(str_empty_3);
        if (i != -1)
            s.chompStart(i + 1);
        out += s.cString();
    }
}
}   // namespace ns_printStackTrace
