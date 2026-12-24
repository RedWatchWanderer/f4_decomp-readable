// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173a0c0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraph_ctor {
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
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
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a0c0
    hkbBehaviorGraph();

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an empty, inactive graph.
// src: PC_PDB_2019 0x14173a0c0
hkbBehaviorGraph::hkbBehaviorGraph() :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace ns_hkbBehaviorGraph_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14173a2b0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraph_ctor_hkbGenerator_hkbBehaviorGraphData {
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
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
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a2b0
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data);

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an inactive graph around a root generator and its data.
// src: PC_PDB_2019 0x14173a2b0
hkbBehaviorGraph::hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data) :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0), m_rootGenerator(rootGenerator), m_data(data),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace ns_hkbBehaviorGraph_ctor_hkbGenerator_hkbBehaviorGraphData
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14173a500
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraph_ctor_2 {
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
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
class hkPseudoRandomGenerator;
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x14173a500
    hkbBehaviorGraph(const hkbBehaviorGraph& that);

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Copies the graph; the new graph shares the template's generators and maps and starts inactive.
// src: PC_PDB_2019 0x14173a500
hkbBehaviorGraph::hkbBehaviorGraph(const hkbBehaviorGraph& that) :
    hkbGenerator(that), m_variableMode(that.m_variableMode), m_idToStateMachineTemplateMap(0),
    m_pseudoRandomGenerator(0), m_rootGenerator(that.m_rootGenerator), m_data(that.m_data),
    m_template(that.m_template), m_rootGeneratorClone(0), m_activeNodes(0), m_globalTransitionData(0),
    m_eventIdMap(that.m_eventIdMap), m_attributeIdMap(that.m_attributeIdMap), m_variableIdMap(that.m_variableIdMap),
    m_characterPropertyIdMap(that.m_characterPropertyIdMap), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(that.m_isLinked), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_stateOrTransitionChanged(false)
{
}
}   // namespace ns_hkbBehaviorGraph_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14173b260
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace ns_hkbBehaviorGraph_update {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_lt[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};

template <typename T> class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  hkQueue<hkbEvent> m_queue;
};

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  mutable const void *m_nodeToIndexMap;
  mutable hkbEventQueue *m_eventQueue;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_IGNORE_EVENTS = 1, FLAG_IS_GENERATOR = 1 << 1 };
  hkFlags<Flags, hkInt8> m_flags;
  bool ignoreEvents() const { return m_flags.anyIsSet(FLAG_IGNORE_EVENTS); }
  bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *character, hkStringPtr &errorString) const;
  virtual void precompute(const hkbContext &);
  virtual void cloneNode();
  virtual void createInternalState();
  virtual void getInternalState();
  virtual void getInternalStateUser();
  virtual void setInternalState();
  virtual void setInternalStateUser();
  virtual void getActiveEvents();
  virtual void getActiveVariablesSpecial();
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbGenerator : public hkbNode {
public:
  virtual void generate();
  virtual bool canRecycleOutput() const;
  virtual void updateSync(const hkbContext &);
  virtual void setLocalTime(const hkbContext &, hkReal);
  virtual void startEcho(hkReal);
  virtual void preUpdate(const hkbContext &context, hkReal timestep);
};

class hkbModifier : public hkbNode {};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep,
                     hkbSyncVariableSetup &syncVariableSetup) throw();
};

class hkbBehaviorGraph {
public:
  virtual void update(const hkbContext &context, hkReal timestep);

private:
  void copyVariablesToMembersRoot(const hkbContext &context, bool reverse, bool onlyEnable) throw();
  void updateActiveNodes(const hkbContext &context,
                         hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> *nodeIdToInternalState) throw();
  void updateSyncOnActiveNodes(const hkbContext &context) throw();
  void computeTimestepForActiveNodes(float rootTimestep, float *nodeTimesteps) throw();
  void processEventlessGlobalTransitions(const hkbContext &context) throw();

  char m_pad[0xe0 - 8];
  hkArray<hkbNodeInfo *> *m_activeNodes;
  char m_pad2[0x1ac - 0xe8];
  hkBool m_updateActiveNodes;
  hkBool m_updateActiveNodesForEnable;
  hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x14173b260
void hkbBehaviorGraph::update(const hkbContext &context, hkReal timestep) {
  if (context.m_behavior) {
    return;
  }
  TIMER_LIST("LthkbBehaviorGraph::update", "StcopyVariablesToMembersRoot")
  copyVariablesToMembersRoot(context, false, true);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes1")
    updateActiveNodes(context, 0);
    TIMER_INTERN("StupdateSyncOnActiveNodes")
    updateSyncOnActiveNodes(context);
  }
  const int numActiveNodes = m_activeNodes->getSize();
  TIMER_INTERN("StcomputeTimestepForActiveNodes")
  hkReal *nodeTimesteps = hkAllocateStack<hkReal>(numActiveNodes);
  computeTimestepForActiveNodes(timestep, nodeTimesteps);
  TIMER_INTERN("StpreUpdate")
  {
  hkStringPtr errorString;
  {
    hkbEventQueue preUpdateEvents;
    for (int i = numActiveNodes - 1; i >= 0; i--) {
      hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
      if (nodeInfo->isGenerator()) {
        if (!m_checkNodeValidity || nodeInfo->m_nodeClone->isValid(context.m_character, errorString)) {
          context.m_behavior = nodeInfo->m_behavior;
          hkbEventQueue *oldEventQueue = context.m_eventQueue;
          if (nodeInfo->ignoreEvents()) {
            context.m_eventQueue = &preUpdateEvents;
          }
          static_cast<hkbGenerator *>(nodeInfo->m_nodeClone)->preUpdate(context, nodeTimesteps[i]);
          context.m_eventQueue = oldEventQueue;
        }
      }
    }
    context.m_behavior = 0;
  }
  TIMER_INTERN("StUpdateNodes")
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*this);
  syncVariableSetup.setCharacterSetup(*context.m_character->m_setup);
  hkbBehaviorGraph *currentBehavior = 0;
  for (int i = 0; i < numActiveNodes; i++) {
    hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
    const hkReal nodeTimestep = nodeTimesteps[i];
    hkbNode *node = nodeInfo->m_nodeClone;
    context.m_behavior = nodeInfo->m_behavior;
    if (nodeInfo->m_behavior != currentBehavior) {
      currentBehavior = nodeInfo->m_behavior;
      syncVariableSetup.setCurrentBehavior(*currentBehavior);
    }
    hkbEventQueue *oldEventQueue = context.m_eventQueue;
    hkbEventQueue updateEvents;
    if (nodeInfo->ignoreEvents()) {
      context.m_eventQueue = &updateEvents;
    }
    if (!(node->m_userData & 1)) {
      if (nodeInfo->isGenerator()) {
        TIMER_LIST("Ltupdate single generator", "StcopyVariablesToMembers")
        const hkBool32 hasBindings = node->copyVariablesToMembers(syncVariableSetup, *this, false);
        if (!m_checkNodeValidity || node->isValid(context.m_character, errorString)) {
          TIMER_INTERN("Stupdate")
          node->update(context, nodeTimestep);
          if (hasBindings) {
            TIMER_INTERN("StcopyVariablesToMembers OUTPUT")
            node->copyVariablesToMembers(syncVariableSetup, *this, true);
          }
        }
        TIMER_INTERN(str_lt)
      } else {
        TIMER_INTERN("TthkbModifierUtils::update")
        hkbModifierUtils::update(context, *static_cast<hkbModifier *>(node), nodeTimestep, syncVariableSetup);
        TIMER_INTERN(str_Et)
      }
    }
    context.m_eventQueue = oldEventQueue;
  }
  context.m_behavior = 0;
  TIMER_INTERN("StprocessEventlessGlobalTransitions")
  processEventlessGlobalTransitions(context);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes2")
    updateActiveNodes(context, 0);
  }
  TIMER_INTERN("StupdateSyncOnActiveNodes2")
  updateSyncOnActiveNodes(context);
  TIMER_INTERN(str_lt)
  }
  hkDeallocateStack(nodeTimesteps, numActiveNodes);
}
}   // namespace ns_hkbBehaviorGraph_update
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x14173bce0
namespace ns_hkbBehaviorGraph_GlobalTransitionData_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t m_refCountAndSize;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkPodArray<T>)));
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    struct Dummy;
    typedef Dummy* Iterator;

    struct Pair {
        uint64_t key;
        uint64_t val;
    };

    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int32_t m_numElems;
    int32_t m_hashMod;

    __forceinline Iterator getIterator() const {
        int32_t i = 0;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline bool isValid(Iterator it) const {
        return static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) <= m_hashMod;
    }

    __forceinline Iterator getNext(Iterator it) const {
        int32_t i = static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) + 1;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline uint64_t getValue(Iterator it) const {
        return m_elem[static_cast<int32_t>(reinterpret_cast<intptr_t>(it))].val;
    }
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        uint8_t m_prefix[0x18];
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_eventToTransitionIndexMap;
        hkPodArray<int32_t>* m_eventlessTransitionIndices;
        uint64_t m_tail;
    };

    // src: PC_PDB_2019 0x14173bce0
    class GlobalTransitionData : public hkReferencedObject {
    public:
        virtual ~GlobalTransitionData();

        hkPodArray<StateMachineInfo> m_stateMachineInfos;
        hkPodArray<int32_t> m_eventlessGlobalTransitionStateMachineIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_idToStateMachineTemplateMap;
    };
};

// src: PC_PDB_2019 0x14173bce0
hkbBehaviorGraph::GlobalTransitionData::~GlobalTransitionData() {
    for (int i = 0; i < m_stateMachineInfos.m_size; ++i) {
        delete m_stateMachineInfos.m_data[i].m_eventlessTransitionIndices;
        delete m_stateMachineInfos.m_data[i].m_eventToTransitionIndexMap;
    }

    for (hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >::Iterator it = m_eventToStateMachineInfoIndices.getIterator();
         m_eventToStateMachineInfoIndices.isValid(it);
         it = m_eventToStateMachineInfoIndices.getNext(it)) {
        hkPodArray<int32_t>* arr = reinterpret_cast<hkPodArray<int32_t>*>(m_eventToStateMachineInfoIndices.getValue(it));
        delete arr;
    }
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_dtor

// @f4 0x14173c040
namespace ns_hkbBehaviorGraph_cloneShallow {
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkbVariableValueSet;


class hkbGenerator : public hkReferencedObject
{
protected:
    unsigned char m_nodeData[0x28];
    hkStringPtr m_name;
    unsigned char m_generatorData[0x38];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    hkbBehaviorGraph* cloneShallow(hkbGenerator* rootGenerator);
    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);
    void setGlobalTransitionData(GlobalTransitionData* data);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool cloning);

    typedef hkPointerMap<hkbGenerator*, hkbGenerator*> NodeCloneMap;

    unsigned char m_graphProperties[0x10];
    hkUint8 m_variableMode;
    unsigned char m_graphEvents[0x17];
    const void* m_sharedNodeData;
    unsigned char m_graphVariables[0x18];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    unsigned char m_activeNodeData[0x10];
    GlobalTransitionData* m_globalTransitionData;
    hkbSymbolIdMap* m_eventIdMap;
    hkbSymbolIdMap* m_attributeIdMap;
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;
    NodeCloneMap* m_nodeTemplateToClone;
    unsigned char m_runtimeData[0x88];
    hkUint16 m_nextUniqueIdForTransitionEffect;
};

// src: shared Havok symbol name
hkbBehaviorGraph* hkbBehaviorGraph::cloneShallow(hkbGenerator* rootGenerator)
{
    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootGenerator ? rootGenerator : m_rootGenerator.val(), m_data.val(), true);
    clone->m_name.setPointerAligned(m_name.cString());
    clone->m_variableMode = m_variableMode;
    clone->setEventIdMap(m_eventIdMap);
    clone->setAttributeIdMap(m_attributeIdMap);
    clone->setVariableIdMap(m_variableIdMap);
    clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    clone->setGlobalTransitionData(m_globalTransitionData);
    clone->m_nextUniqueIdForTransitionEffect = m_nextUniqueIdForTransitionEffect ? 0xfc00 : 0;
    clone->m_sharedNodeData = m_sharedNodeData;
    clone->m_template = this;
    clone->m_nodeTemplateToClone = new NodeCloneMap;
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_cloneShallow

// @f4 0x14173c200
namespace ns_hkbBehaviorGraph_cloneDeep {
// hkbBehaviorGraph::cloneDeep, written after the Havok 2014.1.0 SDK headers; private
// stand-ins until the shared headers have these Behavior classes.

class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkTypeInfoRegistry;
class hkaAnimationBinding;

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/hkClass.h
class hkClass
{
public:
    hkBool isSuperClass(const hkClass& cls) const;
};

extern const hkClass hkbGeneratorClass;
extern const hkClass hkbClipGeneratorClass;
extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern const hkClass hkbBehaviorGraphClass;
extern const hkClass hkbSequenceClass;

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
    virtual void unknown028() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkObjectCopier.h
class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
    };
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkDeepCopier.h
namespace hkDeepCopier
{
    void* deepCopy(const void* source, const hkClass& klass,
                          hkPointerMap<const void*, void*, hkContainerHeapAllocator>* copyFromOriginal,
                          hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                          hkFlags<hkObjectCopier::ObjectCopierFlagBits, hkUint32> flags);
}

class hkbNode : public hkReferencedObject
{
public:
    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    hkStringPtr m_name;
    uint64_t unk0x40;
    uint64_t unk48;
};

class hkbGenerator : public hkbNode
{
public:
    uint64_t unk0x50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    char m_pad[4];
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles);

    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const hkaAnimationBinding* m_binding;
    uint64_t unk0x40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void setAnimationControl(hkaDefaultAnimationControl* control);

    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    uint64_t unk88;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkbGenerator
{
public:
    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbBehaviorGraph* cloneDeep(bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
                                hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                                hkbGenerator* replacementRootGenerator,
                                hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>*
                                    behaviorToCloneMap);

    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isTemplate);

public:
    hkEnum<signed char, signed char> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    hkRefPtr<hkReferencedObject> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    void* m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<void*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

// src: PC_PDB_2019 0x14173c200
hkbBehaviorGraph* hkbBehaviorGraph::cloneDeep(
    bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
    hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
    hkbGenerator* replacementRootGenerator,
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>* behaviorToCloneMap)
{
    if (!vtableClassRegistry)
        vtableClassRegistry = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
    if (!loadedObjectRegistry)
        loadedObjectRegistry = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();

    if (!replacementRootGenerator)
        replacementRootGenerator = m_rootGenerator;

    hkPointerMap<const void*, void*, hkContainerHeapAllocator> copyFromOriginal;
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator> _behaviorToCloneMap;
    if (!behaviorToCloneMap)
        behaviorToCloneMap = &_behaviorToCloneMap;

    hkbBehaviorGraph* existing = behaviorToCloneMap->getWithDefault(this, 0);
    if (existing)
        return existing;

    hkbGenerator* rootClone = static_cast<hkbGenerator*>(
        hkDeepCopier::deepCopy(replacementRootGenerator, hkbGeneratorClass, &copyFromOriginal, vtableClassRegistry,
                               loadedObjectRegistry, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED));

    typedef hkPointerMap<const void*, void*, hkContainerHeapAllocator> CopyMap;
    for (CopyMap::Iterator it = copyFromOriginal.getIterator(); copyFromOriginal.isValid(it);
         it = copyFromOriginal.getNext(it)) {
        const void* original = copyFromOriginal.getKey(it);
        const hkClass* klass = vtableClassRegistry->getClassFromVirtualInstance(original);
        if (!klass)
            continue;

        if (copyAnimationBindings && hkbClipGeneratorClass.isSuperClass(*klass)) {
            const hkbClipGenerator* originalClip = static_cast<const hkbClipGenerator*>(original);
            const hkaDefaultAnimationControl* originalControl = originalClip->m_animationControl;
            if (originalControl) {
                hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(copyFromOriginal.getValue(it));
                hkaDefaultAnimationControl* control =
                    new hkaDefaultAnimationControl(originalControl->m_binding, true, -1);
                clip->setAnimationControl(control);
                control->removeReference();
            }
        }
        else if (copyReferencedBehaviors && hkbBehaviorReferenceGeneratorClass.isSuperClass(*klass)) {
            const hkbBehaviorReferenceGenerator* originalRef =
                static_cast<const hkbBehaviorReferenceGenerator*>(original);
            if (originalRef->m_behavior) {
                hkbBehaviorReferenceGenerator* ref =
                    static_cast<hkbBehaviorReferenceGenerator*>(copyFromOriginal.getValue(it));
                hkbBehaviorGraph* behavior = behaviorToCloneMap->getWithDefault(originalRef->m_behavior, 0);
                if (!behavior) {
                    behavior = originalRef->m_behavior->cloneDeep(copyAnimationBindings, copyIdMappers,
                                                                  copyReferencedBehaviors, vtableClassRegistry,
                                                                  loadedObjectRegistry, 0, behaviorToCloneMap);
                    behaviorToCloneMap->insert(originalRef->m_behavior, behavior);
                    ref->setBehavior(behavior);
                    behavior->removeReference();
                }
                else {
                    ref->setBehavior(behavior);
                }
            }
        }
        else if (copyIdMappers && hkbBehaviorGraphClass.isSuperClass(*klass)) {
            const hkbBehaviorGraph* originalGraph = static_cast<const hkbBehaviorGraph*>(original);
            if (originalGraph) {
                hkbBehaviorGraph* graph = static_cast<hkbBehaviorGraph*>(copyFromOriginal.getValue(it));
                graph->setEventIdMap(originalGraph->m_eventIdMap);
                graph->setAttributeIdMap(originalGraph->m_attributeIdMap);
                graph->setVariableIdMap(originalGraph->m_variableIdMap);
            }
        }
        else if (hkbSequenceClass.isSuperClass(*klass)) {
            const hkbSequence* originalSequence = static_cast<const hkbSequence*>(original);
            if (originalSequence) {
                hkbSequence* sequence = static_cast<hkbSequence*>(copyFromOriginal.getValue(it));
                sequence->m_eventIdMap = originalSequence->m_eventIdMap.val();
                sequence->m_variableIdMap = originalSequence->m_variableIdMap.val();
            }
        }
    }

    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootClone, m_data, true);
    clone->m_rootGeneratorClone = rootClone;
    rootClone->removeReference();
    clone->m_name = m_name;
    clone->m_variableMode = m_variableMode;
    if (copyIdMappers) {
        clone->setEventIdMap(m_eventIdMap);
        clone->setAttributeIdMap(m_attributeIdMap);
        clone->setVariableIdMap(m_variableIdMap);
        clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    }
    behaviorToCloneMap->insert(this, clone);
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_cloneDeep

// @f4 0x14173c880
namespace ns_hkbBehaviorGraph_generate_bool {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_StgenerateInternal[];
extern const char str_StpostGenerate[];
extern const char str_lt[];

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void timerBeginList(const char* command, const char* firstTimer)
    {
        TimerBeginListCommand* timer = reinterpret_cast<TimerBeginListCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_name = firstTimer;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    struct TimerBeginListCommand : TimerCommand
    {
        const char* m_name;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
struct hkbNodeInfo;

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        GenerateWorkingData(hkbBehaviorGraph* graph, const hkbContext* context, hkbGeneratorOutput* output)
            : m_behavior(graph), m_context(context), m_output(output), m_activeNodes(0), m_outputBuffer(0),
              m_firstNodeIndex(0), m_lastNodeIndex(-1)
        {
            _mm_store_si128(reinterpret_cast<__m128i*>(&m_temporaryOutputs), _mm_setzero_si128());
        }

    private:
        struct TemporaryOutputs
        {
            hkbGeneratorOutput* m_output;
            float* m_nodeTimesteps;
        };

        hkPointerMap<hkbGenerator*, hkbGeneratorOutput*> m_nodeOutputs;
        hkbBehaviorGraph* m_behavior;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        hkArray<hkbNodeInfo*>* m_activeNodes;
        __declspec(align(16)) TemporaryOutputs m_temporaryOutputs;
        hkbGeneratorOutput* m_outputBuffer;
    public:
        float m_timeOffset;
    private:
        int m_firstNodeIndex;
        short m_lastNodeIndex;
    public:
        bool m_expandPartialPose;
        bool m_generateOnCpu;
    };

    void generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose, float timeOffset,
                  bool updateActiveNodes);
    void preGenerate(GenerateWorkingData& data, bool updateActiveNodes, bool setupCpuGenerate);
    void generateInternal(GenerateWorkingData& data);
    void postGenerate(GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x14173c880
void hkbBehaviorGraph::generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose,
                                float timeOffset, bool updateActiveNodes)
{
    hkMonitorStream::getInstance().timerBeginList("LthkbBehaviorGraph::generate", "StpreGenerate");
    GenerateWorkingData data(this, &context, &output);
    data.m_timeOffset = timeOffset;
    data.m_generateOnCpu = true;
    data.m_expandPartialPose = expandPartialPose;
    preGenerate(data, updateActiveNodes, true);
    hkMonitorStream::getInstance().addTimerCommand(str_StgenerateInternal);
    generateInternal(data);
    hkMonitorStream::getInstance().addTimerCommand(str_StpostGenerate);
    postGenerate(data);
    hkMonitorStream::getInstance().addTimerCommand(str_lt);
}
}   // namespace ns_hkbBehaviorGraph_generate_bool

// @f4 0x14173d510
namespace ns_hkbBehaviorGraph_startEchoOnSubgraph {
class hkbNode;
class hkbGenerator;

struct hkbNodeInfo
{
    char m_pad[0x3c];
    unsigned char m_flags;
    __forceinline void clearTouched() { m_flags &= 0xdf; }
};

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

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const throw();

private:
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* nodeClone, hkArray<hkbNodeInfo*>& touched, bool abStateMachinesOnly) throw();
    char m_pad[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d510
bool hkbBehaviorGraph::startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate)
{
    hkLocalArray<hkbNodeInfo*> touched(m_activeNodes->getSize());
    bool result = startEchoOnSubgraphInternal(echoDuration, getNodeClone(reinterpret_cast<hkbNode*>(generatorTemplate)), touched, false);
    const int count = touched.getSize();
    for (long long i = 0; i < count; i++)
    {
        touched.begin()[i]->clearTouched();
    }
    return result;
}
}   // namespace ns_hkbBehaviorGraph_startEchoOnSubgraph

// @f4 0x14173d6b0
namespace ns_hkbBehaviorGraph_startEchoOnSubStateMachines {
struct hkbNodeInfo
{
    enum { TOUCHED = 0x20 };
    char reserved[0x3c];
    unsigned char m_flags;
};

// A stack-backed array which can grow into heap storage.
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
    {
        if (m_initialData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

class hkbNode {};
class hkbGenerator : public hkbNode {};

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator, hkbGenerator* excludedGenerator);
    hkbNode* getNodeClone(hkbNode* node) const;

private:
    void setNodeTouchedInternal(hkbNode* node, hkArray<hkbNodeInfo*>& touchedNodes);
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* root, hkArray<hkbNodeInfo*>& touchedNodes,
                                     bool stateMachinesOnly);

    char reserved[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d6b0
bool hkbBehaviorGraph::startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator,
                                                   hkbGenerator* excludedGenerator)
{
    hkLocalArray<hkbNodeInfo*> touchedNodes(m_activeNodes->getSize());
    hkbNode* excludedClone = getNodeClone(excludedGenerator);
    if (excludedClone) {
        setNodeTouchedInternal(excludedClone, touchedNodes);
    }
    const bool started = startEchoOnSubgraphInternal(echoDuration, getNodeClone(rootGenerator), touchedNodes, true);
    const hkLong numTouchedNodes = touchedNodes.getSize();
    for (hkLong i = 0; i < numTouchedNodes; ++i) {
        touchedNodes.begin()[i]->m_flags &= ~hkbNodeInfo::TOUCHED;
    }
    return started;
}
}   // namespace ns_hkbBehaviorGraph_startEchoOnSubStateMachines

// @f4 0x14173da20
namespace ns_hkbBehaviorGraph_getOrCreateStateListenerClone {
class hkbBehaviorGraphData;
class hkbContext;
class hkbGeneratorSyncInfo;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkPseudoRandomGenerator;
struct hkbNodeInfo;

class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& stateMachine);
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual hkbStateListener* clone();
};

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateListener* getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate);

private:
    class GlobalTransitionData;
    typedef hkPointerMap<hkbStateListener*, hkbStateListener*> StateListenerCloneMap;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkInt16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeTemplateToCloneMap;
    StateListenerCloneMap* m_stateListenerTemplateToCloneMap;
};

// src: Shared symbol registry
hkbStateListener* hkbBehaviorGraph::getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate)
{
    hkbStateListener* clone = m_stateListenerTemplateToCloneMap
                                  ? m_stateListenerTemplateToCloneMap->getWithDefault(stateListenerTemplate, nullptr)
                                  : nullptr;
    if (!clone) {
        clone = stateListenerTemplate->clone();
        if (!clone) {
            return nullptr;
        }
        if (!m_stateListenerTemplateToCloneMap) {
            m_stateListenerTemplateToCloneMap = new StateListenerCloneMap;
        }
        m_stateListenerTemplateToCloneMap->insert(stateListenerTemplate, clone);
    }
    clone->addReference();
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_getOrCreateStateListenerClone

// @f4 0x14173dc10
namespace ns_hkbBehaviorGraph_setStateOfStateMachine {
class hkbNode;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class K, class V, class Allocator>
class hkPointerMap;

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkbContext {
public:
    hkbCharacter* m_character;  // src: Havok
    uint64_t unk08;
    mutable hkbBehaviorGraph* m_behavior;  // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

// src: Havok (class name)
class hkbStateMachine : public hkbNode {
public:
    // src: PC_PDB_2019 0x14170e8c0
    void setState(int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    virtual ~hkbBehaviorGraph();

    // src: PC_PDB_2019 0x14173d880
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    void setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);

private:
    void updateActiveNodes(const hkbContext& context, hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* internalStateInfoMap);
    void updateSyncOnActiveNodes(const hkbContext& context);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t unk1ad;
    bool m_isLinked;  // src: reasoned name
};

// src: PC_PDB_2019 0x14173dc10
void hkbBehaviorGraph::setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition)
{
    context.m_behavior = rootBehavior;

    hkbStateMachine* stateMachineClone = static_cast<hkbStateMachine*>(getNodeClone(stateMachine));

    hkStringPtr errorString;
    if (!m_isLinked || stateMachineClone->isValid(context.m_character, errorString)) {
        stateMachineClone->setState(stateId, context, resetLocalTime, ignoreTransitionDelays, forceTransition);
    }

    context.m_behavior = 0;

    if (m_isActive) {
        updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }

    context.m_behavior = 0;
}
}   // namespace ns_hkbBehaviorGraph_setStateOfStateMachine

// @f4 0x14173dce0
namespace ns_hkbBehaviorGraph_initializeGlobalTransitionData {
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbStateMachine;
class hkbBehaviorGraphData;
struct hkbNodeInfo;

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        ~GlobalTransitionData();

    private:
        struct StateMachineInfo
        {
            hkbStateMachine* m_stateMachine;
            hkbGenerator* m_behaviorReference;
            hkArray<hkInt16>* m_wildcardTransitionIndices;
            hkPointerMap<int, hkInt16>* m_eventToTransitionIndex;
            hkArray<int>* m_childStateMachineIndices;
            int m_parentStateMachineIndex;
            int m_parentStateIndex;
        };

        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_stateMachinesWithWildcardTransitions;
        hkPointerMap<hkbGenerator*, int> m_stateMachineToIndex;
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineIndices;
        hkPointerMap<hkbGenerator*, int> m_generatorToStateMachineIndex;
    };

    void initializeGlobalTransitionData();

private:
    int collectStateMachinesRootFirstInternal(hkbGenerator* generator, hkbBehaviorGraph* behaviorReference,
        int parentStateMachineIndex, int parentStateIndex, hkPointerMap<hkbGenerator*, int>& visited,
        bool& hasNestedTransitions, hkPointerMap<hkbGenerator*, int>& generatorToStateMachineIndex,
        bool collectGlobalTransitions);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

static_assert(sizeof(hkbBehaviorGraph::GlobalTransitionData) == 0x60, "Global transition data size");

// src: PDB 1.10.155
void hkbBehaviorGraph::initializeGlobalTransitionData()
{
    hkPointerMap<hkbGenerator*, int> visited;
    hkPointerMap<hkbGenerator*, int> generatorToStateMachineIndex;

    if (!m_globalTransitionData)
        m_globalTransitionData.setAndDontIncrementRefCount(new GlobalTransitionData);

    bool hasNestedTransitions = false;

    collectStateMachinesRootFirstInternal(m_rootGenerator, 0, -1, 0, visited, hasNestedTransitions,
        generatorToStateMachineIndex, true);
}
}   // namespace ns_hkbBehaviorGraph_initializeGlobalTransitionData

// @f4 0x14173e010
namespace ns_hkbBehaviorGraph_getInternalStateOfGraph {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
    extern void* hkSingleton_hkError_s_instance;
}

class hkBool {
public:
    char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000)) {}

    __forceinline int32_t getSize() const { return m_size; }
    __forceinline int32_t getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }

    __forceinline void _pushBack(hkMemoryAllocator& a, const T& e) {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(a, this, static_cast<int>(sizeof(T)));
        }
        ::new (&m_data[m_size]) T(e);
        m_size++;
    }
};

template <class T>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() {}
    __forceinline void pushBack(const T& e) {
        hkArrayBase<T>::_pushBack(hkContainerHeapAllocator::get(), e);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& s);
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_refCountAndSize(static_cast<long>(0xFFFF0001u)) {}

    static __forceinline void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    __forceinline void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* e) {
        if (e) {
            e->addReference();
        }
        m_pntr = e;
    }
    __forceinline hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
    }

    __forceinline T* val() const { return m_pntr; }
    __forceinline T* operator->() const { return m_pntr; }
    __forceinline T& operator*() const { return *m_pntr; }

    __forceinline void setAndDontIncrementRefCount(T* e) {
        if (m_pntr && m_pntr != e) {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }
};

class hkError : public hkReferencedObject {
public:
    virtual void vfn20();
    virtual void setEnabled(int id, hkBool enabled);
    virtual hkBool isEnabled(int id);

    static __forceinline hkError& getInstance() {
        return *reinterpret_cast<hkError*>(hkSingleton_hkError_s_instance);
    }
};

struct hkScopedErrorDisable {
    int m_id;
    hkBool m_wasEnabled;

    __forceinline hkScopedErrorDisable(int id) : m_id(id) {
        hkError& err = hkError::getInstance();
        m_wasEnabled = err.isEnabled(id);
        err.setEnabled(id, false);
    }

    __forceinline ~hkScopedErrorDisable() {
        hkError::getInstance().setEnabled(m_id, m_wasEnabled);
    }
};

class hkbGeneratorSyncInfo {
public:
    uint8_t unk00[0xa8];
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_syncInfo;
    hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo& syncInfo);
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_internalState;
    uint16_t m_nodeId;
    hkBool m_hasActivateBeenCalled;
    hkBool m_isModifierEnabled;

    __forceinline hkbNodeInternalStateInfo() {}
};

struct hkbVariableValue {
    int32_t m_value;
};

struct hkVector4f {
    float v[4];
};

struct hkRefVariant {
    void* m_pntr;
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;

    __forceinline hkbVariableValueSet() {}
    void operator=(const hkbVariableValueSet& other);
};

class hkbBehaviorGraphInternalState : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkbNodeInternalStateInfo> > m_nodeInternalStateInfos;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

class hkbBehaviorGraph;

class hkbBindable : public hkReferencedObject {
public:
    uint8_t unk10[0x20];
};

class hkbNode : public hkbBindable {
public:
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void vfn60();
    virtual void vfn68();
    virtual void vfn70();
    virtual void vfn78();
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject* internalState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject* internalState);

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    void* m_nodeInfo;
};

class hkbGenerator : public hkbNode {
public:
    uint8_t m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t unk80[8];

    __forceinline const hkbGeneratorSyncInfo& getSyncInfo() const {
        return *m_syncInfo;
    }
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<void*> m_activeChildren;
    int16_t m_index;
    uint8_t m_numParents;
    uint8_t m_countParents;
    int8_t m_flags;
    uint8_t unk3d[3];

    __forceinline hkBool getFlag(int mask) const {
        return (m_flags & mask) != 0;
    }
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    uint8_t unk88[0x58];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    uint8_t unke8[0x28];
    hkbVariableValueSet* m_variableValueSet;
    uint8_t unk118[0x98];

    void getInternalStateOfGraph(hkbBehaviorGraphInternalState& behaviorInternalState);
};

// src: PC_PDB_2019 0x14173e010
void hkbBehaviorGraph::getInternalStateOfGraph(hkbBehaviorGraphInternalState& behaviorInternalState) {
    int numActiveNodes = m_activeNodes->getSize();
    for (int i = 0; i < numActiveNodes; ++i) {
        hkbNodeInfo* nodeInfo = (*m_activeNodes)[i];
        hkbNode* nodeTemplate = nodeInfo->m_nodeTemplate;
        if (nodeTemplate->m_type < 0x30 || nodeTemplate->m_type > 0x3F) {
            hkbNode* nodeClone = nodeInfo->m_nodeClone;
            hkReferencedObject* internalState = nodeClone->createInternalState();
            if (internalState != 0) {
                nodeClone->getInternalState(internalState);
                nodeClone->getInternalStateUser(*this, internalState);
            }

            hkbNodeInternalStateInfo* stateInfo = new hkbNodeInternalStateInfo();
            behaviorInternalState.m_nodeInternalStateInfos.pushBack(stateInfo);
            stateInfo->removeReference();

            stateInfo->m_internalState.setAndDontIncrementRefCount(internalState);
            stateInfo->m_name = nodeTemplate->m_name;
            stateInfo->m_nodeId = nodeClone->m_id;
            stateInfo->m_hasActivateBeenCalled = nodeInfo->getFlag(0x10);
            stateInfo->m_isModifierEnabled = nodeInfo->getFlag(0x40);

            if (nodeInfo->getFlag(0x02)) {
                hkbReferencedGeneratorSyncInfo* syncInfo = new hkbReferencedGeneratorSyncInfo(
                    static_cast<hkbGenerator*>(nodeInfo->m_nodeClone)->getSyncInfo());
                stateInfo->m_syncInfo.setAndDontIncrementRefCount(syncInfo);
            }
        }
    }

    if (m_variableValueSet != 0) {
        hkbVariableValueSet* varSet = new hkbVariableValueSet();
        behaviorInternalState.m_variableValueSet.setAndDontIncrementRefCount(varSet);

        hkScopedErrorDisable disableWarn(0x6172bc84);
        *behaviorInternalState.m_variableValueSet = *m_variableValueSet;
    }
}
}   // namespace ns_hkbBehaviorGraph_getInternalStateOfGraph

// @f4 0x14173e480
namespace ns_hkbBehaviorGraph_activateWithInternalState {
// Graph-local scratch uses 128-byte allocation granularity.
template <class T>
class hkLocalBuffer
{
public:
    explicit hkLocalBuffer(int size) : m_size(size)
    {
        hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
        m_data = static_cast<T*>(stack.fastBlockAlloc(getAllocationSize(size)));
    }

    ~hkLocalBuffer()
    {
        const int allocationSize = getAllocationSize(m_size);
        T* data = m_data;
        hkMemoryRouter::getInstance().stack().fastBlockFree(data, allocationSize);
    }

    T* begin() const { return m_data; }
    int getSize() const { return m_size; }

private:
    static int getAllocationSize(int size) { return (size * static_cast<int>(sizeof(T)) + 127) & ~127; }

    T* m_data;
    int m_size;
};

template <class K, class V, class Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator>
{
    typedef hkPointerMap<K, V, Allocator> Base;

public:
    explicit hkLocalPointerMap(int numKeys)
        : Base(Base::UNINITIALIZED), m_buffer(Base::getSizeInBytesFor(numKeys))
    {
        this->init(m_buffer.begin(), m_buffer.getSize());
    }

    ~hkLocalPointerMap() { this->m_map.clearAndDeallocate(Allocator().get(this)); }

private:
    hkLocalBuffer<char> m_buffer;
};

class hkbGeneratorSyncInfo;
class hkbVariableInfo;
struct hkbNodeInfo;

class hkbVariableValue
{
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    virtual ~hkbVariableValueSet();
    void operator=(const hkbVariableValueSet& other);

private:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_internalState;
    hkStringPtr m_nodeName;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt16 m_nodeId;
};

class hkbBehaviorGraphInternalState : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkbNodeInternalStateInfo> > m_nodeInternalStateInfo;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*> NodeInternalStateMap;

class hkbContext
{
    char m_opaqueContext[0x48];

public:
    mutable NodeInternalStateMap* m_nodeInternalStateMap;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
};

class hkbBindable : public hkReferencedObject
{
    char m_opaqueBindable[0x20];
};

class hkbNode : public hkbBindable
{
    char m_opaqueNode[0x20];
};

class hkbGenerator : public hkbNode
{
    char m_opaqueGenerator[0x38];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    void activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& state);

private:
    void addRootNodeReference(const hkbContext& context, hkbNode* root);
    void updateActiveNodes(const hkbContext& context, NodeInternalStateMap* nodeStates);
    void setSyncOnActiveNodes(NodeInternalStateMap& nodeStates);
    void updateSyncOnActiveNodes(const hkbContext& context);

    char m_opaqueGraphSettings[0x38];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    char m_opaqueGraphStorage[0x10];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    char m_opaqueGraphMappings[0x28];
    hkbVariableValueSet* m_variableValueSet;
    char m_opaqueGraphRuntime[0x92];
    hkBool m_isActive;
};

// src: PC_PDB_2019 0x14173e480
void hkbBehaviorGraph::activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& state)
{
    const int numNodes = state.m_nodeInternalStateInfo.getSize();
    hkLocalPointerMap<hkInt16, const hkbNodeInternalStateInfo*> nodeStates(numNodes);
    for (int i = 0; i < numNodes; ++i) {
        const hkbNodeInternalStateInfo* nodeState = state.m_nodeInternalStateInfo[i];
        nodeStates.insert(nodeState->m_nodeId, nodeState);
    }
    context.m_nodeInternalStateMap = &nodeStates;

    if (m_data && m_data->m_variableInfos.getSize() > 0) {
        if (!m_variableValueSet) {
            m_variableValueSet = new hkbVariableValueSet;
        }
        *m_variableValueSet = *state.m_variableValueSet;
    }

    m_activeNodes = new hkArray<hkbNodeInfo*>;
    m_isActive = true;
    addRootNodeReference(context, m_rootGenerator);
    updateActiveNodes(context, 0);
    setSyncOnActiveNodes(nodeStates);
    updateSyncOnActiveNodes(context);

    context.m_nodeInternalStateMap = 0;
}
}   // namespace ns_hkbBehaviorGraph_activateWithInternalState

// @f4 0x14173e840
namespace ns_hkbBehaviorGraph_initializeGlobalTransitionDataFromGenerator {
class hkbGenerator;

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V>
{
public:
    __forceinline hkLocalPointerMap(int numKeys)
        : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED)
    {
        m_numData = this->m_map.getSizeInBytesFor(numKeys);
        m_data = hkAllocateStack<char>(m_numData);
        this->m_map.init(m_data, m_numData);
    }

    __forceinline ~hkLocalPointerMap()
    {
        this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
        hkDeallocateStack(m_data, m_numData);
    }

private:
    char* m_data;
    int m_numData;
};

class hkbBehaviorGraph
{
public:
    void initializeGlobalTransitionDataFromGenerator(hkbGenerator& generator, hkbBehaviorGraph& behavior, int parentStateMachineInfoIndex, int childIndex, bool abLinkGlobalTransitions);

    char m_pad[0xe8];
    void* m_globalTransitionData;

private:
    int collectStateMachinesRootFirstInternal(hkbGenerator* generator, hkbBehaviorGraph* behavior, int parentStateMachineInfoIndex, int childIndex, hkPointerMap<hkbGenerator*, int>& generatorToIndexMap, bool& foundNestedTransitions, hkPointerMap<hkbGenerator*, int>& generatorToNestedStateMachineInfoIndexMap, bool abLinkGlobalTransitions);
};

// src: PC_PDB_2019 0x14173e840
void hkbBehaviorGraph::initializeGlobalTransitionDataFromGenerator(hkbGenerator& generator, hkbBehaviorGraph& behavior, int parentStateMachineInfoIndex, int childIndex, bool abLinkGlobalTransitions)
{
    if (m_globalTransitionData)
    {
        hkLocalPointerMap<hkbGenerator*, int> generatorToIndexMap(0x400);
        hkLocalPointerMap<hkbGenerator*, int> generatorToNestedStateMachineInfoIndexMap(0x400);
        bool foundNestedTransitions = false;
        collectStateMachinesRootFirstInternal(&generator, (&behavior != this) ? &behavior : 0, parentStateMachineInfoIndex, childIndex, generatorToIndexMap, foundNestedTransitions, generatorToNestedStateMachineInfoIndexMap, abLinkGlobalTransitions);
    }
}
}   // namespace ns_hkbBehaviorGraph_initializeGlobalTransitionDataFromGenerator

// @f4 0x14173eab0
namespace ns_hkbBehaviorGraph_traverseActiveStates {
class hkbBehaviorGraph;
class hkbNode;

struct hkbNodeChildInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    unsigned char m_childFlags[8];
};

struct hkbNodeInfo
{
    unsigned char m_nodeLinks[0x10];
    hkbBehaviorGraph* m_behavior;
    unsigned char m_runtimeData[0x10];
    hkArray<hkbNodeChildInfo> m_children;
};

class hkbBindable : public hkReferencedObject
{
    unsigned char m_bindingData[0x20];
};

enum hkbNodeType
{
    HKB_NODE_TYPE_STATE_MACHINE = 8
};

class hkbNode : public hkbBindable
{
public:
    hkbNodeType getType() const { return m_type; }
    const hkbNodeInfo& getNodeInfo() const { return *m_nodeInfo; }

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkUint8 m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }
private:
    unsigned char m_characterData[0x70];
    hkbBehaviorGraph* m_behavior;
};

class hkbContext
{
public:
    hkbContext(const hkbContext& other);
    ~hkbContext();

    void setCurrentBehavior(hkbBehaviorGraph* behavior) { m_currentBehavior = behavior; }

private:
    friend class hkbBehaviorGraph;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_currentBehavior;
    unsigned char m_contextData[0x48];
};

class hkbStateMachine : public hkbGenerator
{
public:
    class StateInfo : public hkbBindable
    {
    private:
        unsigned char m_stateData[0x28];

    public:
        hkRefPtr<hkbGenerator> m_generator;
    };

    void sendCurrentStateOnEnter(const hkbContext& context);
    void sendCurrentStateOnExit(const hkbContext& context);
    int getStateIndex(int stateId) const;

    unsigned char m_machineData[0x70];
    int m_currentStateId;
    unsigned char m_transitionData[0xC];
    hkArray<hkRefPtr<StateInfo> > m_states;
};

class hkbBehaviorGraph
{
public:
    static void traverseActiveStates(const hkbContext& context, hkbNode* root, bool sendOnEnter);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
        m_localStorage = this->m_data;
    }

    ~hkLocalArray()
    {
        if (m_localStorage == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localStorage, m_localCapacity);
    }

private:
    T* m_localStorage;
    int m_localCapacity;
};

// src: Shared symbol map, 0x14173eab0
void hkbBehaviorGraph::traverseActiveStates(const hkbContext& context, hkbNode* root, bool sendOnEnter)
{
    hkLocalArray<hkbNode*> pendingNodes(32);
    pendingNodes.pushBack(root);

    while (pendingNodes.getSize() > 0) {
        hkbNode* node = pendingNodes.back();
        pendingNodes.popBack();
        if (node == 0) {
            continue;
        }

        if (node->getType() == HKB_NODE_TYPE_STATE_MACHINE) {
            hkbStateMachine* stateMachine = static_cast<hkbStateMachine*>(node);
            hkbContext stateContext(context);
            stateContext.setCurrentBehavior(node->getNodeInfo().m_behavior);
            if (sendOnEnter) {
                stateMachine->sendCurrentStateOnEnter(stateContext);
            } else {
                stateMachine->sendCurrentStateOnExit(stateContext);
            }

            int stateIndex = stateMachine->getStateIndex(stateMachine->m_currentStateId);
            hkbGenerator* generator = stateMachine->m_states[stateIndex]->m_generator;
            hkbNode* clone;
            if (context.m_rootBehavior) {
                clone = context.m_rootBehavior->getNodeClone(generator);
            } else {
                clone = context.m_character->getBehavior()->getNodeClone(generator);
            }
            pendingNodes.pushBack(clone);
        } else {
            const hkbNodeInfo& nodeInfo = node->getNodeInfo();
            for (int i = 0; i < nodeInfo.m_children.getSize(); ++i) {
                pendingNodes.pushBack(nodeInfo.m_children[i].m_nodeClone);
            }
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_traverseActiveStates

// @f4 0x14173edb0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraph_ctor_bool {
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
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
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

private:
    // src: PC_PDB_2019 0x14173edb0
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isaClone);
public:

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Makes an inactive graph around a root generator and its data; the flag is not used here.
// src: PC_PDB_2019 0x14173edb0
hkbBehaviorGraph::hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isaClone) :
    hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_GRAPH), m_variableMode(VARIABLE_MODE_DISCARD_WHEN_INACTIVE),
    m_idToStateMachineTemplateMap(0), m_pseudoRandomGenerator(0), m_rootGenerator(rootGenerator), m_data(data),
    m_rootGeneratorClone(0), m_activeNodes(0), m_variableValueSet(0), m_nodeTemplateToCloneMap(0),
    m_stateListenerTemplateToCloneMap(0), m_nodePartitionInfo(0), m_numIntermediateOutputs(0), m_nextUniqueId(0),
    m_isActive(false), m_isLinked(false), m_updateActiveNodes(false), m_updateActiveNodesForEnable(false),
    m_checkNodeValidity(false), m_stateOrTransitionChanged(false)
{
    m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
}
}   // namespace ns_hkbBehaviorGraph_ctor_bool
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141740660
namespace ns_hkbBehaviorGraph_processGlobalTransition {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const;
};

struct hkbNodeInfo
{
    unsigned char reserved[0x3c];
    signed char m_flags;
};

class hkbNode : public hkReferencedObject
{
public:
    __forceinline bool isActive() const
    {
        return m_nodeInfo && (static_cast<char>(static_cast<unsigned int>(m_nodeInfo->m_flags) >> 4) & 1);
    }

    unsigned char reserved[0x30];
    unsigned short m_id;
    unsigned char nodeMetadata[6];
    hkbNodeInfo* m_nodeInfo;
};

class hkbStateMachine : public hkbNode
{
public:
    struct TransitionInfo
    {
        enum Flag
        {
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200
        };

        unsigned char intervalsAndEffect[0x28];
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        short m_priority;
        hkFlags<Flag, unsigned short> m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    struct StateInfo : public hkReferencedObject
    {
        unsigned char properties[0x58];
        int m_stateId;
    };

    struct TransitionInfoReference
    {
        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    int getStateIndex(int stateId) const;
    void beginGlobalTransition(const hkbContext&, ProspectiveTransitionInfo&);

    unsigned char generatorState[0x70];
    int m_currentStateId;
    unsigned char stateMachineSettings[0xc];
    hkArray<hkRefPtr<StateInfo>> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    unsigned char runtimeTransitionState[0x54];
    int m_nextStartStateIndexOverride;
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char characterState[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbContext(const hkbContext&);
    ~hkbContext();
    __forceinline hkbBehaviorGraph* getBehavior() const
    {
        return m_behavior ? m_behavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
    mutable hkbBehaviorGraph* m_behaviorForVariables;
    unsigned char contextState[0x48];
};

class hkbBehaviorGraph : public hkbNode
{
public:
    hkbNode* getNodeClone(hkbNode*) const;
    hkbNode* getOrCreateNodeClone(const hkbContext&, hkbNode*, bool);
    static void traverseActiveStates(const hkbContext&, hkbNode*, bool);

    __forceinline bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->isActive();
    }

private:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;
        hkbBehaviorGraph* m_behavior;
        void* m_transitions;
        void* m_eventToTransitionIndex;
        void* m_nestedStateMachineIndices;
        int m_parentStateMachineIndex;
        int m_parentStateIndex;
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;

        static StateMachineInfo* getStateMachineInfo(hkArray<StateMachineInfo>& infos, int index)
        {
            return index >= 0 && index < infos.getSize() ? &infos[index] : 0;
        }
    };

    bool processGlobalTransition(const hkbContext&, StateMachineInfo*, int);

    unsigned char graphState[0x98];
    GlobalTransitionData* m_globalTransitionData;
};

bool hkbBehaviorGraph::processGlobalTransition(const hkbContext& context, StateMachineInfo* target, int transitionIndex)
{
    // src: paired hkbBehaviorGraph::processGlobalTransitions call
    const hkbStateMachine::TransitionInfoArray* wildcardTransitions = target->m_stateMachine->m_wildcardTransitions;
    const hkArray<hkbStateMachine::TransitionInfo>* transitions = wildcardTransitions ? &wildcardTransitions->m_transitions : 0;
    if (!transitions || transitionIndex < 0 || transitionIndex >= transitions->getSize()) {
        return false;
    }

    const hkbStateMachine::TransitionInfo* transition = &(*transitions)[transitionIndex];
    hkbBehaviorGraph* savedBehavior = context.m_behaviorForVariables;
    bool transitioned = false;
    context.m_behaviorForVariables = target->m_behavior
        ? static_cast<hkbBehaviorGraph*>(getOrCreateNodeClone(context, target->m_behavior, true))
        : context.getBehavior();
    const hkbCondition* condition = transition->m_condition;
    if (!condition || condition->isTrue(context)) {
        hkArray<StateMachineInfo>& stateMachineInfos = m_globalTransitionData->m_stateMachineInfos;
        StateMachineInfo* traversalRoot = target;
        StateMachineInfo* child = target;
        StateMachineInfo* info = target;
        while (info) {
            hkbStateMachine* clone = static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine));
            if (!isActive(info->m_stateMachine) ||
                (clone && clone->m_currentStateId !=
                    (info == target ? transition->m_toStateId : clone->m_states[child->m_parentStateIndex]->m_stateId))) {
                hkbContext cloneContext(context);
                if (info->m_behavior) {
                    cloneContext.m_behaviorForVariables =
                        static_cast<hkbBehaviorGraph*>(getOrCreateNodeClone(context, info->m_behavior, true));
                } else if (context.m_behavior) {
                    cloneContext.m_behaviorForVariables = context.m_behavior;
                } else {
                    cloneContext.m_behaviorForVariables = context.m_character->m_behaviorGraph;
                }
                clone = static_cast<hkbStateMachine*>(getOrCreateNodeClone(cloneContext, info->m_stateMachine, true));
                clone->m_nextStartStateIndexOverride = info == target
                    ? target->m_stateMachine->getStateIndex(transition->m_toStateId)
                    : child->m_parentStateIndex;
            }

            if (isActive(info->m_stateMachine) && info != child) {
                hkbStateMachine* activeClone = static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine));
                if (activeClone->m_currentStateId != activeClone->m_states[child->m_parentStateIndex]->m_stateId) {
                    traversalRoot = info;
                }
            }
            int parentIndex = info->m_parentStateMachineIndex;
            child = info;
            info = GlobalTransitionData::getStateMachineInfo(stateMachineInfos, parentIndex);
        }

        hkbBehaviorGraph* traversalBehavior = traversalRoot->m_behavior;
        hkbStateMachine::ProspectiveTransitionInfo prospective;
        prospective.m_transitionInfoReference.m_stateMachineId = -1;
        prospective.m_transitionInfoReferenceForTE.m_transitionIndex = -1;
        prospective.m_transitionInfoReferenceForTE.m_stateMachineId = -1;
        prospective.m_transitionInfoReferenceForTE.m_fromStateIndex = -2;
        prospective.m_transitionInfoReference.m_fromStateIndex = -1;
        prospective.m_transitionInfoReference.m_transitionIndex = static_cast<short>(transitionIndex);
        context.m_behaviorForVariables = !traversalBehavior ? context.getBehavior()
            : static_cast<hkbBehaviorGraph*>(getNodeClone(traversalBehavior));
        traverseActiveStates(context, getNodeClone(traversalRoot->m_stateMachine), false);

        child = target;
        info = target;
        for (;;) {
            hkbStateMachine* clone = isActive(info->m_stateMachine)
                ? static_cast<hkbStateMachine*>(getNodeClone(info->m_stateMachine)) : 0;
            prospective.m_transitionInfoReference.m_stateMachineId = static_cast<short>(target->m_stateMachine->m_id);
            prospective.m_toStateId = info != target && clone
                ? clone->m_states[child->m_parentStateIndex]->m_stateId : transition->m_toStateId;
            prospective.m_transitionInfoReferenceForTE = prospective.m_transitionInfoReference;
            if (clone && clone->m_currentStateId != prospective.m_toStateId) {
                context.m_behaviorForVariables = !info->m_behavior ? context.getBehavior()
                    : static_cast<hkbBehaviorGraph*>(getNodeClone(info->m_behavior));
                clone->beginGlobalTransition(context, prospective);
                transitioned = true;
            }
            int parentIndex = info->m_parentStateMachineIndex;
            child = info;
            if (parentIndex < 0) {
                break;
            }
            info = &stateMachineInfos[parentIndex];
        }

        if (!transitioned && (transition->m_flags.get() &
                                   hkbStateMachine::TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE) &&
            isActive(target->m_stateMachine)) {
            hkbStateMachine* clone = static_cast<hkbStateMachine*>(getNodeClone(target->m_stateMachine));
            prospective.m_transitionInfoReference.m_stateMachineId = static_cast<short>(target->m_stateMachine->m_id);
            prospective.m_toStateId = transition->m_toStateId;
            prospective.m_transitionInfoReferenceForTE = prospective.m_transitionInfoReference;
            context.m_behaviorForVariables = !target->m_behavior ? context.getBehavior()
                : static_cast<hkbBehaviorGraph*>(getNodeClone(target->m_behavior));
            clone->beginGlobalTransition(context, prospective);
        }

        context.m_behaviorForVariables = !traversalRoot->m_behavior ? context.getBehavior()
            : static_cast<hkbBehaviorGraph*>(getNodeClone(traversalRoot->m_behavior));
        traverseActiveStates(context, getNodeClone(traversalRoot->m_stateMachine), true);
        transitioned = true;
    }
    context.m_behaviorForVariables = savedBehavior;
    return transitioned;
}
}   // namespace ns_hkbBehaviorGraph_processGlobalTransition

// @f4 0x1417418a0
namespace ns_hkbBehaviorGraph_discardUnusedStateListenerClones {
class hkbStateListener : public hkReferencedObject {};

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

class hkbBehaviorGraph {
  char graphState[0x120];
  hkPointerMap<hkbStateListener*, hkbStateListener*> *m_stateListenerTemplateToCloneMap;
  void discardUnusedStateListenerClones();
};

// src: PC_PDB_2019 0x1417418a0
void hkbBehaviorGraph::discardUnusedStateListenerClones() {
  if (!m_stateListenerTemplateToCloneMap) return;
  hkLocalArray<hkbStateListener*> unusedStateListeners(m_stateListenerTemplateToCloneMap->getSize());
  for (auto it = m_stateListenerTemplateToCloneMap->getIterator();
       m_stateListenerTemplateToCloneMap->isValid(it);
       it = m_stateListenerTemplateToCloneMap->getNext(it)) {
    hkbStateListener *clone = m_stateListenerTemplateToCloneMap->getValue(it);
    hkbStateListener *original = m_stateListenerTemplateToCloneMap->getKey(it);
    if (clone->getReferenceCount() == 1) {
      clone->removeReference();
      unusedStateListeners.pushBack(original);
    }
  }
  const int count = unusedStateListeners.getSize();
  for (int i = 0; i < count; ++i)
    m_stateListenerTemplateToCloneMap->remove(unusedStateListeners[i]);
}
}   // namespace ns_hkbBehaviorGraph_discardUnusedStateListenerClones

// @f4 0x141741c70
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodes {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;

class hkbContext {
public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    mutable hkbBehaviorGraph *m_behavior;
};

struct hkbGeneratorSyncInfo {
    __forceinline void *operator new(hk_size_t nbytes) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    hkbGeneratorSyncInfo() throw();
    void setUnsyncable() throw() {
        m_numSyncPoints = 0;
        m_duration = 0.0f;
        m_localTime = 0.0f;
        m_playbackSpeed = 1.0f;
        m_nativePlaybackSpeed = 1.0f;
        m_fraction = -1.0f;
    }
    char m_syncPoints[0x80];
    hkReal m_duration, m_localTime, m_playbackSpeed;
    hkInt8 m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    char m_syncPointsOfInterval[0x10];
    hkReal m_fraction;
    hkReal m_nativePlaybackSpeed;
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    hkInt8 m_flags;
    static bool bitSet(unsigned v, int bit) { return ((v >> bit) & 1) != 0; }
    bool isGenerator() const { return bitSet(m_flags, 1); }
};

extern void hkStringPtr_ctor(void *self) throw();
extern void hkStringPtr_dtor(void *self) throw();
struct ErrorString {
    __forceinline ErrorString() throw() { hkStringPtr_ctor(this); }
    __forceinline ~ErrorString() throw() { hkStringPtr_dtor(this); }
    char m_data[8];
};

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual bool isValid(const hkbCharacter *character, ErrorString &errorString) const;
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24();
    virtual void updateSync(const hkbContext &context);
    char m_pad[0x78 - 8];
    hkbGeneratorSyncInfo *m_syncInfo;
    __forceinline bool isValidSafe(const hkbCharacter *character, ErrorString &errorString) throw() {
        return isValid(character, errorString);
    }
    __forceinline void updateSyncSafe(const hkbContext &context) throw() { updateSync(context); }
    __forceinline hkbGeneratorSyncInfo &accessSyncInfo() throw() {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo();
        return *m_syncInfo;
    }
};

class hkbBehaviorGraph {
public:
    void updateSyncOnActiveNodes(const hkbContext &context);
    char m_pad[0xe0];
    hkArray<hkbNodeInfo *> *m_activeNodes;
    char m_pad2[0x1ae - 0xe8];
    hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x141741c70
void hkbBehaviorGraph::updateSyncOnActiveNodes(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TtupdateSyncOnActiveNodes");
    if (m_checkNodeValidity) {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                if (nodeClone->isValidSafe(context.m_character, errorString)) {
                    context.m_behavior = nodeInfo->m_behavior;
                    nodeClone->updateSyncSafe(context);
                } else {
                    nodeClone->accessSyncInfo().setUnsyncable();
                }
            }
        }
    } else {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                context.m_behavior = nodeInfo->m_behavior;
                nodeClone->updateSyncSafe(context);
            }
        }
    }
    context.m_behavior = 0;
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodes

// @f4 0x141741eb0
namespace ns_hkbBehaviorGraph_setSyncOnActiveNodes {
// Copies bytes; the symbol map labels this wrapper as hkString::memSet.
void hkString_memCpy(void* destination, const void* source, int numBytes);

class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo();

    void* operator new(hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(bytes));
    }
    void operator delete(void* ptr, hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap().blockFree(ptr, static_cast<int>(bytes));
    }

    hkbGeneratorSyncInfo& operator=(const hkbGeneratorSyncInfo& other)
    {
        hkString_memCpy(this, &other, sizeof(*this));
        m_isMirrored = false;
        return *this;
    }

private:
    struct SyncPoint {
        int m_id;
        float m_time;
    };
    struct ActiveInterval {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_nodeName;
    hkRefPtr<hkReferencedObject> m_internalState;
};

class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo {
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode {
public:
    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo;
        return *m_syncInfo;
    }

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_node;
    unsigned char m_traversalData[0x2c];
    hkInt8 m_flags;

    bool isGenerator() const
    {
        enum { GENERATOR_BIT = 1 };
        const hkUint32 flags = m_flags;
        return ((flags >> GENERATOR_BIT) & 1) != 0;
    }
};

class hkbStateMachine;
class hkPseudoRandomGenerator;
class hkbBehaviorGraphData;

class hkbBehaviorGraph : public hkbGenerator {
    void setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x141741eb0
void hkbBehaviorGraph::setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState)
{
    for (int i = 0; i < m_activeNodes->getSize(); ++i) {
        hkbNodeInfo* nodeInfo = (*m_activeNodes)[i];
        if (nodeInfo->isGenerator()) {
            const hkbNodeInternalStateInfo* state = nodeIdToInternalState.getWithDefault(nodeInfo->m_nodeTemplate->m_id, NULL);
            if (state) {
                hkbGenerator* generator = static_cast<hkbGenerator*>(nodeInfo->m_node);
                hkbGeneratorSyncInfo& syncInfo = generator->accessSyncInfo();
                syncInfo = state->m_syncInfo->m_syncInfo;
            }
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_setSyncOnActiveNodes

// @f4 0x141742ad0
namespace ns_hkbBehaviorGraph_addNodeReference {
class hkbBehaviorGraph;
class hkbNode;
class hkbSyncVariableSetup;

extern void hkbSyncVariableSetup_setCurrentBehavior(hkbSyncVariableSetup *self, hkbBehaviorGraph &currentBehavior);
extern unsigned __int64 hkMapBase_getWithDefault_uint64(void *self, unsigned __int64 key, unsigned __int64 def);
extern void hkStringPtr_ctor(void *self) throw();
extern void hkStringPtr_dtor(void *self) throw();

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behavior;
};

struct hkbNodeInfo {
  char m_pad[0x3a];
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags {
    FLAG_NONE = 0,
    FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4,
    FLAG_IS_MODIFIER_ENABLED = 1 << 6
  };
  hkFlags<Flags, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearHasActivateBeenCalled() { m_flags.andWith(~FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearIsModifierEnabled() { m_flags.andWith(~FLAG_IS_MODIFIER_ENABLED); }
  void setHasActivateBeenCalled() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void assignHasActivateBeenCalled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_HAS_ACTIVATE_BEEN_CALLED), FLAG_HAS_ACTIVATE_BEEN_CALLED);
  }
  void assignIsModifierEnabled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_IS_MODIFIER_ENABLED), FLAG_IS_MODIFIER_ENABLED);
  }
};

struct hkbNodeInternalStateInfo {
  char m_pad[0x20];
  hkReferencedObject *m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  char m_pad[0x38 - 0x18];
  mutable hkbSyncVariableSetup *m_syncVariableSetup;
  char m_pad2[0x48 - 0x40];
  void *m_nodeIdToInternalState;
  hkbBehaviorGraph *getRootBehavior() const { return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behavior; }
};

struct StrBuf {
  char m_s[8];
  StrBuf() throw() { hkStringPtr_ctor(this); }
  ~StrBuf() throw() { hkStringPtr_dtor(this); }
};

class hkbNode {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &sync, hkbBehaviorGraph &root, bool reverse);
  virtual void v6();
  virtual void activate(const hkbContext &context);
  virtual void v8();
  virtual void v9();
  virtual void deactivate(const hkbContext &context);
  virtual void v11();
  virtual void v12();
  virtual bool isValid(const hkbCharacter *character, StrBuf &errorString) const;
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void setInternalState(const hkReferencedObject &internalState);
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState, void *map);
  char m_pad[0x40 - 8];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

struct hkbModifier : hkbNode {
  hkBool m_enable;
};

class hkbBehaviorGraph {
public:
  char m_pad[0x1ae];
  hkBool m_checkNodeValidity;
  hkbNode *getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate, bool mightBeOrphan);
private:
  hkbNode *addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset);
  void requestUpdateActiveNodesInternal(const hkbContext &context, hkbNode *nodeClone, bool reset);
};

// src: PC_PDB_2019 0x141742ad0
hkbNode *hkbBehaviorGraph::addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset) {
  hkbNode *nodeClone = getOrCreateNodeClone(context, nodeTemplate, false);
  hkbNodeInfo &nodeInfo = *nodeClone->m_nodeInfo;
  if (reset || !nodeInfo.hasActivateBeenCalled()) {
    hkBool32 hasOutputBindings =
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), false);
    if (reset && nodeInfo.hasActivateBeenCalled()) {
      nodeClone->deactivate(context);
      nodeInfo.clearHasActivateBeenCalled();
      nodeInfo.clearIsModifierEnabled();
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
    }
    nodeInfo.setHasActivateBeenCalled();
    StrBuf errorString;
    if (!m_checkNodeValidity || nodeClone->isValid(context.m_character, errorString)) {
      nodeClone->activate(context);
      if (nodeClone->m_type >= 64) {
        nodeInfo.assignIsModifierEnabled(static_cast<bool>(static_cast<hkbModifier *>(nodeClone)->m_enable));
      }
      void *map = context.m_nodeIdToInternalState;
      if (map) {
        hkbNodeInternalStateInfo *info =
            (hkbNodeInternalStateInfo *)hkMapBase_getWithDefault_uint64(map, (unsigned __int64)(__int64)(hkInt16)nodeTemplate->m_id, 0);
        if (info) {
          if (info->m_internalState) {
            nodeClone->setInternalState(*info->m_internalState);
            nodeClone->setInternalStateUser(context, *info->m_internalState, map);
          }
          nodeInfo.assignHasActivateBeenCalled(static_cast<bool>(info->m_hasActivateBeenCalled));
          nodeInfo.assignIsModifierEnabled(static_cast<bool>(info->m_isModifierEnabled));
        }
      }
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
      hkbBehaviorGraph *prevBehavior = context.m_behavior;
      if (nodeClone->m_type == 1) {
        context.m_behavior = (hkbBehaviorGraph *)nodeClone;
        hkbSyncVariableSetup_setCurrentBehavior(context.m_syncVariableSetup, *(hkbBehaviorGraph *)nodeClone);
      }
      requestUpdateActiveNodesInternal(context, nodeClone, reset);
      context.m_behavior = prevBehavior;
      hkbSyncVariableSetup_setCurrentBehavior(context.m_syncVariableSetup, *prevBehavior);
    }
  }
  nodeInfo.m_numParents++;
  return nodeClone;
}
}   // namespace ns_hkbBehaviorGraph_addNodeReference

// @f4 0x141743270
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag {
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

// Passed to constructors that finish objects loaded from a packfile.  src: modding community (Buffout 4 PDB)
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};
// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    // A loaded pointer is already filled in.  src: reasoned
    HK_FORCE_INLINE hkRefPtr(hkFinishLoadedObjectFlag) {}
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
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkFinishLoadedObjectFlag flag);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    unsigned short m_id;    // +40
    signed char m_cloneState;  // +42
    unsigned char m_type;   // +43
    void* m_nodeInfo;       // +48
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
    // A loaded array is already filled in.  src: reasoned
    HK_FORCE_INLINE hkArray(hkFinishLoadedObjectFlag) {}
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
    HK_FORCE_INLINE hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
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
class hkbBehaviorGraphData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};
class hkbStateMachine;
class hkbNodeInfo;
class hkbVariableValueSet;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
// A small pseudo-random number generator.  src: modding community (Havok headers)
class hkPseudoRandomGenerator {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE hkPseudoRandomGenerator(int s) : m_seed(s), m_current(s) {}
    unsigned int m_seed;
    unsigned int m_current;
};
// Havok's pointer-keyed hash map.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

// A whole behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x14173a500)
class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };
    // The transitions shared by the whole graph.  src: PC_PDB_2019 (struct name)
    struct GlobalTransitionData : public hkReferencedObject {
    };

    // src: PC_PDB_2019 0x141743270
    hkbBehaviorGraph(hkFinishLoadedObjectFlag flag);

    hkEnum<VariableMode, signed char> m_variableMode;                                                      // +88
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;                                     // +90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;  // +A0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;                                       // +A8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                                     // +B8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                               // +C0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                                // +C8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                                // +D0
    hkbGenerator* m_rootGeneratorClone;                                                                   // +D8
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;                                       // +E0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                                // +E8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                                // +F0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                                            // +F8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                             // +100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                                    // +108
    hkbVariableValueSet* m_variableValueSet;                                                              // +110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;                 // +118
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;  // +120
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;                                  // +128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                                            // +138
    int m_numIntermediateOutputs;                                                                         // +140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;                                   // +148
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;                                       // +158
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;                                        // +168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;                                 // +178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;                   // +188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;                                // +198
    unsigned short m_nextUniqueId;                                                                        // +1A8
    hkBool m_isActive;                                                                                    // +1AA
    hkBool m_isLinked;                                                                                    // +1AB
    hkBool m_updateActiveNodes;                                                                           // +1AC
    hkBool m_updateActiveNodesForEnable;                                                                  // +1AD
    hkBool m_checkNodeValidity;                                                                           // +1AE
    hkBool m_stateOrTransitionChanged;                                                                    // +1AF
};

// Finishes a graph loaded from a packfile: the members that are not saved are set to their defaults.
// src: PC_PDB_2019 0x141743270
hkbBehaviorGraph::hkbBehaviorGraph(hkFinishLoadedObjectFlag flag) :
    hkbGenerator(flag), m_mirroredExternalIdMap(flag), m_rootGenerator(flag), m_data(flag), m_globalTransitionData(flag), m_eventIdMap(flag),
    m_attributeIdMap(flag), m_variableIdMap(flag), m_characterPropertyIdMap(flag)
{
    if (flag.m_finishing) {
        m_pseudoRandomGenerator = new hkPseudoRandomGenerator(1321);
        m_type = HKB_NODE_TYPE_BEHAVIOR_GRAPH;
    }
}
}   // namespace ns_hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141744190
namespace ns_hkLocalArray_hkbNodeInfo_ctor {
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

struct hkbNodeInfo;

// src: PC_PDB_2019 0x141744190
template <>
hkLocalArray<hkbNodeInfo*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbNodeInfo*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbNodeInfo_ctor

// @f4 0x141744220
namespace ns_hkLocalArray_hkbGeneratorOutput_ctor {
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

class hkbGeneratorOutput;

// src: PC_PDB_2019 0x141744220
template <>
hkLocalArray<hkbGeneratorOutput*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbGeneratorOutput*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbGeneratorOutput_ctor

// @f4 0x1417442b0
namespace ns_hkLocalArray_hkbNode_ctor {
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

class hkbNode;

// src: PC_PDB_2019 0x1417442b0
template <>
hkLocalArray<hkbNode*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbNode*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbNode_ctor

// @f4 0x141744f10
namespace ns_hkLocalArray_hkbNodeInfo_dtor {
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

struct hkbNodeInfo;

// src: PC_PDB_2019 0x141744f10
template <>
hkLocalArray<hkbNodeInfo*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbNodeInfo_dtor

// @f4 0x141744fd0
namespace ns_hkLocalArray_hkbGeneratorOutput_dtor {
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

class hkbGeneratorOutput;

// src: PC_PDB_2019 0x141744fd0
template <>
hkLocalArray<hkbGeneratorOutput*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbGeneratorOutput_dtor

// @f4 0x141745090
namespace ns_hkLocalArray_hkbNode_dtor {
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

class hkbNode;

// src: PC_PDB_2019 0x141745090
template <>
hkLocalArray<hkbNode*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbNode_dtor

// @f4 0x141745150
namespace ns_hkLocalArray_hkbStateListener_dtor {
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

class hkbStateListener;

// src: PC_PDB_2019 0x141745150
template <>
hkLocalArray<hkbStateListener*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbStateListener_dtor

// @f4 0x141745280
namespace ns_hkLocalPointerMap_dtor_short {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141745280
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template class hkLocalPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace ns_hkLocalPointerMap_dtor_short

// @f4 0x141745310
namespace ns_hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename K> struct hkMapOperations {};
template <typename KEY, typename VAL, typename OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};
template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() { clearAndDeallocate(); }
    void clearAndDeallocate() { hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(Allocator::get()); }
};
template <typename K, typename V, typename Allocator>
class hkPointerMap {
public:
    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, Allocator> m_map;
};
template <typename K, typename V, typename Allocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator> {
public:
    ~hkLocalPointerMap();
    char* m_mem;   // 10
    int m_size;    // 18
};
class hkbGenerator;

// src: PC_PDB_2019 0x141745310
template <>
hkLocalPointerMap<hkbGenerator*, int, hkContainerHeapAllocator>::~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate();
    hkDeallocateStack(m_mem, m_size);
}
}   // namespace ns_hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_dtor

// @f4 0x141745800
namespace ns_hkbVariableValueSet_dtor {
// src: PC_PDB_2019 0x141745800

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem16 {
    uint8_t b[16];
};

class __declspec(novtable) hkbVariableValueSet : public hkReferencedObject {
public:
    virtual ~hkbVariableValueSet();
    hkPodArray<uint32_t> m_unk10;         // +0x10
    hkPodArray<Elem16> m_unk20;           // +0x20
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk30; // +0x30
};

hkbVariableValueSet::~hkbVariableValueSet() {
}
}   // namespace ns_hkbVariableValueSet_dtor
