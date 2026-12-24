// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1418c6a30
namespace ns_hkbAttachmentManager_attach {
// src: PC_PDB_2019 0x1418c6a30
// src: Havok Content Tools 2012.1.0 (ref-count and allocation patterns)

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

union RefCountData {
    volatile long combined;
    struct {
        volatile int16_t refCount;
        uint16_t memSizeAndFlags;
    } part;
};

struct hkReferencedObject {
    void** vtable;
    RefCountData refCountData;
};

inline void addReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old + 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old)
            return;
    }
}

inline void removeReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old - 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old) {
            if ((uint16_t)value == 0)
                ((void (*)(hkReferencedObject*))obj->vtable[3])(obj);
            return;
        }
    }
}

struct hkbAttachmentTargets {
    uint8_t reserved[96];
    hkbAttachmentTargets();
    hkbAttachmentTargets& operator=(const hkbAttachmentTargets&);
};

struct hkbAttachmentSetup : hkReferencedObject {
    uint8_t reserved[0x30 - sizeof(hkReferencedObject)];
};

struct hkRefPtr {
    hkReferencedObject* ptr;
    hkRefPtr() : ptr(0) {}
    void clear() { hkReferencedObject* old = ptr; if (old) removeReference(old); ptr = 0; }
};

struct hkbAttachmentInstance {
    hkbAttachmentSetup* m_setup;
    hkbAttachmentTargets m_targets;
    float m_timeAttached;
    uint8_t reserved[4];
    hkRefPtr m_constraint;

    hkbAttachmentInstance();
    static void* operator new(size_t size) throw();
};

struct AllocatorVtable {
    void* reserved;
    void* (__fastcall* allocate)(void* self, size_t size);
};
struct Allocator {
    AllocatorVtable* vtable;
};

inline void* hkbAttachmentInstance::operator new(size_t size) throw()
{
    void* tls = TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = *(Allocator**)((char*)tls + 0x58);
    return allocator->vtable->allocate(allocator, size);
}

inline hkbAttachmentInstance::hkbAttachmentInstance()
{
}

class hkbAttachmentManager {
public:
    hkbAttachmentInstance* attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets);
private:
    void insert(hkbAttachmentInstance* instance);
    void addConstraint(hkbAttachmentInstance* instance);
};

hkbAttachmentInstance* hkbAttachmentManager::attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets)
{
    hkbAttachmentInstance* instance = new hkbAttachmentInstance;
    instance->m_setup = setup;
    instance->m_targets = targets;
    instance->m_timeAttached = 0.0f;
    instance->m_constraint.clear();
    addReference(setup);
    insert(instance);
    addConstraint(instance);
    return instance;
}
}   // namespace ns_hkbAttachmentManager_attach

// @f4 0x1418c6c80
namespace ns_hkbAttachmentManager_detachCharacter {
class hkbCharacter;
class hkbPhysicsInterface;

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkbAttachmentInstance {
  char m_pad[0x28];
  hkbCharacter *m_characterA;
  char m_pad2[0x28];
  hkbCharacter *m_characterB;
};

class hkbAttachmentManager {
public:
  void detachCharacter(hkbCharacter *character);
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment) throw();
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6c80
void hkbAttachmentManager::detachCharacter(hkbCharacter *character)
{
  const int count = m_attachments.getSize();
  hkLocalArray<hkbAttachmentInstance *> toDetach(count);
  for (int i = 0; i < count; i++) {
    hkbAttachmentInstance *attachment = m_attachments[i];
    if (attachment->m_characterA == character || attachment->m_characterB == character) {
      toDetach.pushBack(attachment);
    }
  }
  const int num = toDetach.getSize();
  for (int i = 0; i < num; i++) {
    detach(toDetach[i], false);
  }
}
}   // namespace ns_hkbAttachmentManager_detachCharacter

// @f4 0x1418c6ff0
namespace ns_hkbAttachmentManager_insert {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hkbAttachmentSetup;

struct hkbAttachmentInstance
{
    char pad00[0x28];
    void* m_key28;                      // 0x28
    char pad30[0x28];
    void* m_key58;                      // 0x58
    char pad60[0x18];
};

struct hkCriticalSectionLock
{
    explicit hkCriticalSectionLock(void*& section) throw() : m_section(section) { EnterCriticalSection(m_section); }
    ~hkCriticalSectionLock() throw() { LeaveCriticalSection(m_section); }
    void*& m_section;
};

class hkbAttachmentManager
{
public:
    void insert(hkbAttachmentInstance* attachment);

    hkbAttachmentInstance** m_data;     // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    void* m_physicsInterface;           // 0x10
    void* m_criticalSection;            // 0x18
};

// src: PC_PDB_2019 0x1418c6ff0
void hkbAttachmentManager::insert(hkbAttachmentInstance* attachment)
{
    hkCriticalSectionLock lock(m_criticalSection);
    if (attachment->m_key58)
    {
        const int count = m_size;
        for (int i = 0; i < count; ++i)
        {
            hkbAttachmentInstance* existing = m_data[i];
            if (attachment->m_key58 == existing->m_key28)
            {
                m_data[i] = attachment;
                attachment = existing;
            }
        }
    }
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
    m_data[m_size++] = attachment;
}
}   // namespace ns_hkbAttachmentManager_insert

// @f4 0x1418c8590
namespace ns_hkLocalArray_hkbAttachmentInstance_ctor {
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

struct hkbAttachmentInstance;

// src: PC_PDB_2019 0x1418c8590
template <>
hkLocalArray<hkbAttachmentInstance*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbAttachmentInstance*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbAttachmentInstance_ctor

// @f4 0x1418c8650
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbAttachmentTargets_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};
class hkLocalFrame;
class hkbCharacter;
class hkbRigidBody : public hkReferencedObject {
};
// Something a character can reach for: a local frame, a rigid body or a bone.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    // Points at nothing.  src: reasoned
    HK_FORCE_INLINE void clear()
    {
        m_frame = 0;
        m_rigidBody = 0;
        m_animationBoneIndex = -1;
        m_character = 0;
    }
    hkLocalFrame* m_frame;                  // +10
    hkRefPtr<hkbRigidBody> m_rigidBody;     // +18  name and type src: reasoned
    hkbCharacter* m_character;              // +20
    short m_animationBoneIndex;             // +28
};

// The handles of an attachment: the object attached and what it is attached to.
// src: PC_PDB_2019 (class name, field names and types of 0x1418c8650)
struct hkbAttachmentTargets {
    hkbAttachmentTargets();

    hkbHandle m_attacherHandle;   // +00
    hkbHandle m_attacheeHandle;   // +30
};

// Makes targets with both handles pointing at nothing.
// src: PC_PDB_2019 0x1418c8650
hkbAttachmentTargets::hkbAttachmentTargets()
{
    m_attacherHandle.clear();
    m_attacheeHandle.clear();
}
}   // namespace ns_hkbAttachmentTargets_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418c87c0
namespace ns_hkLocalArray_hkbAttachmentInstance_dtor {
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

struct hkbAttachmentInstance;

// src: PC_PDB_2019 0x1418c87c0
template <>
hkLocalArray<hkbAttachmentInstance*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbAttachmentInstance_dtor

// @f4 0x1418c88e0
namespace ns_hkbAttachmentTargets_dtor {
// src: PC_PDB_2019 (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void unk08();
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return static_cast<uint16_t>(m_memSizeAndRefCount >> 16); }

    // src: PC_PDB_2019 0x1400273b0
    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    mutable long m_memSizeAndRefCount;
};

// src: PC_PDB_2019 (class name)
template <class TYPE>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    hkLocalFrame* m_frame;                       // src: reasoned name
    hkRefPtr<hkReferencedObject> m_rigidBody;    // src: reasoned name
    hkbCharacter* m_character;                   // src: reasoned name
    int16_t m_animationBoneIndex;                // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hkbAttachmentTargets {
    ~hkbAttachmentTargets();

    hkbHandle m_attacherHandle;  // src: reasoned name
    hkbHandle m_attacheeHandle;  // src: reasoned name
};

// src: PC_PDB_2019 0x1418c88e0
hkbAttachmentTargets::~hkbAttachmentTargets()
{
}
}   // namespace ns_hkbAttachmentTargets_dtor
