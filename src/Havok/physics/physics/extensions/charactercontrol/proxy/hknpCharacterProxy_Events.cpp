// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141a8bde0
namespace ns_hknpCharacterProxy_addListener {
// src: reasoned 0x141a8bde0
class hkMemoryAllocator;
class hkContainerHeapAllocator_x;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_refDword;
    void addReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
};
class hknpCharacterProxy;
class hknpCharacterProxyListener : public hkReferencedObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void onAdded(hknpCharacterProxy* proxy);
};
struct hkArrayL {
    hknpCharacterProxyListener** data;
    int size;
    int capAndFlags;
};
class hknpCharacterProxy {
public:
    char pad[0x100];
    hkArrayL m_listeners;
};
void hknpCharacterProxy_addListener(hknpCharacterProxy* self, hknpCharacterProxyListener* listener)
{
    hkArrayL* a = &self->m_listeners;
    if (a->size == (a->capAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, a, 8);
    a->data[a->size++] = listener;
    listener->addReference();
    listener->onAdded(self);
}
}   // namespace ns_hknpCharacterProxy_addListener

// @f4 0x141a8be80
namespace ns_hknpCharacterProxy_removeListener {
// src: PC_PDB_2019 0x141a8be80
class __declspec(novtable) hkReferencedObject
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void deleteThisReferencedObject() const throw(); // slot 3

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            do
            {
                old = m_countAndSize;
            } while (_InterlockedCompareExchange(&m_countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&m_countAndSize, updated, old) != old);
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize; // +0x08
        struct
        {
            unsigned short m_referenceCount;  // +0x08
            unsigned short m_memSize;         // +0x0a
        };
    };
};

template <class T> __forceinline void hkMemUtil_memCpyOneAligned(void* dst, const void* src)
{
    for (int i = 0; i < (int)(sizeof(T) / 8); i++)
        ((unsigned __int64*)dst)[i] = ((const unsigned __int64*)src)[i];
}

template <class T> class hkArray
{
public:
    int indexOf(const T& t, int start = 0, int end = -1) const
    {
        if (end < 0)
            end = m_size;
        for (int i = start; i < end; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }
    void removeAt(int index)
    {
        m_size--;
        if (m_size != index)
            hkMemUtil_memCpyOneAligned<T>(m_data + index, m_data + m_size);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpCharacterProxyListener : public hkReferencedObject {};

class hknpCharacterProxy : public hkReferencedObject
{
public:
    void removeListener(hknpCharacterProxyListener* listener);
    char pad10[0x100 - 0x10];
    hkArray<hknpCharacterProxyListener*> m_listeners; // +0x100
};

void hknpCharacterProxy::removeListener(hknpCharacterProxyListener* listener)
{
    int i = m_listeners.indexOf(listener);
    m_listeners.removeAt(i);
    listener->removeReference();
}
}   // namespace ns_hknpCharacterProxy_removeListener

// @f4 0x141a8bf20
namespace ns_hknpCharacterProxy_onPostSolveSignal {
class Child;

struct Parent
{
    uint8_t unk00[0x100];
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
    virtual void unk48();
    virtual void unk50(Parent* parent);
};

void hknpCharacterProxy_onPostSolveSignal(Parent* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Child* child = parent->children[index];
        child->unk50(parent);
    }
}
}   // namespace ns_hknpCharacterProxy_onPostSolveSignal

// @f4 0x141a8bf70
namespace ns_hknpCharacterProxyInternals_fireContactAdded {
class Listener
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* owner, void* arg);
};

struct ListenerOwner
{
    uint8_t unk000[0x100];
    Listener** listeners;
    uint32_t count;
};

void hknpCharacterProxyInternals_fireContactAdded(ListenerOwner* owner, void* arg)
{
    uint32_t count = owner->count;
    if (count == 0)
        return;

    for (int i = (int)(count - 1); i >= 0; --i)
    {
        Listener* listener = owner->listeners[i];
        listener->unk28(owner, arg);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireContactAdded

// @f4 0x141a8bfe0
namespace ns_hknpCharacterProxyInternals_fireContactRemoved {
struct hknpCharacterProxyListener {
    void* vtable;
};

struct hknpCharacterProxy {
    struct Contact {
        char pad_0[64];
    };
    char pad_0[0x100];
    hknpCharacterProxyListener** m_listeners;
    int m_listener_count;
};

struct hknpCharacterProxyInternals : hknpCharacterProxy {
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const; // src: PC_PDB_2019 0x141a8bfe0
};

void hknpCharacterProxyInternals::fireContactRemoved(const hknpCharacterProxy::Contact& contact) const {
    int size = this->m_listener_count;
    if (size != 0) {
        for (__int64 i = size - 1; i >= 0; --i) {
            hknpCharacterProxyListener* listener = this->m_listeners[i];
            void** vtbl = (void**)listener->vtable;
            ((void(*)(hknpCharacterProxyListener*, const hknpCharacterProxyInternals*, const hknpCharacterProxy::Contact*))vtbl[0x30 / 8])(listener, this, &contact);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_fireContactRemoved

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
