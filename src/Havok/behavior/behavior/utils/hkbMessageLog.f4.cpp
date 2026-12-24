// Functions of Havok/behavior/behavior/utils/hkbMessageLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f2b0f0
namespace ns_hkbMessageLog_addMessage {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkStringPtr {
public:
    hkStringPtr(const char* string) throw();
    hkStringPtr(const hkStringPtr& other) throw();
    ~hkStringPtr() throw();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
};

class hkbMessageLog
{
public:
    int getNumMessages();
    void addMessage(const char* msg);

    hkArray<hkStringPtr, hkContainerHeapAllocator>* m_messages;
    int m_maxMessages;
};

// src: PC_PDB_2019 0x141f2b0f0
void hkbMessageLog::addMessage(const char* msg)
{
    if (getNumMessages() < m_maxMessages)
    {
        hkStringPtr str(msg);
        m_messages->pushBack(str);
    }
}
}   // namespace ns_hkbMessageLog_addMessage
