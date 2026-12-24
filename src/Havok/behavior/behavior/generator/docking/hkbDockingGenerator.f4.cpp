// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ecf840
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbDockingGenerator_ctor {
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
// The kinds of behavior nodes.  src: PC_PDB_2019 (enum name)
enum hkbNodeType {
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_DOCKING_GENERATOR = 0xb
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
// A rotation.  src: modding community (Buffout 4 PDB)
// Entry of Havok's vector constant table: the identity rotation (0, 0, 0, 1).  src: reasoned (value read from the
// game's data; the symbol map has no name for it)
extern __m128 g_vectorfConstants_32_m128_f32_0;
class hkQuaternionf {
public:
    HK_FORCE_INLINE void setIdentity() { m_vec.m_quad = g_vectorfConstants_32_m128_f32_0; }
    hkVector4f m_vec;
};
// HK_INTERVAL_UNINITALIZED: the value of an interval time that has not been set.  src: PC_PDB_2019 (data name; the
// symbol map has no entry for it, so the address name is kept)
extern float HK_INTERVAL_UNINITALIZED;
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
class hkFlags {
public:
    HK_FORCE_INLINE hkFlags(STORAGE s) : m_storage(s) {}
    STORAGE m_storage;
};

// Docks a bone of its child to a target.  src: PC_PDB_2019 (class name, field names and types of 0x141ecf900)
class hkbDockingGenerator : public hkbGenerator {
public:
    enum BlendType { BLEND_TYPE_BLEND_IN = 0, BLEND_TYPE_FULL_ON = 1 };
    enum DockingFlagBits { FLAG_NONE = 0, FLAG_DOCK_TO_ANIMATION = 1, FLAG_USE_INTERVAL = 2, FLAG_USE_GLOBAL = 4 };

    // src: PC_PDB_2019 0x141ecf840
    hkbDockingGenerator();

    short m_dockingBone;                 // +88
    hkVector4f m_translationOffset;      // +90
    hkQuaternionf m_rotationOffset;      // +A0
    hkEnum<BlendType, signed char> m_blendType;      // +B0
    hkFlags<DockingFlagBits, unsigned short> m_flags;  // +B2
    hkRefPtr<hkbGenerator> m_child;      // +B8
    int m_intervalStart;                 // +C0
    int m_intervalEnd;                   // +C4
    float m_localTime;                   // +C8
    float m_previousLocalTime;           // +CC
    float m_intervalStartLocalTime;      // +D0
    float m_intervalEndLocalTime;        // +D4
};

// Makes a docking generator with no child, docked fully on to its animation, with no offset.
// src: PC_PDB_2019 0x141ecf840
hkbDockingGenerator::hkbDockingGenerator() :
    hkbGenerator(HKB_NODE_TYPE_DOCKING_GENERATOR), m_dockingBone(-1), m_blendType(BLEND_TYPE_FULL_ON),
    m_flags(FLAG_DOCK_TO_ANIMATION), m_child(), m_intervalStart(-1), m_intervalEnd(-1), m_localTime(0.0f),
    m_previousLocalTime(0.0f), m_intervalStartLocalTime(HK_INTERVAL_UNINITALIZED), m_intervalEndLocalTime(HK_INTERVAL_UNINITALIZED)
{
    m_translationOffset.m_quad = _mm_setzero_ps();
    m_rotationOffset.setIdentity();
}
}   // namespace ns_hkbDockingGenerator_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecf900
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbDockingGenerator_ctor_2 {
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
class hkbNode : public hkbBindable {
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
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// HK_INTERVAL_UNINITALIZED: the value of an interval time that has not been set.  src: PC_PDB_2019 (data name; the
// symbol map has no entry for it, so the address name is kept)
extern float HK_INTERVAL_UNINITALIZED;
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
class hkFlags {
public:
    STORAGE m_storage;
};

// Docks a bone of its child to a target.  src: PC_PDB_2019 (class name, field names and types of 0x141ecf900)
class hkbDockingGenerator : public hkbGenerator {
public:
    enum BlendType { BLEND_TYPE_BLEND_IN = 0, BLEND_TYPE_FULL_ON = 1 };
    enum DockingFlagBits { FLAG_NONE = 0, FLAG_DOCK_TO_ANIMATION = 1, FLAG_USE_INTERVAL = 2, FLAG_USE_GLOBAL = 4 };

    // src: PC_PDB_2019 0x141ecf900
    hkbDockingGenerator(const hkbDockingGenerator& dockingGen);

    short m_dockingBone;                 // +88
    hkVector4f m_translationOffset;      // +90
    hkQuaternionf m_rotationOffset;      // +A0
    hkEnum<BlendType, signed char> m_blendType;      // +B0
    hkFlags<DockingFlagBits, unsigned short> m_flags;  // +B2
    hkRefPtr<hkbGenerator> m_child;      // +B8
    int m_intervalStart;                 // +C0
    int m_intervalEnd;                   // +C4
    float m_localTime;                   // +C8
    float m_previousLocalTime;           // +CC
    float m_intervalStartLocalTime;      // +D0
    float m_intervalEndLocalTime;        // +D4
};

// src: PC_PDB_2019 0x141ecf900
hkbDockingGenerator::hkbDockingGenerator(const hkbDockingGenerator& dockingGen) :
    hkbGenerator(dockingGen), m_dockingBone(dockingGen.m_dockingBone), m_translationOffset(dockingGen.m_translationOffset),
    m_rotationOffset(dockingGen.m_rotationOffset), m_blendType(dockingGen.m_blendType), m_flags(dockingGen.m_flags),
    m_child(dockingGen.m_child), m_intervalStart(dockingGen.m_intervalStart), m_intervalEnd(dockingGen.m_intervalEnd), m_localTime(0.0f),
    m_previousLocalTime(0.0f), m_intervalStartLocalTime(HK_INTERVAL_UNINITALIZED),
    m_intervalEndLocalTime(HK_INTERVAL_UNINITALIZED)
{
}
}   // namespace ns_hkbDockingGenerator_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0330
namespace ns_hkbDockingGenerator_findFirstLeafWardClip {
// src: Havok 2014.1.0 SDK (Common/Base/Container/LocalArray/hkLocalArray.h, hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : nullptr);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbNode;
struct hkbSyncVariableSetup;
class hkbEvent;

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR,
    HKB_NODE_TYPE_BLENDER_GENERATOR,
    HKB_NODE_TYPE_CLIP_GENERATOR
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNodeInfo.h, hkbNodeChildInfo)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbBindable.h, hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

    void* m_variableBindingSet;   // 0x10
    hkArray<hkbBindable*> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNode)
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlagBits
    {
        FLAG_ACTIVE_ONLY = 0x1,
        FLAG_GENERATORS_ONLY = 0x2,
        FLAG_IGNORE_REFERENCED_BEHAVIORS = 0x4
    };
    typedef int GetChildrenFlags;

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos);

        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(GetChildrenFlags flags);
    virtual void getChildren(GetChildrenFlags flags, ChildrenInfo& childrenInfo);

    hkbNodeType getType() const { return m_type; }

    hkUlong m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkUint16 m_id;   // 0x40
    hkInt8 m_cloneState;   // 0x42
    hkEnum<hkbNodeType, hkUint8> m_type;   // 0x43
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.inl, hkbNode::ChildrenInfo)
__forceinline hkbNode::ChildrenInfo::ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos)
    : m_childInfos(childInfos)
{
}

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Character/hkbCharacter.h, hkbCharacter); offsets from the PDB layout
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }

    hkArray<hkbCharacter*> m_nearbyCharacters;   // 0x10
    hkUlong m_userData;   // 0x20
    hkInt16 m_currentLod;   // 0x28
    hkInt16 m_numTracksInLod;   // 0x2a
    void* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    void* m_ragdollDriver;   // 0x40
    void* m_ragdollInterface;   // 0x48
    void* m_characterControllerDriver;   // 0x50
    void* m_footIkDriver;   // 0x58
    void* m_handIkDriver;   // 0x60
    void* m_dockingDriver;   // 0x68
    void* m_aiControlDriver;   // 0x70
    void* m_setup;   // 0x78
    hkbBehaviorGraph* m_behaviorGraph;   // 0x80
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.h, hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;

    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.inl, hkbContext::getRootBehavior)
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
    return m_rootBehavior != nullptr ? m_rootBehavior : m_character->getBehavior();
}

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Generator/Docking/hkbDockingGenerator.h)
class hkbDockingGenerator : public hkbGenerator
{
protected:
    hkbClipGenerator* findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const;
};

hkbClipGenerator* hkbDockingGenerator::findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const
{
    hkbNode* nodeClone = context.getRootBehavior()->getNodeClone(node);

    if (nodeClone == nullptr || nodeClone->getType() != HKB_NODE_TYPE_CLIP_GENERATOR)
    {
        const hkbNode::GetChildrenFlags flags = hkbNode::FLAG_ACTIVE_ONLY | hkbNode::FLAG_IGNORE_REFERENCED_BEHAVIORS;
        int maxChildren = nodeClone->getMaxNumChildren(flags);
        hkLocalArray<hkbNodeChildInfo> childInfos(maxChildren);
        hkbNode::ChildrenInfo children(childInfos);
        nodeClone->getChildren(flags, children);

        if (children.m_childInfos.getSize() != 1)
        {
            for (int i = 0; i < children.m_childInfos.getSize(); i++)
            {
                hkbNode* childClone = context.getRootBehavior()->getNodeClone(children.m_childInfos[i].m_node);

                if (childClone != nullptr && childClone->getType() == HKB_NODE_TYPE_CLIP_GENERATOR)
                {
                    return static_cast<hkbClipGenerator*>(childClone);
                }
            }

            return nullptr;
        }

        return findFirstLeafWardClip(context, children.m_childInfos[0].m_node);
    }

    return static_cast<hkbClipGenerator*>(nodeClone);
}
}   // namespace ns_hkbDockingGenerator_findFirstLeafWardClip

// @f4 0x141ed0700
namespace ns_hkbDockingGenerator_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_referenceCount)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_memSizeAndFlags;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndFlags, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_memSizeAndFlags;     // 0x08
    uint16_t m_referenceCount;      // 0x0a
};

class hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator();

    char pad10[0x88 - 0x10];
};

template <class T>
struct hkRefPtr
{
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbDockingGenerator : public hkbGenerator
{
public:

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkbDockingGenerator* object = static_cast<hkbDockingGenerator*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_referenceCount == 0xFFFF ? (int)nbytes : object->m_referenceCount);
    }

    void* hkbDockingGenerator_scalar_deleting_dtor(uint32_t flags);

    char pad88[0xb8 - 0x88];
    hkRefPtr<hkbGenerator> m_child;     // 0xb8
    char padc0[0xe0 - 0xc0];
};

// src: PC_PDB_2019 0x141ed0700
void* hkbDockingGenerator::hkbDockingGenerator_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbDockingGenerator::~hkbDockingGenerator();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbDockingGenerator_scalar_deleting_dtor
