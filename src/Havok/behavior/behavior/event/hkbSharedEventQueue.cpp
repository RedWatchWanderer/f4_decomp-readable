// Functions of Havok/behavior/behavior/event/hkbSharedEventQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <Windows.h>

// @f4 0x1419b6fc0
namespace ns_hkbSharedEventQueue_transferEvents {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbNode;
class hkbEventPayload;
class hkbCharacter;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T> class hkQueue {
public:
  void setCapacity(int n);
  __forceinline void increaseCapacity() {
    if (m_capacity == 0) {
      setCapacity(8);
    } else {
      setCapacity(m_capacity * 2);
    }
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity) {
      increaseCapacity();
    }
    if (m_tail == m_capacity) {
      m_tail = 0;
    }
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

struct hkbEventQueueMap { char pad[0x10]; };

extern unsigned __int64 hkMapBase_getWithDefault_uint64(const void *self, unsigned __int64 key, unsigned __int64 def);

class hkbSharedEventQueue {
public:
  struct QueueEntry {
    hkbEvent m_event;
    const hkbCharacter *m_character;
    int m_order;
    int m_pad;
  };
  void transferEvents(const hkbEventQueueMap &queues);

  hkArray<QueueEntry> m_entries;
  CriticalSection *m_cs[1];
};

// src: PC_PDB_2019 0x1419b6fc0
void hkbSharedEventQueue::transferEvents(const hkbEventQueueMap &queues) {
  EnterCriticalSection((CriticalSection *)&m_cs);
  const int n = m_entries.getSize();
  for (int i = 0; i < n; i++) {
    hkQueue<hkbEvent> *q = (hkQueue<hkbEvent> *)hkMapBase_getWithDefault_uint64(
        &queues, (unsigned __int64)m_entries[i].m_character, 0);
    if (q) {
      hkbEvent e = m_entries[i].m_event;
      q->enqueue(e);
    }
  }
  m_entries.setSize(0);
  LeaveCriticalSection((CriticalSection *)&m_cs);
}
}   // namespace ns_hkbSharedEventQueue_transferEvents

// @f4 0x1419b7150
namespace ns_hkbSharedEventQueue_sortDeterministically {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbCharacter;
struct hkbEventQueueMap { char pad[0x10]; };

class hkbSharedEventQueue {
public:
    struct QueueEntry {
        char event[0x18];
        const hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
    QueueEntry* m_data;
    int m_size;
    int m_capacityAndFlags;
    CriticalSection* m_cs[1];
    void sortDeterministically(const hkbEventQueueMap& m);
};

extern unsigned __int64 hkMapBase_getWithDefault_uint64(const void* self, unsigned __int64 key, unsigned __int64 def);
extern void hkAlgorithm_quickSortRecursive_hkbSharedEventQueue(hkbSharedEventQueue::QueueEntry* arr, int d, int h, void* cmp);
extern char hkbSharedEventQueue_compareQueueEntries_address;

// src: PC_PDB_2019 0x1419b7150
void hkbSharedEventQueue::sortDeterministically(const hkbEventQueueMap& m)
{
    EnterCriticalSection((CriticalSection*)&m_cs);
    const int n = m_size;
    for (int i = 0; i < n; i++) {
        const hkbCharacter* c = m_data[i].m_character;
        int o = (int)hkMapBase_getWithDefault_uint64(&m, (unsigned __int64)c, (unsigned __int64)-1);
        m_data[i].m_order = o;
    }
    if (n > 1)
        hkAlgorithm_quickSortRecursive_hkbSharedEventQueue(m_data, 0, n - 1, &hkbSharedEventQueue_compareQueueEntries_address);
    LeaveCriticalSection((CriticalSection*)&m_cs);
}
}   // namespace ns_hkbSharedEventQueue_sortDeterministically

// @f4 0x1419b7200
namespace ns_hkbSharedEventQueue_compareQueueEntries {
struct Entry { int index; unsigned char unknown[28]; int key; };

bool* hkbSharedEventQueue_compareQueueEntries(bool* result, const Entry* left, const Entry* right)
{
    bool less; if (left->key != right->key) less = left->key < right->key; else less = left->index < right->index; *result = less;
    return result;
}
}   // namespace ns_hkbSharedEventQueue_compareQueueEntries

// @f4 0x1419b7290
namespace ns_hkAlgorithm_quickSortRecursive_hkbSharedEventQueue {
class hkbCharacter;

class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        char m_event[0x18];
        hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    // src: PC_PDB_2019 0x1419b7290
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str)) { j++; }
            while (cmpLess(str, pArr[i])) { i--; }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi; pi = pj; pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }

    template void quickSortRecursive<hkbSharedEventQueue::QueueEntry, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&)>(hkbSharedEventQueue::QueueEntry*, int, int, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&));
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkbSharedEventQueue

// @f4 0x1419b7500
namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_reserve {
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
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_hkbSharedEventQueue_QueueEntry_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), key, reinterpret_cast<HashTable*>(table), capacity, 0x28);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_reserve

// @f4 0x1419b7550
namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_setSize {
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
    // src: PC_PDB_2019 0x1419b7550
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

class hkbEventPayload;
class hkbNode;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbEventBase
{
public:
    hkbEventBase() : m_id(-1) {}

    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent() : m_sender(0) {}

    const hkbNode* m_sender;
};

class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        hkbEvent m_event;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkbSharedEventQueue_QueueEntry_setSize

// @f4 0x1419b7610
namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_setSize {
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

namespace hkbSharedEventQueue
{
struct QueueEntry
{
    int m_key;
    int m_pad;
    unsigned __int64 m_time;
    unsigned __int64 m_data;
    unsigned __int64 m_remaining[2];

    QueueEntry() : m_key(-1), m_time(0), m_data(0) {}
};
}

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

// src: PC_PDB_2019 0x1419b7610
template <>
void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbSharedEventQueue::QueueEntry));
    }
    int count = size - m_size;
    hkbSharedEventQueue::QueueEntry* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbSharedEventQueue::QueueEntry();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkbSharedEventQueue_QueueEntry_hkContainerHeapAllocator_setSize
