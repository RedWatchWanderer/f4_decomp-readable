// Functions of Havok/behavior/behavior/modifier/twist/hkbTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef66a0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbTwistModifier_ctor_void {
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
    HKB_NODE_TYPE_TWIST_MODIFIER = 0x5b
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
// Twists a chain of bones about an axis.  src: PC_PDB_2019 (class name, field names and types of 0x141ef66a0)
class hkbTwistModifier : public hkbModifier {
public:
    // src: reasoned
    enum SetAngleMethod { LINEAR = 0, RAMPED = 1 };
    // src: reasoned
    enum RotationAxisCoordinates { ROTATION_AXIS_IN_MODEL_COORDINATES = 0, ROTATION_AXIS_IN_PARENT_COORDINATES = 1, ROTATION_AXIS_IN_LOCAL_COORDINATES = 2 };

    hkbTwistModifier();

    hkVector4f m_axisOfRotation;                                          // +60
    float m_twistAngle;                                                   // +70
    short m_startBoneIndex;                                               // +74
    short m_endBoneIndex;                                                 // +76
    hkEnum<SetAngleMethod, signed char> m_setAngleMethod;                 // +78
    hkEnum<RotationAxisCoordinates, signed char> m_rotationAxisCoordinates;  // +79
    hkBool m_isAdditive;                                                  // +7A
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;          // +80
    hkArray<short, hkContainerHeapAllocator> m_parentBoneIndices;         // +90
};

// Sets a twist about +X with no bones chosen yet; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ef66a0
hkbTwistModifier::hkbTwistModifier() :
    hkbModifier(HKB_NODE_TYPE_TWIST_MODIFIER), m_axisOfRotation(1.0f, 0.0f, 0.0f, 0.0f), m_twistAngle(0.0f),
    m_startBoneIndex(-1), m_endBoneIndex(-1), m_setAngleMethod(LINEAR),
    m_rotationAxisCoordinates(ROTATION_AXIS_IN_MODEL_COORDINATES), m_isAdditive(true)
{
    m_userData |= 1;
}
}   // namespace ns_hkbTwistModifier_ctor_void
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef6730
namespace ns_hkbTwistModifier_ctor_hkbTwistModifier {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbTwistModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbTwistModifier_ctor_hkbTwistModifier(Object2* apArg1, Object* apArg2)
{
    hkbNode_ctor_hkbNode(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = hkbTwistModifier_vftable;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    hkString_memCpy(&apArg1->m60, &apArg2->m60, 0 + 0x1b);
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace ns_hkbTwistModifier_ctor_hkbTwistModifier

// @f4 0x141ef67c0
namespace ns_hkbTwistModifier_activate {
class hkaSkeleton
{
public:
    const short* parents() const { return *reinterpret_cast<const short* const*>(reinterpret_cast<const char*>(this) + 24); }
};
class hkbCharacter
{
public:
    const hkaSkeleton* skeleton() const
    {
        const char* setup = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 120);
        return *reinterpret_cast<const hkaSkeleton* const*>(setup + 32);
    }
};
class hkbContext
{
public:
    hkbCharacter* m_character;
};
class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBone, short endBone, hkArray<short>& chain);
};
class hkbTwistModifier
{
protected:
    void getBonesForChain(short& startBoneIndex, short& endBoneIndex) const;
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x141ef67c0
void hkbTwistModifier::activate(const hkbContext& context)
{
    if (*reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 116) >= 0 &&
        *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 118) >= 0)
    {
        unsigned short startBoneIndex, endBoneIndex;
        {
            short start, end;
            getBonesForChain(start, end);
            startBoneIndex = static_cast<unsigned short>(start);
            endBoneIndex = static_cast<unsigned short>(end);
        }
        const hkaSkeleton* skeleton = context.m_character->skeleton();
        hkArray<short>& chain = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 128);
        if (hkaSkeletonUtils::getBoneChain(*skeleton, static_cast<short>(startBoneIndex), static_cast<short>(endBoneIndex), chain))
        {
            int parent = skeleton->parents()[static_cast<short>(startBoneIndex)];
            while (parent > -1)
            {
                hkArray<short>& ancestors = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 144);
                ancestors.pushBack(static_cast<short>(parent));
                parent = skeleton->parents()[parent];
            }
        }
    }
}
}   // namespace ns_hkbTwistModifier_activate

// @f4 0x141ef68b0
namespace ns_hkbTwistModifier_deactivate {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    int m88; // +0x88
    uint8_t pad8c[0xc];
    int m98; // +0x98
};


int hkbTwistModifier_deactivate(Object* apArg1)
{
    apArg1->m88 = 0;
    apArg1->m98 = 0;
    return 0;
}
}   // namespace ns_hkbTwistModifier_deactivate

// @f4 0x141ef6a90
namespace ns_hkbTwistModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbTwistModifier_ctor_hkbTwistModifier(uint64_t, uint64_t);

void hkbTwistModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  hkbTwistModifier_ctor_hkbTwistModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbTwistModifier_cloneNode

// @f4 0x141ef6ae0
namespace ns_hkbTwistModifier_modify {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x78];
    Object3* m78; // +0x78
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkbTwistModifierUtils_modifyInternal(void*, void*);

void hkbTwistModifier_modify(void* apArg1, Object* apArg2)
{
    hkbTwistModifierUtils_modifyInternal(apArg1, apArg2->m0->m78->m20);
}
}   // namespace ns_hkbTwistModifier_modify

// @f4 0x141ef6b00
namespace ns_hkbTwistModifier_predictiveModify {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void hkbTwistModifier_predictiveModify(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_hkbTwistModifier_predictiveModify

// @f4 0x141ef6b10
namespace ns_hkbTwistModifier_getBonesForChain {
struct RangeSource
{
    char pad00[0x74];
    uint16_t low;
    uint16_t high;
};

void hkbTwistModifier_getBonesForChain(RangeSource* source, uint16_t* outLow, uint16_t* outHigh)
{
    *outLow = source->low;
    *outHigh = source->high;
    if ((int16_t)*outLow > (int16_t)*outHigh)
    {
        *outLow = source->high;
        *outHigh = source->low;
    }
}
}   // namespace ns_hkbTwistModifier_getBonesForChain

// @f4 0x141ef6b40
namespace ns_hkbTwistModifier_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray(hkFinishLoadedObjectFlag flag)
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

class hkbTwistModifier : public hkbModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_80[0x80 - 0x60];
    hkArray<short> m_boneChainIndices;
    hkArray<short> m_parentBoneIndices;
};

// src: PC_PDB_2019 0x141ef6b40
hkbTwistModifier::hkbTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_boneChainIndices(flag)
    , m_parentBoneIndices(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 0x5b;
    m_flags |= 1;
}
}   // namespace ns_hkbTwistModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef6bf0
namespace ns_hkbTwistModifier_dtor {
struct Object;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkbNode_dtor(Object*);

struct BufferPair {
    uint8_t unk000[0x80];
    void* dataLow;
    uint32_t flagLow;
    int32_t countLow;
    void* dataHigh;
    uint32_t flagHigh;
    int32_t countHigh;
};

void hkbTwistModifier_dtor(BufferPair* object)
{
    int32_t highCount = object->countHigh;
    object->flagHigh = 0;
    if (highCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(highCount & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->dataHigh, bytes);
    }
    object->dataHigh = 0;
    int32_t* highCountSlot = &object->countHigh;
    *highCountSlot = static_cast<int32_t>(0x80000000u);
    int32_t lowCount = highCountSlot[-4];
    object->flagLow = 0;
    if (lowCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(lowCount & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->dataLow, bytes);
    }
    object->dataLow = 0;
    object->countLow = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(reinterpret_cast<Object*>(object));
}
}   // namespace ns_hkbTwistModifier_dtor

// @f4 0x141ef6ca0
namespace ns_hkbTwistModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbTwistModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbTwistModifier_operator_new

// @f4 0x141ef6cd0
namespace ns_hkbTwistModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbTwistModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbTwistModifier_operator_delete

// @f4 0x141ef6d20
namespace ns_hkbTwistModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbTwistModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbTwistModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbTwistModifier_scalar_deleting_dtor
