// Functions of Havok/physics/physics/dynamics/world/events/hknpEventDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141774050
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141774050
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
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_reserve

// @f4 0x1417740e0
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clear {
// src: PC_PDB_2019 0x0x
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	char m_pad[8];
	hkSignal m_signal;

	~Elem()
	{
		m_signal.destroy();
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clear

// @f4 0x141774140
namespace ns_hkArray_clearAndDeallocate_hknpEventDispatcher {
// src: PC_PDB_2019 0x141774140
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class Elem
{
public:
	char m_head[8];
	hkSignal m_member;

	~Elem() { m_member.destroy(); }
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141774140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hknpEventDispatcher

// @f4 0x1417741d0
namespace ns_hknpEventDispatcher_exec {
// src: PC_PDB_2019 0x1417741d0
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_pad6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct hknpEventHandlerInput {
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_pad4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void exec(const hkCommand& command);

    void* m_pad8;
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    void* m_pad30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
};

void hknpEventDispatcher::exec(const hkCommand& command) {
    hknpEventHandlerInput input;
    input.m_a = m_a;
    input.m_b = m_b;
    input.m_c = m_c;
    input.m_d = m_d;
    input.m_bodyIndex = 0;

    unsigned short idx = m_bodyHeads[0];
    while (idx != 0xffff) {
        Entry& e = m_entries[idx];
        if (command.m_type == e.m_eventType) {
            e.m_signal.fire(input, command);
        }
        idx = m_entries[idx].m_next;
    }

    unsigned short type = command.m_type;
    if (type < 10) {
        for (int i = 0; i < 2; ++i) {
            int bodyId = static_cast<int>(command.m_bodyIds[i]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = i;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    } else if ((unsigned short)(type - 11) <= 8) {
        int bodyId = static_cast<int>(command.m_bodyIds[0]);
        if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
            input.m_bodyIndex = 0;
            unsigned short bidx = m_bodyHeads[bodyId];
            while (bidx != 0xffff) {
                Entry& e = m_entries[bidx];
                if (command.m_type == e.m_eventType) {
                    e.m_signal.fire(input, command);
                }
                bidx = m_entries[bidx].m_next;
            }
        }
    }
}
}   // namespace ns_hknpEventDispatcher_exec

// @f4 0x141774380
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_expandBy {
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

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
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
    hknpEventDispatcher::Entry* expandBy(int n);
};

// src: PC_PDB_2019 0x141774380
template <>
hknpEventDispatcher::Entry* hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::expandBy(int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_expandBy

// @f4 0x141774420
namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2 {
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

void hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2(uint64_t* head, void* a, void* b)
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
}   // namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2

// @f4 0x1417744f0
namespace ns_hknpEventDispatcher_flushRemainingEvents {
// src: PC_PDB_2019 (hknpEventDispatcher), 88 bytes
class hknpEventDispatcher {
public:
    virtual void flushRemainingEvents();
};

// The base dispatcher has no queued events of its own.
// src: PC_PDB_2019 0x1417744f0
void hknpEventDispatcher::flushRemainingEvents()
{
}
}   // namespace ns_hknpEventDispatcher_flushRemainingEvents

// @f4 0x141774500
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hknpEventDispatcher_Entry_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getCapacity

// @f4 0x141774510
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getSize {
// src: PC_PDB_2019 0x141774510  int hkArrayBase<hknpEventDispatcher::Entry>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getSize

// @f4 0x141774520
namespace ns_hknpEvent_isBinaryEvent {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool hknpEvent_isBinaryEvent(Object* apArg1)
{
    return (apArg1->m4 < 0xa);
}
}   // namespace ns_hknpEvent_isBinaryEvent

// @f4 0x141774530
namespace ns_hknpEvent_isUnaryEvent {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool hknpEvent_isUnaryEvent(Object* apArg1)
{
    return (((unsigned short)(apArg1->m4 - 0xb)) <= 8);
}
}   // namespace ns_hknpEvent_isUnaryEvent

// @f4 0x141774540
namespace ns_hknpEmptyEvent_printCommand {
// src: PC_PDB_2019 0x141774540
extern "C" void hknpEmptyEvent_printCommand()
{
}
}   // namespace ns_hknpEmptyEvent_printCommand

// @f4 0x141774550
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141774550 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141774550
template <>
hkResult hkArray<Elem, Alloc_141774550>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141774550::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_reserve
