// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141ed07f0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbExpressionDataArray_ctor {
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

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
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
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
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
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const hkStringPtr& string);
    const char* m_stringAndFlag;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
// One expression and where its result goes.  src: PC_PDB_2019 (struct name)
struct hkbExpressionData {
    enum ExpressionEventMode {
        EVENT_MODE_SEND_ONCE = 0,
        EVENT_MODE_SEND_ON_TRUE = 1,
        EVENT_MODE_SEND_ON_FALSE_TO_TRUE = 2,
        EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE = 3
    };
    HK_FORCE_INLINE hkbExpressionData(const hkbExpressionData& data) :
        m_expression(data.m_expression), m_assignmentVariableIndex(data.m_assignmentVariableIndex),
        m_assignmentEventIndex(data.m_assignmentEventIndex), m_eventMode(data.m_eventMode),
        m_raisedEvent(data.m_raisedEvent), m_wasTrueInPreviousFrame(data.m_wasTrueInPreviousFrame)
    {
    }
    HK_FORCE_INLINE hkbExpressionData& operator=(const hkbExpressionData& data)
    {
        m_expression = data.m_expression;
        m_assignmentVariableIndex = data.m_assignmentVariableIndex;
        m_assignmentEventIndex = data.m_assignmentEventIndex;
        m_eventMode = data.m_eventMode;
        m_raisedEvent = data.m_raisedEvent;
        m_wasTrueInPreviousFrame = data.m_wasTrueInPreviousFrame;
        return *this;
    }
    hkStringPtr m_expression;                                 // +00
    int m_assignmentVariableIndex;                            // +08
    int m_assignmentEventIndex;                               // +0C
    hkEnum<ExpressionEventMode, signed char> m_eventMode;     // +10
    hkBool m_raisedEvent;                                     // +11
    hkBool m_wasTrueInPreviousFrame;                          // +12
};

// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141ed07f0
    hkbExpressionDataArray(const hkbExpressionDataArray& that);

    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;  // +10
};

// src: PC_PDB_2019 0x141ed07f0
hkbExpressionDataArray::hkbExpressionDataArray(const hkbExpressionDataArray& that) : hkReferencedObject(that)
{
    m_expressionsData = that.m_expressionsData;
}
}   // namespace ns_hkbExpressionDataArray_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0a90
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEvaluateExpressionModifier_ctor_2 {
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
// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkbExpressionDataArray(const hkbExpressionDataArray& that);
    uint8_t pad10[0x10];
};
class hkbCompiledExpressionSet : public hkReferencedObject {
};

// Evaluates expressions and writes the results to variables or events.  src: PC_PDB_2019 (class name, field names and types of 0x141ed0a90)
class hkbEvaluateExpressionModifier : public hkbModifier {
public:
    // The state of one expression.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct InternalExpressionData {
        uint8_t pad00[2];
    };

    // src: PC_PDB_2019 0x141ed0a90
    hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod);

    hkRefPtr<hkbExpressionDataArray> m_expressions;                                  // +58
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;                      // +60
    hkArray<InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // +68
};

// Copies the evaluateExpressionModifier with its own copy of the expressions.  src: PC_PDB_2019 0x141ed0a90
hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod) :
    hkbModifier(evaluateExpressionMod), m_compiledExpressionSet(evaluateExpressionMod.m_compiledExpressionSet)
{
    // The game sets the second bit of the node's user data here.  src: reasoned
    m_userData |= 2;
    m_expressions.setAndDontIncrementRefCount(new hkbExpressionDataArray(*evaluateExpressionMod.m_expressions));
}
}   // namespace ns_hkbEvaluateExpressionModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed12d0
namespace ns_hkbEvaluateExpressionModifier_isValid {
// Havok Behavior: checks that every expression of an evaluate-expression modifier compiles.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b01e0
    hkStringPtr& operator=(const char* s);

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    // src: PC_PDB_2019 0x14175b8e0
    hkStringBuf(const hkStringPtr& s);

    // src: PC_PDB_2019 0x14175c4a0
    hkStringBuf& operator+=(const char* s);

    const char* cString() const { return m_string.m_data; }

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (namespace name)
namespace hkString {
    // src: PC_PDB_2019 0x141654810
    int sprintf(char* buf, const char* fmt, ...);
}

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;  // src: Havok
    uint32_t unk0c;
};

template <class V, class Allocator>
class hkStringMap;

class hkbContext;
class hkbCharacter;

// src: Havok (class name)
class hkbCompiledExpressionSet : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct Token {
        float m_data;      // src: Havok
        int8_t m_type;     // src: Havok
        int8_t m_operator; // src: Havok
        uint16_t unk06;
    };

    // src: PC_PDB_2019 0x141a62df0
    hkbCompiledExpressionSet();

    // src: PC_PDB_2019 0x141a62e30
    bool addExpression(const char* expression, hkStringMap<int, hkContainerHeapAllocator>* variableIndices,
                       hkStringMap<int, hkContainerHeapAllocator>* eventIndices, hkStringBuf& errorString);

    hkArray<Token> m_rpn;                  // src: Havok
    hkArray<int> m_expressionToRpnIndex;   // src: Havok
    int8_t m_numExpressions;               // src: Havok
};

// src: Havok (class name)
struct hkbExpressionData {
    hkStringPtr m_expression;         // src: Havok
    int m_assignmentVariableIndex;    // src: Havok
    int m_assignmentEventIndex;       // src: Havok
    uint64_t unk10;
};

// src: Havok (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData> m_expressionsData;  // src: Havok
};

// src: Havok (class name)
class hkbEvaluateExpressionModifier {
public:
    // src: PC_PDB_2019 0x141ed12d0
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    // src: PC_PDB_2019 0x141ed17c0
    static bool parseLHS(hkStringBuf& expression, hkStringBuf& errorString, int& eventIndex, int& variableIndex,
                         const hkbContext* context, const hkStringMap<int, hkContainerHeapAllocator>* variableIndices);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkbExpressionDataArray* m_expressions;  // src: Havok
};

extern const char str_Evaluating_Expression_at_index_d[];

// src: PC_PDB_2019 0x141ed12d0
bool hkbEvaluateExpressionModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_expressions && m_expressions->m_expressionsData.getSize() != 0) {
        hkStringBuf errorBuf;
        bool valid = true;
        hkbCompiledExpressionSet compiledSet;
        for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
            char prefix[100];
            hkString::sprintf(prefix, str_Evaluating_Expression_at_index_d, i);
            hkStringBuf message;
            message += prefix;
            hkStringBuf expression(m_expressions->m_expressionsData[i].m_expression);
            hkbExpressionData& data = m_expressions->m_expressionsData[i];
            bool ok = parseLHS(expression, message, data.m_assignmentEventIndex, data.m_assignmentVariableIndex, 0, 0);
            ok &= compiledSet.addExpression(expression.cString(), 0, 0, message);
            if (!ok) {
                errorBuf += message.cString();
                valid = false;
            }
        }
        if (!valid) {
            errorString = errorBuf.cString();
        }
        return valid;
    }
    return true;
}

}   // namespace ns_hkbEvaluateExpressionModifier_isValid

// @f4 0x141ed1e20
namespace ns_hkArrayUtil_constructWithArray_hkbExpressionData {
typedef signed char hkBool;

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);

private:
    const char* m_string;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    signed char m_eventMode;
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed1e20
template <>
void hkArrayUtil::constructWithArray<hkbExpressionData>(
    hkbExpressionData* t, int n, const hkbExpressionData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbExpressionData(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbExpressionData

// @f4 0x141ed23a0
#pragma push_macro("s_alloc")
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

struct hkbExpressionData
{
	hkStringPtr m_expression;
	int m_i0;
	int m_i1;
	char m_c0;
	char m_c1;
	char m_c2;
};

// src: PC_PDB_2019 0x141ed23a0
hkArray<hkbExpressionData,hkContainerHeapAllocator>& hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign(hkArray<hkbExpressionData,hkContainerHeapAllocator>* self, hkArray<hkbExpressionData,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("s_alloc")

// @f4 0x141ed27c0
namespace ns_hkArrayBase_hkbExpressionData_copyFromArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    uint8_t m_eventMode;
    uint8_t m_raisedEvent;
    uint8_t m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 0x141ed27c0
template <>
hkArrayBase<hkbExpressionData>&
hkArrayBase<hkbExpressionData>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbExpressionData>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbExpressionData));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbExpressionData_copyFromArray
