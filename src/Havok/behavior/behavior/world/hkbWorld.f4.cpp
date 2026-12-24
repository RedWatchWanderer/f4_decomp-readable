// Functions of Havok/behavior/behavior/world/hkbWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c0d80
namespace ns_hkbWorld_ctor {
class hkMemoryAllocator
{
  public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &) = 0;
    virtual void bufFree(void *, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator &get(const void *);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator &hkContainerHeapAllocator::get(const void *)
{
    return *reinterpret_cast<hkMemoryAllocator *>(&hkContainerHeapAllocator_s_alloc);
}

class hkBool
{
  public:
    unsigned char m_bool;
    __forceinline hkBool()
    {
    }
    __forceinline hkBool(bool value) : m_bool(value)
    {
    }
    __forceinline hkBool(const hkBool &other) : m_bool(other.m_bool)
    {
    }
    __forceinline void operator=(bool value)
    {
        m_bool = value;
    }
    __forceinline void operator=(const hkBool &other)
    {
        m_bool = other.m_bool;
    }
    __forceinline operator bool() const
    {
        return m_bool != 0;
    }
};

enum hkResultEnum
{
    HK_SUCCESS,
    HK_FAILURE
};

struct hkResult
{
    __forceinline hkResult()
    {
    }
    __forceinline hkResult(hkResultEnum result) : m_enum(result)
    {
    }
    int m_enum;
};

namespace hkTrait
{
template <bool Value> struct TraitBool
{
};
} // namespace hkTrait

template <class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template <> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template <> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    template <class T>
    static __forceinline void constructWithCopy(T *data, int count, const T &value, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < count; ++i)
            new (data + i) T(value);
    }
    template <class T>
    static __forceinline void constructWithCopy(T *data, int count, const T &value, hkTrait::TraitBool<true>)
    {
        for (int i = 0; i < count; ++i)
            data[i] = value;
    }
    template <class T> static __forceinline void destruct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void construct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void destruct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template <class T> static __forceinline void construct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template <class T>
    static __forceinline void constructWithArray(T *destination, int count, const T *source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
  public:
    __forceinline virtual ~hkBaseObject()
    {
    }
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
  public:
    __forceinline virtual ~hkReferencedObject()
    {
    }
    virtual const hkClass *getClassType() const;

  protected:
    virtual void deleteThisReferencedObject() const;

  public:
    union {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
    {
    }
    static __forceinline void *operator new(size_t size);
    static __forceinline void operator delete(void *memory, size_t size);

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }
};

template <class T> class hkRefPtr
{
  public:
    T *m_ptr;
    __forceinline hkRefPtr() : m_ptr(0)
    {
    }
    __forceinline hkRefPtr(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        m_ptr = pointer;
    }
    __forceinline hkRefPtr(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T *operator->() const
    {
        return m_ptr;
    }
    __forceinline T *val() const
    {
        return m_ptr;
    }

    __forceinline void operator=(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template <class T> class hkArrayBase
{
  public:
    T *m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T *data, int size, int capacity)
        : m_data(data), m_size(size), m_capacityAndFlags(capacity)
    {
    }

    __forceinline hkResult _reserve(hkMemoryAllocator &allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator &allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator &allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator &, const T *, int);

    __forceinline T *begin()
    {
        return m_data;
    }
    __forceinline const T *begin() const
    {
        return m_data;
    }
    __forceinline int getSize() const
    {
        return m_size;
    }
    __forceinline T &operator[](int index)
    {
        return m_data[index];
    }
    __forceinline const T &operator[](int index) const
    {
        return m_data[index];
    }

    static __forceinline void copy(T *destination, const T *source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

  protected:
    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize)
            commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
  public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000)
    {
    }
    __forceinline void pushBack(const T &value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        hkArrayUtil::constructWithCopy(this->m_data + this->m_size, 1, value, typename hkIsPodType<T>::type());
        ++this->m_size;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray &operator=(const hkArray &other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator : public hkMemoryAllocator
{
  public:
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    class Implementation;
    Implementation *m_impl;
    int m_slabSize;
    void *m_cur;
    void *m_end;
    void *m_firstNonLifoEnd;
    void *m_cachedEmptySlab;
    hkMemoryAllocator *m_slabAllocator;
    hkMemoryAllocator *m_largeAllocator;
    hkMemoryAllocator *m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
  public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator *m_temp;
    hkMemoryAllocator *m_heap;
    hkMemoryAllocator *m_debug;
    hkMemoryAllocator *m_solver;
    void *m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter &getInstance()
    {
        return *static_cast<hkMemoryRouter *>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator &heap()
    {
        return *m_heap;
    }
    static void easyFree(hkMemoryAllocator &, void *);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");
__forceinline void *hkReferencedObject::operator new(size_t size)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
}
__forceinline void hkReferencedObject::operator delete(void *memory, size_t size)
{
    hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
}

class hkStringPtr
{
  public:
    const char *m_stringAndFlag;
    ~hkStringPtr();
};

class hkbWorld;
class hkbCharacter;
// Earlier listener virtual signatures are not recovered yet.
class hkbWorldListener
{
  public:
    virtual ~hkbWorldListener();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void worldDeletedCallback(hkbWorld *);
};
class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    hkCriticalSection(int);
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    __forceinline ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkCriticalSection) == 40, "critical section size");
class hkbPhysicsInterface : public hkReferencedObject
{
};
struct hkbAttachmentInstance;
class hkbAttachmentManager
{
  public:
    hkArray<hkbAttachmentInstance *> m_attachments;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkCriticalSection *m_criticalSection;
    hkbAttachmentManager(hkbPhysicsInterface *);
    ~hkbAttachmentManager();
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbAttachmentManager) == 32, "attachment manager size");
class hkbEventPayload;
class hkbNode;
class hkbEvent
{
  public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbNode *m_sender;
};
static_assert(sizeof(hkbEvent) == 24, "event size");
class hkbSharedEventQueue
{
  public:
    struct QueueEntry
    {
        hkbEvent m_event;
        hkbCharacter *m_character;
        int m_characterId;
    };
    hkArray<QueueEntry> m_entries;
    hkCriticalSection m_criticalSection;
    __forceinline hkbSharedEventQueue() : m_criticalSection(0)
    {
    }
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbSharedEventQueue::QueueEntry) == 40, "shared event entry size");
static_assert(sizeof(hkbSharedEventQueue) == 56, "shared event queue size");
struct hkStringMapOperations
{
};
template <class Operations, class Allocator> class hkCachedHashMap
{
  public:
    struct Elem;
    Elem *m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
    hkCachedHashMap(Operations operations = Operations());
    ~hkCachedHashMap();
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};
class hkbSymbolLinker
{
  public:
    hkArray<hkStringPtr> m_symbols;
    hkStringMap<int> m_symbolToId;
};
static_assert(sizeof(hkbSymbolLinker) == 40, "symbol linker size");
class hkbSceneModifier : public hkReferencedObject
{
};
class hkbUnloadedAnimationListener : public hkReferencedObject
{
};
class hkVector4f
{
  public:
    __m128 m_quad;
    __forceinline hkVector4f()
    {
    }
    __forceinline hkVector4f(const hkVector4f &v) : m_quad(v.m_quad)
    {
    }
    __forceinline void operator=(const hkVector4f &v)
    {
        m_quad = v.m_quad;
    }
};
template <class T, class Storage> class hkEnum
{
  public:
    Storage m_storage;
    __forceinline hkEnum()
    {
    }
    __forceinline hkEnum(T value) : m_storage(static_cast<Storage>(value))
    {
    }
};
namespace hkbWorldEnums
{
enum SimulationState
{
    SIMULATION_STATE_UNINITIALIZED
};
enum AccumulateMotionState
{
    ACCUMULATE_MOTION_STATE_UNINITIALIZED
};
} // namespace hkbWorldEnums
class hkbWorldCinfo;
class hkbWorld : public hkReferencedObject
{
  public:
    struct StepWorkingData;
    enum MultithreadingStage
    {
        MULTITHREADING_STAGE_UNINITIALIZED
    };
    hkArray<hkRefPtr<hkbSceneModifier>> m_sceneModifiers;
    hkArray<hkbCharacter *> m_characters;
    hkArray<hkbWorldListener *> m_listeners;
    hkbSymbolLinker m_eventLinker;
    hkbSymbolLinker m_variableLinker;
    hkbSymbolLinker m_attributeLinker;
    hkbSymbolLinker m_characterPropertyLinker;
    hkVector4f m_up;
    hkbAttachmentManager *m_attachmentManager;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    StepWorkingData *m_workingData;
    hkCriticalSection *m_notifyListenersCriticalSection;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkBool m_enableMultithreadedUpdate;
    hkEnum<MultithreadingStage, signed char> m_multithreadingStage;
    hkBool m_isMultithreading;
    int m_scriptDebuggerPort;
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;
    float m_baseTimestep;
    float m_previousTimestep;
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;
    hkbWorld(const hkbWorldCinfo &);
    void removeCharacter(hkbCharacter *, bool, bool);
    virtual ~hkbWorld();
};
static_assert(sizeof(hkbWorld) == 320, "world size");

class hkbAttachmentSceneModifier : public hkbSceneModifier
{
  public:
    hkbAttachmentManager *m_attachmentManager;
    hkbAttachmentSceneModifier();
};
class hkbDockingSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbDockingSceneModifier()
    {
    }
};
class hkbCharacterControllerSceneModifier : public hkbSceneModifier
{
  public:
    hkbPhysicsInterface *m_physicsInterface;
    hkBool m_stepCharacterControllers;
    hkbCharacterControllerSceneModifier();
};
class hkbFootIkSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbFootIkSceneModifier()
    {
    }
};
class hkbHandIkSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbHandIkSceneModifier()
    {
    }
};
class hkbRagdollSceneModifier : public hkbSceneModifier
{
  public:
    hkbPhysicsInterface *m_physicsInterface;
    hkbRagdollSceneModifier();
};
class hkbAttachmentFixupSceneModifier : public hkbSceneModifier
{
  public:
    hkbAttachmentManager *m_attachmentManager;
    hkbAttachmentFixupSceneModifier();
};
class hkbHandIkFixupSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbHandIkFixupSceneModifier()
    {
    }
};
// The configuration's physics-world creator is opaque and is not accessed here.
class hkbWorldCinfo
{
  public:
    hkVector4f m_up;
    __forceinline hkbPhysicsInterface *const &physicsInterface() const
    {
        return *reinterpret_cast<hkbPhysicsInterface *const *>(reinterpret_cast<const char *>(this) + 32);
    }
    __forceinline const hkBool &useDefaultSceneModifiers() const
    {
        return *reinterpret_cast<const hkBool *>(reinterpret_cast<const char *>(this) + 40);
    }
    __forceinline const hkBool &enableMultithreadedUpdate() const
    {
        return *reinterpret_cast<const hkBool *>(reinterpret_cast<const char *>(this) + 41);
    }
    __forceinline const int &scriptDebuggerPort() const
    {
        return *reinterpret_cast<const int *>(reinterpret_cast<const char *>(this) + 44);
    }
    __forceinline const float &baseTimestep() const
    {
        return *reinterpret_cast<const float *>(reinterpret_cast<const char *>(this) + 48);
    }
};
static_assert(sizeof(hkbAttachmentSceneModifier) == 24, "attachment modifier size");
static_assert(sizeof(hkbDockingSceneModifier) == 16, "docking modifier size");
static_assert(sizeof(hkbCharacterControllerSceneModifier) == 32, "controller modifier size");
static_assert(sizeof(hkbFootIkSceneModifier) == 16, "foot IK modifier size");
static_assert(sizeof(hkbHandIkSceneModifier) == 16, "hand IK modifier size");
static_assert(sizeof(hkbRagdollSceneModifier) == 24, "ragdoll modifier size");
static_assert(sizeof(hkbAttachmentFixupSceneModifier) == 24, "attachment fixup modifier size");
static_assert(sizeof(hkbHandIkFixupSceneModifier) == 16, "hand IK fixup modifier size");
// src: PC_PDB_2019 0x1418c0d80
hkbWorld::hkbWorld(const hkbWorldCinfo &cinfo)
    : m_up(cinfo.m_up), m_physicsInterface(cinfo.physicsInterface()), m_workingData(0),
      m_enableMultithreadedUpdate(cinfo.enableMultithreadedUpdate()),
      m_multithreadingStage(MULTITHREADING_STAGE_UNINITIALIZED), m_isMultithreading(false),
      m_scriptDebuggerPort(cinfo.scriptDebuggerPort()), m_baseTimestep(cinfo.baseTimestep()),
      m_simulationState(hkbWorldEnums::SIMULATION_STATE_UNINITIALIZED),
      m_accumulateMotionState(hkbWorldEnums::ACCUMULATE_MOTION_STATE_UNINITIALIZED)
{
    m_attachmentManager = new hkbAttachmentManager(m_physicsInterface.val());
    m_sharedEventQueue = new hkbSharedEventQueue;
    m_previousTimestep = -1.0f;
    if (m_enableMultithreadedUpdate)
        m_notifyListenersCriticalSection = new hkCriticalSection(0);
    else
        m_notifyListenersCriticalSection = 0;
    if (cinfo.useDefaultSceneModifiers())
    {
        hkbAttachmentSceneModifier *attachment = new hkbAttachmentSceneModifier;
        attachment->m_attachmentManager = m_attachmentManager;
        m_sceneModifiers.pushBack(attachment);
        attachment->removeReference();
        hkbDockingSceneModifier *docking = new hkbDockingSceneModifier;
        m_sceneModifiers.pushBack(docking);
        docking->removeReference();
        hkbCharacterControllerSceneModifier *controller = new hkbCharacterControllerSceneModifier;
        controller->m_physicsInterface = m_physicsInterface.val();
        controller->m_stepCharacterControllers = true;
        m_sceneModifiers.pushBack(controller);
        controller->removeReference();
        hkbFootIkSceneModifier *footIk = new hkbFootIkSceneModifier;
        m_sceneModifiers.pushBack(footIk);
        footIk->removeReference();
        hkbHandIkSceneModifier *handIk = new hkbHandIkSceneModifier;
        m_sceneModifiers.pushBack(handIk);
        handIk->removeReference();
        hkbRagdollSceneModifier *ragdoll = new hkbRagdollSceneModifier;
        ragdoll->m_physicsInterface = m_physicsInterface.val();
        m_sceneModifiers.pushBack(ragdoll);
        ragdoll->removeReference();
        hkbAttachmentFixupSceneModifier *attachmentFixup = new hkbAttachmentFixupSceneModifier;
        attachmentFixup->m_attachmentManager = m_attachmentManager;
        m_sceneModifiers.pushBack(attachmentFixup);
        attachmentFixup->removeReference();
        hkbHandIkFixupSceneModifier *handIkFixup = new hkbHandIkFixupSceneModifier;
        m_sceneModifiers.pushBack(handIkFixup);
        handIkFixup->removeReference();
    }
}
}   // namespace ns_hkbWorld_ctor

// @f4 0x1418c1940
namespace ns_hkbWorld_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkbWorld;
class hkbCharacter;
// Earlier listener virtual signatures are not recovered yet.
class hkbWorldListener
{
public:
    virtual ~hkbWorldListener();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void worldDeletedCallback(hkbWorld*);
};
class hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;
    __forceinline ~hkCriticalSection() { DeleteCriticalSection(&m_section); }
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkCriticalSection) == 40, "critical section size");
class hkbPhysicsInterface : public hkReferencedObject {};
struct hkbAttachmentInstance;
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance*> m_attachments;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkCriticalSection* m_criticalSection;
    ~hkbAttachmentManager();
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbAttachmentManager) == 32, "attachment manager size");
class hkbEventPayload;
class hkbNode;
class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};
static_assert(sizeof(hkbEvent) == 24, "event size");
class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        hkbEvent m_event;
        hkbCharacter* m_character;
        int m_characterId;
    };
    hkArray<QueueEntry> m_entries;
    hkCriticalSection m_criticalSection;
    static __forceinline void operator delete(void* memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbSharedEventQueue::QueueEntry) == 40, "shared event entry size");
static_assert(sizeof(hkbSharedEventQueue) == 56, "shared event queue size");
struct hkStringMapOperations {};
template<class Operations, class Allocator> class hkCachedHashMap
{
public:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
    ~hkCachedHashMap();
};
template<class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator> {};
class hkbSymbolLinker
{
public:
    hkArray<hkStringPtr> m_symbols;
    hkStringMap<int> m_symbolToId;
};
static_assert(sizeof(hkbSymbolLinker) == 40, "symbol linker size");
class hkbSceneModifier : public hkReferencedObject {};
class hkbUnloadedAnimationListener : public hkReferencedObject {};
class hkVector4f
{
public:
    __m128 m_quad;
};
template<class T, class Storage> class hkEnum
{
public:
    Storage m_storage;
};
namespace hkbWorldEnums
{
    enum SimulationState { SIMULATION_STATE_UNINITIALIZED };
    enum AccumulateMotionState { ACCUMULATE_MOTION_STATE_UNINITIALIZED };
}
class hkbWorld : public hkReferencedObject
{
public:
    struct StepWorkingData;
    enum MultithreadingStage { MULTITHREADING_STAGE_UNINITIALIZED };
    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;
    hkArray<hkbCharacter*> m_characters;
    hkArray<hkbWorldListener*> m_listeners;
    hkbSymbolLinker m_eventLinker;
    hkbSymbolLinker m_variableLinker;
    hkbSymbolLinker m_attributeLinker;
    hkbSymbolLinker m_characterPropertyLinker;
    hkVector4f m_up;
    hkbAttachmentManager* m_attachmentManager;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    StepWorkingData* m_workingData;
    hkCriticalSection* m_notifyListenersCriticalSection;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkBool m_enableMultithreadedUpdate;
    hkEnum<MultithreadingStage, signed char> m_multithreadingStage;
    hkBool m_isMultithreading;
    int m_scriptDebuggerPort;
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;
    float m_baseTimestep;
    float m_previousTimestep;
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;
    void removeCharacter(hkbCharacter*, bool, bool);
    virtual ~hkbWorld();
};
static_assert(sizeof(hkbWorld) == 320, "world size");

// src: PC_PDB_2019 0x1418c1940
hkbWorld::~hkbWorld()
{
    for (int index = m_characters.getSize() - 1; index >= 0; --index)
        removeCharacter(m_characters[index], true, false);
    for (int index = m_listeners.getSize() - 1; index >= 0; --index)
        m_listeners[index]->worldDeletedCallback(this);
    delete m_notifyListenersCriticalSection;
    delete m_attachmentManager;
    delete m_sharedEventQueue;
}
}   // namespace ns_hkbWorld_dtor

// @f4 0x1418c2ba0
namespace ns_hkbWorld_link {
// src: PC_PDB_2019 0x1418c2ba0

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    uint8_t m_unk00[0x18];
};

class hkbSymbolLinker {};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbAnimationBindingSet;

class hkbBehaviorGraph {
public:
    class GlobalTransitionData {};

    uint8_t m_unk00[0x1ab];
    bool m_isLinked;

    void setGlobalTransitionData(GlobalTransitionData* data);
    void initializeGlobalTransitionData();
    void computeUniqueNodeIds(int& startId);
};

class hkbCharacterSetup {
public:
    uint8_t m_unk00[0x38];
    void* m_animationBindingSet;
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x78];
    hkbCharacterSetup* m_setup;
    uint8_t m_unk80[0x10];
    void* m_animationBindingSet;

    hkbAnimationBindingSet* accessAnimationBindingSet();
    const void* getAnimationBindingSet() const {
        return m_animationBindingSet ? m_animationBindingSet : (m_setup ? m_setup->m_animationBindingSet : 0);
    }
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behaviorGraph;
    uint8_t m_unk10[0x50];

    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();
};

class hkbBehaviorLinkingUtils {
public:
    static void unlinkCharacterAndBehaviors(hkbCharacter& character, hkbBehaviorGraph* behavior);
    static void linkCharacterAndBehaviors(hkbCharacter& character, hkbBehaviorGraph* behavior, hkbSymbolLinker* l1, hkbSymbolLinker* l2, hkbSymbolLinker* l3, hkbSymbolLinker* l4);
    static void precomputeNodeTemplates(hkbContext& context, hkbBehaviorGraph* behavior);
    static void convertAnnotationsToTriggers(hkbAnimationBindingSet* bindingSet, const hkStringMap<int>& eventMap);
    static void convertAnnotationsToTriggers(hkbBehaviorGraph& behavior, const hkStringMap<int>& eventMap);
};

class hkbWorldListener {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void behaviorLinkedCallback(hkbCharacter* character, hkbBehaviorGraph* behavior) = 0;
};

class hkbWorld {
public:
    uint8_t m_unk00[0x30];
    hkArray<hkbWorldListener*> m_listeners;
    hkbSymbolLinker m_eventLinker;
    uint8_t m_unk41[0x0f];
    hkStringMap<int> m_eventMap;
    hkbSymbolLinker m_variableLinker;
    uint8_t m_unk69[0x27];
    hkbSymbolLinker m_attributeLinker;
    uint8_t m_unk91[0x27];
    hkbSymbolLinker m_characterPropertyLinker;

    void link(hkbCharacter* character, hkbBehaviorGraph* behavior);
};

void hkbWorld::link(hkbCharacter* character, hkbBehaviorGraph* behavior) {
    if (!behavior) {
        return;
    }
    if (behavior->m_isLinked) {
        hkbBehaviorLinkingUtils::unlinkCharacterAndBehaviors(*character, behavior);
    }
    hkbBehaviorLinkingUtils::linkCharacterAndBehaviors(*character, behavior, &m_attributeLinker, &m_variableLinker, &m_eventLinker, &m_characterPropertyLinker);
    behavior->setGlobalTransitionData(0);
    behavior->initializeGlobalTransitionData();
    int uniqueId = 0;
    behavior->computeUniqueNodeIds(uniqueId);
    {
        hkbContext context(character, 0, 0);
        context.m_behaviorGraph = behavior;
        hkbBehaviorLinkingUtils::precomputeNodeTemplates(context, behavior);
        if (character->getAnimationBindingSet()) {
            hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(character->accessAnimationBindingSet(), m_eventMap);
        }
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(*behavior, m_eventMap);
    }
    for (int i = 0; i < m_listeners.getSize(); ++i) {
        m_listeners[i]->behaviorLinkedCallback(character, behavior);
    }
}
}   // namespace ns_hkbWorld_link

// @f4 0x1418c2e00
#pragma push_macro("s_alloc")
#pragma push_macro("s_memoryRouter")
namespace ns_hkbWorld_allocateWorkingData {
#define s_memoryRouter hkMemoryRouter_s_memoryRouter
#define s_alloc hkContainerHeapAllocator_s_alloc
#undef s_alloc
#undef s_memoryRouter

// src: PC_PDB_2019 hkLocalArray
template <class T> class hkLocalArray : public hkArray<T>
{
  public:
    T *m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
// src: PC_PDB_2019 hkBitFieldStorage
template <class Array> struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage() : m_numBits(0)
    {
    }
};
// src: PC_PDB_2019 hkBitFieldBase
template <class Storage> class hkBitFieldBase
{
  public:
    Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
class hkbSceneModifier;
class hkbWorldListener;
class hkbUnloadedAnimationListener;
class hkbWorld;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbNode;
enum hkbNodeType : int;
class hkbAttachmentManager;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
// src: PC_PDB_2019 hkbContext
class hkbContext
{
  public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    const hkPointerMap<const hkbNode *, int> *m_nodeToIndexMap;
    hkbEventQueue *m_eventQueue;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkbGeneratorOutputListener *m_generatorOutputListener;
    hkbSyncVariableSetup *m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo *> *m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager *m_attachmentManager;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
};
// src: PC_PDB_2019 hkbGeneratorOutput
class hkbGeneratorOutput
{
  public:
    struct Tracks;
    struct OutputSetup
    {
        OutputSetup(const OutputSetup &);
        int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots, m_numTracks;
        hkBitField m_enabledTracks;
        __forceinline OutputSetup()
            : m_numBones(1), m_numRagdollBones(0), m_numAttributes(0), m_numHands(0), m_numFloatSlots(0),
              m_numTracks(21)
        {
        }
    };
    Tracks *m_tracks;
    bool m_deleteTracks;
    hkbGeneratorOutput(const OutputSetup &);
};
// src: PC_PDB_2019 hkbShapeSetup
struct hkbShapeSetup
{
  public:
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, hkInt8> m_type;
};
static_assert(sizeof(hkbShapeSetup) == 24, "hkbShapeSetup layout");
// src: PC_PDB_2019 hkbRigidBodySetup
struct hkbRigidBodySetup
{
  public:
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, hkInt8> m_type;
    hkbShapeSetup m_shapeSetup;
};
static_assert(sizeof(hkbRigidBodySetup) == 32, "hkbRigidBodySetup layout");
// src: PC_PDB_2019 hkbCharacterControllerSetup
struct hkbCharacterControllerSetup
{
  public:
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
static_assert(sizeof(hkbCharacterControllerSetup) == 40, "hkbCharacterControllerSetup layout");
// src: PC_PDB_2019 hkbAssetBundleStringData
struct hkbAssetBundleStringData
{
  public:
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};
static_assert(sizeof(hkbAssetBundleStringData) == 24, "hkbAssetBundleStringData layout");
// src: PC_PDB_2019 hkbCharacterStringData
class hkbCharacterStringData : public hkReferencedObject
{
  public:
    struct FileNameMeshNamePair;
    virtual ~hkbCharacterStringData();
    hkArray<FileNameMeshNamePair> m_skinNames;
    hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleNameData;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<hkStringPtr> m_retargetingSkeletonMapperFilenames;
    hkArray<hkStringPtr> m_lodNames;
    hkArray<hkStringPtr> m_mirroredSyncPointSubstringsA;
    hkArray<hkStringPtr> m_mirroredSyncPointSubstringsB;
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkStringPtr m_luaScriptOnCharacterDeactivated;
    hkArray<hkStringPtr> m_luaFiles;
};
static_assert(sizeof(hkbCharacterStringData) == 224, "hkbCharacterStringData layout");
// src: PC_PDB_2019 hkbCharacterData
class hkbCharacterData : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterData();
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<class hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<class hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<class hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<class hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};
static_assert(sizeof(hkbCharacterData) == 240, "hkbCharacterData layout");
// src: PC_PDB_2019 hkbAnimationBindingSet
class hkbAnimationBindingSet : public hkReferencedObject
{
  public:
    virtual ~hkbAnimationBindingSet();
    hkArray<class hkbAnimationBindingWithTriggers *> m_bindings;
    hkArray<hkRefPtr<class hkbAssetBundle>> m_assetBundles;
};
static_assert(sizeof(hkbAnimationBindingSet) == 48, "hkbAnimationBindingSet layout");
// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterSetup();
    hkArray<hkRefPtr<const class hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const class hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<class hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<class hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkCriticalSection *m_criticalSection;
};
static_assert(sizeof(hkbCharacterSetup) == 104, "hkbCharacterSetup layout");
// src: PC_PDB_2019 hkbBindable
class hkbBindable : public hkReferencedObject
{
  public:
    virtual ~hkbBindable();
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
static_assert(sizeof(hkbBindable) == 48, "hkbBindable layout");
// src: PC_PDB_2019 hkbNode
class hkbNode : public hkbBindable
{
  public:
    enum CloneState : int;
    virtual ~hkbNode();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    class hkbNodeInfo *m_nodeInfo;
};
static_assert(sizeof(hkbNode) == 80, "hkbNode layout");
// src: PC_PDB_2019 hkbGeneratorPartitionInfo
struct hkbGeneratorPartitionInfo
{
  public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    int m_numBones;
};
static_assert(sizeof(hkbGeneratorPartitionInfo) == 40, "hkbGeneratorPartitionInfo layout");
// src: PC_PDB_2019 hkbGenerator
class hkbGenerator : public hkbNode
{
  public:
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;
    class hkbGeneratorSyncInfo *m_syncInfo;
    char m_pad[4];
};
static_assert(sizeof(hkbGenerator) == 136, "hkbGenerator layout");
// src: PC_PDB_2019 hkbBehaviorGraph
class hkbBehaviorGraph : public hkbGenerator
{
  public:
    enum VariableMode : int;
    struct GlobalTransitionData;
    struct __declspec(align(16)) GenerateWorkingData
    {
        hkPointerMap<hkbNode *, hkbGeneratorOutput *> m_nodeToOutputMap;
        hkbBehaviorGraph &m_behaviorGraph;
        const hkbContext &m_context;
        hkbGeneratorOutput &m_output;
        hkVector4f *m_outputTracksBuffer;
        unsigned int *m_outputTracksBufferOffset;
        float *m_timeOffsets;
        GenerateWorkingData *m_nextData;
        float m_timeOffset;
        int m_nodeIndex;
        short m_currentSpuPartitionIndex;
        bool m_setCharacterPose;
        bool m_initAtStartUp;
        __forceinline GenerateWorkingData(hkbBehaviorGraph &behaviorGraph, const hkbContext &context,
                                          hkbGeneratorOutput &output)
            : m_behaviorGraph(behaviorGraph), m_context(context), m_output(output), m_outputTracksBuffer(0),
              m_outputTracksBufferOffset(0), m_timeOffsets(0), m_nextData(0), m_timeOffset(0), m_nodeIndex(0),
              m_currentSpuPartitionIndex(-1), m_setCharacterPose(true), m_initAtStartUp(true)
        {
        }
    };
    virtual ~hkbBehaviorGraph();
    hkEnum<VariableMode, hkInt8> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, class hkbStateMachine *> *m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator *m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<class hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator *m_rootGeneratorClone;
    hkArray<hkbNodeInfo *> *m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap, m_attributeIdMap, m_variableIdMap, m_characterPropertyIdMap;
    hkbVariableValueSet *m_variableValueSet;
    hkPointerMap<hkbNode *, hkbNode *> *m_nodeTemplateToCloneMap;
    hkPointerMap<class hkbStateListener *, hkbStateListener *> *m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode *> m_recentlyCreatedClones;
    class hkbNodePartitionInfo *m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short> m_intermediateOutputSizes;
    hkArray<class hkbGenerateNodesJob *> m_jobs;
    hkArray<void *> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap, m_internalToCharacterCharacterPropertyIdMap,
        m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive, m_isLinked, m_updateActiveNodes, m_updateActiveNodesForEnable, m_checkNodeValidity,
        m_stateOrTransitionChanged;
};
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
  public:
    virtual ~hkbCharacter();
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<class hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<class hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    class hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<class hkaBoneAttachment *> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    class hkbProjectAssetManager *m_assetManager;
    int m_capabilities, m_effectiveCapabilities;
    __forceinline hkbAnimationBindingSet *getAnimationBindingSet() const
    {
        if (m_animationBindingSet)
            return m_animationBindingSet;
        return m_setup ? m_setup->m_animationBindingSet.val() : 0;
    }
    __forceinline hkbGeneratorOutput::OutputSetup getOutputSetup() const
    {
        hkbGeneratorOutput::OutputSetup setup;
        getOutputSetupInternal(setup);
        return setup;
    }

  private:
    friend class hkbWorld;
    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup &) const;
};
struct hkStringMapOperations
{
};
template <class Operations, class Allocator> class hkCachedHashMap
{
  public:
    struct Elem;
    Elem *m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
    hkCachedHashMap(Operations operations = Operations());
    ~hkCachedHashMap();
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};

class hkbSymbolLinker
{
  public:
    hkArray<hkStringPtr> m_symbols;
    hkStringMap<int> m_symbolToId;
};
namespace hkbWorldEnums
{
enum SimulationState : int;
enum AccumulateMotionState : int;
}; // namespace hkbWorldEnums
class hkbWorld : public hkReferencedObject
{
  public:
    enum MultithreadingStage : int;
    struct StepWorkingData
    {
        hkbContext *m_contexts;
        hkbGeneratorOutput *m_generatorOutputs;
        hkbBehaviorGraph::GenerateWorkingData *m_generateWorkingData;
        int m_numCharacters;
        float m_deltaTime;
        __forceinline void *operator new(hk_size_t n)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
        }
    };
    virtual ~hkbWorld();
    hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator> m_sceneModifiers;
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_characters;
    hkArray<hkbWorldListener *, hkContainerHeapAllocator> m_listeners;
    hkbSymbolLinker m_eventLinker;
    hkbSymbolLinker m_variableLinker;
    hkbSymbolLinker m_attributeLinker;
    hkbSymbolLinker m_characterPropertyLinker;
    hkVector4f m_up;
    hkbAttachmentManager *m_attachmentManager;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    StepWorkingData *m_workingData;
    hkCriticalSection *m_notifyListenersCriticalSection;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkBool m_enableMultithreadedUpdate;
    hkEnum<MultithreadingStage, signed char> m_multithreadingStage;
    hkBool m_isMultithreading;
    int m_scriptDebuggerPort;
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;
    float m_baseTimestep;
    float m_previousTimestep;
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;

  protected:
    void allocateWorkingData(float deltaTime);
};
static_assert(sizeof(hkbWorld) == 320, "world layout");
static_assert(sizeof(hkbCharacter) == 216, "character layout");
static_assert(sizeof(hkbBehaviorGraph) == 432, "behavior graph layout");
static_assert(sizeof(hkbBehaviorGraph::GenerateWorkingData) == 96, "graph workspace layout");
static_assert(sizeof(hkbContext) == 96, "context layout");
static_assert(sizeof(hkbGeneratorOutput) == 16, "output layout");
static_assert(sizeof(hkbGeneratorOutput::OutputSetup) == 48, "output setup layout");
static_assert(sizeof(hkbWorld::StepWorkingData) == 32, "step workspace layout");
// src: PC_PDB_2019 0x1418c2e00
void hkbWorld::allocateWorkingData(float deltaTime)
{
    hkLocalArray<hkbCharacter *> activeCharacters(m_characters.getSize());
    if (m_simulationState.val() != 1 && m_simulationState.val() != 3)
    {
        for (int i = 0; i < m_characters.getSize(); ++i)
        {
            hkbCharacter *character = m_characters[i];
            const hkRefPtr<hkbCharacterSetup> &characterSetup = character->m_setup;
            if (character->m_behaviorGraph && characterSetup->m_animationSkeleton &&
                character->m_behaviorGraph->m_isActive)
            {
                const hkbCharacterStringData *strings = characterSetup->m_data->m_stringData;
                if (strings->m_animationBundleNameData.getSize() == 0 ||
                    strings->m_animationBundleNameData[0].m_assetNames.getSize() == 0 ||
                    character->getAnimationBindingSet()->m_bindings.getSize() != 0)
                {
                    activeCharacters.pushBack(m_characters[i]);
                }
            }
        }
    }
    m_workingData = new StepWorkingData;
    m_workingData->m_numCharacters = activeCharacters.getSize();
    m_workingData->m_deltaTime = deltaTime;
    if (m_workingData->m_numCharacters != 0)
    {
        m_workingData->m_contexts = hkAllocateChunk<hkbContext>(activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            new (&m_workingData->m_contexts[i])
                hkbContext(activeCharacters[i], m_physicsInterface, m_attachmentManager);
            m_workingData->m_contexts[i].m_sharedEventQueue = m_sharedEventQueue;
        }
        m_workingData->m_generatorOutputs =
            hkAllocateChunk<hkbGeneratorOutput>(activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            hkbGeneratorOutput::OutputSetup setup = activeCharacters[i]->getOutputSetup();
            new (&m_workingData->m_generatorOutputs[i]) hkbGeneratorOutput(setup);
        }
        m_workingData->m_generateWorkingData = hkAllocateChunk<hkbBehaviorGraph::GenerateWorkingData>(
            activeCharacters.getSize(), HK_MEMORY_CLASS_BEHAVIOR);
        for (int i = 0; i < activeCharacters.getSize(); ++i)
        {
            new (&m_workingData->m_generateWorkingData[i]) hkbBehaviorGraph::GenerateWorkingData(
                *activeCharacters[i]->m_behaviorGraph, m_workingData->m_contexts[i],
                m_workingData->m_generatorOutputs[i]);
            m_workingData->m_generateWorkingData[i].m_setCharacterPose = false;
        }
    }
}
}   // namespace ns_hkbWorld_allocateWorkingData
#pragma pop_macro("s_alloc")
#pragma pop_macro("s_memoryRouter")

// @f4 0x1418c36a0
namespace ns_hkbWorld_applySceneModifiers {
class hkbSceneModifier;

class hkbCharacter;

class hkbContext {
public:
  hkbCharacter *m_character;
  char m_pad[0x58];
};

class hkbGeneratorOutput {
public:
  char m_pad[0x10];
};

struct hkbSceneCharacters {
  struct SceneCharacterInfo {
    hkbCharacter *m_character;
    hkbGeneratorOutput *m_generatorOutput;
    hkbContext *m_context;
  };
  hkbSceneCharacters();
  hkPointerMap<hkbCharacter *, hkbGeneratorOutput *> m_characterOutputs;
  hkArray<SceneCharacterInfo *> m_characterInfos;
  bool m_isPhysicsUpdated;
};

class hkbSceneModifierUtils {
public:
  static void applySceneModifiers(hkbSceneCharacters &sceneCharacters, hkbSceneModifier **sceneModifiers,
                                  int numSceneModifiers, float timestep);
};

class hkbSceneModifier : public hkReferencedObject {
};

class hkbWorld : public hkReferencedObject {
public:
  hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;

protected:
  void applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                           int numCharacters);
};

// src: PC_PDB_2019 0x1418c36a0
void hkbWorld::applySceneModifiers(hkbContext *contexts, hkbGeneratorOutput *generatorOutputs, hkReal deltaTime,
                                   int numCharacters) {
  const int numSceneModifiers = m_sceneModifiers.getSize();
  if (numSceneModifiers > 0) {
    hkbSceneModifier **sceneModifiers = hkAllocateStack<hkbSceneModifier *>(numSceneModifiers);
    for (int i = 0; i < numSceneModifiers; i++) {
      sceneModifiers[i] = m_sceneModifiers[i];
    }
    {
    hkbSceneCharacters sceneCharacters;
    hkbSceneCharacters::SceneCharacterInfo *infos =
        hkAllocateStack<hkbSceneCharacters::SceneCharacterInfo>(numCharacters);
    for (int i = 0; i < numCharacters; i++) {
      infos[i].m_context = &contexts[i];
      infos[i].m_generatorOutput = &generatorOutputs[i];
      infos[i].m_character = contexts[i].m_character;
      sceneCharacters.m_characterInfos.pushBack(&infos[i]);
      sceneCharacters.m_characterOutputs.insert(contexts[i].m_character, infos[i].m_generatorOutput);
    }
    hkbSceneModifierUtils::applySceneModifiers(sceneCharacters, sceneModifiers, numSceneModifiers, deltaTime);
    hkDeallocateStack(infos, numCharacters);
    }
    hkDeallocateStack(sceneModifiers, numSceneModifiers);
  }
}
}   // namespace ns_hkbWorld_applySceneModifiers

// @f4 0x1418c3b50
namespace ns_hkbWorld_notifyListenersOfEvents {
// src: PC_PDB_2019 0x1418c3b50
struct _RTL_CRITICAL_SECTION;
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
}

class hkbNode { public: void** vtbl; };
class hkbEventPayload { public: void** vtbl; };

class hkbEvent {
public:
    hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}

    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

template <typename T>
class hkQueue {
public:
    hkQueue();
    ~hkQueue();

    void dequeue(T& element) {
        element = m_data[m_head];
        m_head++;
        if (m_head == m_capacity) {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

template <> hkQueue<hkbEvent>::hkQueue();
template <> hkQueue<hkbEvent>::~hkQueue();

class hkbEventQueue : public hkQueue<hkbEvent> {
public:
    void enqueueAll(hkbEventQueue& other);
};

class hkbCharacter;

struct hkbWorldListener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void onEvent(hkbCharacter& character, const hkbEvent& event, bool isFromBehavior);
};

class hkbWorld {
protected:
    void notifyListenersOfEvents(hkbCharacter& character, hkbEventQueue& eventQueue, bool isFromBehavior);
public:

    void* m_vtbl;
    void* m_memSizeAndFlags;
    void* m_reserved[4];
    hkbWorldListener** m_listenersData;
    int m_listenersSize;
    int m_listenersCap;
    void* m_worldState[25];
    _RTL_CRITICAL_SECTION* m_criticalSection;
};

void hkbWorld::notifyListenersOfEvents(hkbCharacter& character, hkbEventQueue& eventQueue, bool isFromBehavior) {
    if (m_criticalSection) {
        EnterCriticalSection(m_criticalSection);
    }
    for (int i = 0; i < m_listenersSize; ++i) {
        hkbEventQueue localQueue;
        localQueue.enqueueAll(eventQueue);
        while (localQueue.m_elementsInUse != 0) {
            hkbEvent ev;
            localQueue.dequeue(ev);
            m_listenersData[i]->onEvent(character, ev, isFromBehavior);
        }
    }
    if (m_criticalSection) {
        LeaveCriticalSection(m_criticalSection);
    }
}
}   // namespace ns_hkbWorld_notifyListenersOfEvents

// @f4 0x1418c3cb0
namespace ns_hkbWorld_transferSharedEvents {
class hkbEventQueue;

class hkbCharacter {
public:
  char m_pad[0xb8];
  hkbEventQueue *m_eventQueue;
};

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};

class hkbSharedEventQueue {
public:
  void sortDeterministically(const hkPointerMap<const hkbCharacter *, int> &characterToId);
  void transferEvents(const hkPointerMap<const hkbCharacter *, hkbEventQueue *> &characterToEventQueue);
  void *m_events;
  int m_numEvents;
};

struct hkbCharacterData {
  hkbCharacter *m_character;
  char m_pad[0x58];
};

struct hkbCharacterList {
  hkbCharacterData *m_data;
  char m_pad[0x10];
  int m_size;
};

class hkbWorld {
public:
  void transferSharedEvents();

protected:
  char m_pad0[0x100];
  hkbCharacterList *m_characters;
  char m_pad1[8];
  hkbSharedEventQueue *m_sharedEventQueue;
};

// src: PC_PDB_2019 0x1418c3cb0
void hkbWorld::transferSharedEvents() {
  if (m_sharedEventQueue->m_numEvents > 0) {
    hkLocalPointerMap<const hkbCharacter *, hkbEventQueue *> characterToEventQueue(m_characters->m_size);
    hkLocalPointerMap<const hkbCharacter *, int> characterToId(m_characters->m_size);
    for (int i = 0; i < m_characters->m_size; i++) {
      const hkbCharacter *character = m_characters->m_data[i].m_character;
      characterToEventQueue.insert(character, character->m_eventQueue);
      characterToId.insert(character, i);
    }
    m_sharedEventQueue->sortDeterministically(characterToId);
    m_sharedEventQueue->transferEvents(characterToEventQueue);
  }
}
}   // namespace ns_hkbWorld_transferSharedEvents

// @f4 0x1418c4880
namespace ns_hkLocalArray_hkbCharacter_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbCharacter;

// src: PC_PDB_2019 0x1418c4880
template <>
hkLocalArray<hkbCharacter*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbCharacter*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbCharacter_ctor

// @f4 0x1418c4f80
namespace ns_hkLocalArray_hkbCharacter_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbCharacter;

// src: PC_PDB_2019 0x1418c4f80
template <>
hkLocalArray<hkbCharacter*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbCharacter_dtor
