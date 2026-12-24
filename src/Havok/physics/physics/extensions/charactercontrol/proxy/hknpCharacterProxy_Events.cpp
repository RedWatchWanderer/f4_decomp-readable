// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a8c050
namespace ns_hknpCharacterProxyInternals_fireConstraintsProcessed {
struct Listener
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* owner, void* arg1, void* arg2);
};

struct Owner
{
    char unk000[0x100];
    Listener** listeners;
    uint32_t listenerCount;
};

void hknpCharacterProxyInternals_fireConstraintsProcessed(Owner* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener* listener = owner->listeners[index];
        listener->unk20(owner, arg1, arg2);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireConstraintsProcessed

// @f4 0x141a8c0c0
namespace ns_hknpCharacterProxyInternals_fireCharacterInteraction {
struct Listener
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* owner, void* arg1, void* arg2);
};

struct Owner
{
    char unk000[0x100];
    Listener** listeners;
    uint32_t listenerCount;
};

void hknpCharacterProxyInternals_fireCharacterInteraction(Owner* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener* listener = owner->listeners[index];
        listener->unk38(owner, arg1, arg2);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireCharacterInteraction

// @f4 0x141a8c130
namespace ns_hknpCharacterProxyInternals_fireObjectInteraction {
struct Listener {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* owner, void* arg1, void* arg2);
};

struct Owner {
    char unk00[0x100];
    Listener** listeners;
    uint32_t listenerCount;
};

void hknpCharacterProxyInternals_fireObjectInteraction(Owner* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index) {
        Listener* listener = owner->listeners[index];
        listener->unk40(owner, arg1, arg2);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireObjectInteraction

// @f4 0x141a8c1a0
namespace ns_hknpCharacterProxyInternals_fireShapeChanged {
class Child;

struct Parent
{
    uint8_t field00[0x100];
    Child** children;
    uint32_t childCount;
};

class Child
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(Parent* parent);
};

void hknpCharacterProxyInternals_fireShapeChanged(Parent* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    if (index < 0)
        return;

    do
    {
        Child* child = parent->children[index];
        child->unk48(parent);
        --index;
    } while (index >= 0);
}
}   // namespace ns_hknpCharacterProxyInternals_fireShapeChanged

// @f4 0x141a8c1f0
namespace ns_hknpCharacterProxyInternals_fireTriggerVolumeInteraction {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpBodyId
{
    uint32_t value;
};

namespace hknpTriggerEvent
{
    enum Status
    {
    };
}

struct TriggerEntry;

struct hknpCharacterProxyInternals
{
    uint8_t unknown000[0x100];
    TriggerEntry** entries;
    int triggerCount;
};

struct TriggerEntry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058(const hknpCharacterProxyInternals* object, hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status);
};

void hknpCharacterProxyInternals_fireTriggerVolumeInteraction(const hknpCharacterProxyInternals* object, hknpBodyId bodyId, uint32_t index, hknpTriggerEvent::Status status)
{
    int count = object->triggerCount;
    if (count != 0)
    {
        for (int i = count - 1; i >= 0; --i)
        {
            object->entries[i]->unknown058(object, bodyId, index, status);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireTriggerVolumeInteraction

// @f4 0x141a8c2a0
namespace ns_hkArrayBase_hknpCharacterProxyListener_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpCharacterProxyListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a8c2a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpCharacterProxyListener*>::_pushBack(hkMemoryAllocator& alloc, hknpCharacterProxyListener* const& t);
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_pushBack

// @f4 0x141a8c340
namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_pushBack
