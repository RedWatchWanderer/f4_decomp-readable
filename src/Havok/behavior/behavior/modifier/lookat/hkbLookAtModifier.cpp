// Functions of Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141eec710
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbLookAtModifier_ctor_void {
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
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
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
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// Turns the head and neck toward a target.  src: PC_PDB_2019 (class name, field names and types of 0x141eec710)
class hkbLookAtModifier : public hkbModifier {
public:
    hkbLookAtModifier();

    hkVector4f m_targetWS;                 // +60
    hkVector4f m_headForwardLS;            // +70
    hkVector4f m_neckForwardLS;            // +80
    hkVector4f m_neckRightLS;              // +90
    hkVector4f m_eyePositionHS;            // +A0
    float m_newTargetGain;                 // +B0
    float m_onGain;                        // +B4
    float m_offGain;                       // +B8
    float m_limitAngleDegrees;             // +BC
    float m_limitAngleLeft;                // +C0
    float m_limitAngleRight;               // +C4
    float m_limitAngleUp;                  // +C8
    float m_limitAngleDown;                // +CC
    short m_headIndex;                     // +D0
    short m_neckIndex;                     // +D2
    hkBool m_isOn;                         // +D4
    hkBool m_individualLimitsOn;           // +D5
    hkBool m_isTargetInsideLimitCone;      // +D6
    hkVector4f m_lookAtLastTargetWS;       // +E0
    float m_lookAtWeight;                  // +F0
};

// Sets the default look-at: head and neck forward along +Y, neck right along +X, limits of 45 degrees.
// src: PC_PDB_2019 0x141eec710
hkbLookAtModifier::hkbLookAtModifier() :
    hkbModifier(HKB_NODE_TYPE_LOOK_AT_MODIFIER), m_targetWS(g_vectorfConstants_2_m128_f32_0), m_headForwardLS(0.0f, 1.0f, 0.0f, 0.0f),
    m_neckForwardLS(0.0f, 1.0f, 0.0f, 0.0f), m_neckRightLS(1.0f, 0.0f, 0.0f, 0.0f), m_eyePositionHS(0.0f, 0.0f, 0.0f, 0.0f),
    m_newTargetGain(0.2f), m_onGain(0.05f), m_offGain(0.05f), m_limitAngleDegrees(45.0f), m_limitAngleLeft(90.0f),
    m_limitAngleRight(-90.0f), m_limitAngleUp(30.0f), m_limitAngleDown(-30.0f), m_headIndex(-1), m_neckIndex(-1),
    m_isOn(true), m_individualLimitsOn(false), m_isTargetInsideLimitCone(false), m_lookAtLastTargetWS(g_vectorfConstants_2_m128_f32_0),
    m_lookAtWeight(0.0f)
{
}
}   // namespace ns_hkbLookAtModifier_ctor_void
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eec800
namespace ns_hkbLookAtModifier_ctor_hkbLookAtModifier {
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
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x75];
    unsigned char md6; // +0xd6
    uint8_t padd7[0x9];
    __m128 me0; // +0xe0
    int mf0; // +0xf0
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbLookAtModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbLookAtModifier_ctor_hkbLookAtModifier(Object2* apArg1, Object* apArg2)
{
    hkbNode_ctor_hkbNode(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = hkbLookAtModifier_vftable;
    (&apArg1->md6)[0] = 0;
    apArg1->me0 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->mf0)[0] = 0;
    hkString_memCpy(&apArg1->m60, &apArg2->m60, 0x76);
    return apArg1;
}
}   // namespace ns_hkbLookAtModifier_ctor_hkbLookAtModifier

// @f4 0x141eec880
namespace ns_hkbLookAtModifier_activate {
// Havok behavior types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141eec880

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad; // 0x00
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    hkBool& operator=(bool b)
    {
        m_bool = b ? 1 : 0;
        return *this;
    }

    char m_bool; // 0x00
};

class hkbContext
{
};

class hkbModifier
{
public:
    virtual ~hkbModifier();

private:
    char m_modifierData[0x58]; // 0x08
};

class hkbLookAtModifier : public hkbModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    hkVector4f m_targetWS;            // 0x60
    hkVector4f m_headForwardLS;       // 0x70
    hkVector4f m_neckForwardLS;       // 0x80
    hkVector4f m_neckRightLS;         // 0x90
    hkVector4f m_eyePositionHS;       // 0xa0
    float m_newTargetGain;            // 0xb0
    float m_onGain;                   // 0xb4
    float m_offGain;                  // 0xb8
    float m_limitAngleDegrees;        // 0xbc
    float m_limitAngleLeft;           // 0xc0
    float m_limitAngleRight;          // 0xc4
    float m_limitAngleUp;             // 0xc8
    float m_limitAngleDown;           // 0xcc
    short m_headIndex;                // 0xd0
    short m_neckIndex;                // 0xd2
    hkBool m_isOn;                    // 0xd4
    hkBool m_individualLimitsOn;      // 0xd5
    hkBool m_isTargetInsideLimitCone; // 0xd6
    hkVector4f m_lookAtLastTargetWS;  // 0xe0
    float m_lookAtWeight;             // 0xf0
};

void hkbLookAtModifier::activate(const hkbContext& context)
{
    m_lookAtWeight = 0.0f;
    m_lookAtLastTargetWS.m_quad = _mm_setzero_ps();
    m_isTargetInsideLimitCone = false;
}
}   // namespace ns_hkbLookAtModifier_activate

// @f4 0x141eec8b0
namespace ns_hkbLookAtModifier_isValid {
struct Object
{
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0xb8];
    int16_t headIndex;
    int16_t neckIndex;
};

extern char string_1582[];
extern char string_1594[];
extern char string_2338;

void* hkbVariableBindingSet_findBindingByMemberPath(void* object, const char* name);
void hkStringPtr_operator_assign_char(void* target, void* data);

bool hkbLookAtModifier_isValid(Object* object, void* unused, void* target)
{
    void* lookup = object->unk10;

    bool head = (object->headIndex >= 0) ||
                (lookup != 0 && hkbVariableBindingSet_findBindingByMemberPath(lookup, string_1582) != 0);

    bool neck = (object->neckIndex >= 0) ||
                (lookup != 0 && hkbVariableBindingSet_findBindingByMemberPath(lookup, string_1594) != 0);

    if (head + neck < 2)
    {
        hkStringPtr_operator_assign_char(target, &string_2338);
        return false;
    }
    return true;
}
}   // namespace ns_hkbLookAtModifier_isValid

// @f4 0x141eec960
namespace ns_hkbLookAtModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbLookAtModifier_ctor_hkbLookAtModifier(uint64_t, uint64_t);

void hkbLookAtModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  if (value1 == 0) {
    return;
  }
  hkbLookAtModifier_ctor_hkbLookAtModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbLookAtModifier_cloneNode

// @f4 0x141eec9b0
namespace ns_hkbLookAtModifier_modify {
extern uint32_t hkMonitorStream_m_instance;
extern uint8_t string_92;

void hkbLookAtModifierUtils_modifyInternal(void* first, void* second, void* third, float factor);

struct ProfileEntry {
    const void* name;
    uint32_t time;
    uint32_t unk0c;
};

struct ProfileBuffer {
    uint64_t unk00;
    ProfileEntry* cursor;
    uint64_t unk10;
    ProfileEntry* end;
};

static inline void PushProfile(ProfileBuffer* buffer, const void* name)
{
    ProfileEntry* cursor = buffer->cursor;
    if (cursor < buffer->end) {
        cursor->name = name;
        cursor->time = (uint32_t)__rdtsc();
        buffer->cursor = cursor + 1;
    }
}

struct Inner {
    uint8_t unk00[0x20];
    void* unk20;
};

struct Middle {
    uint8_t unk00[0x78];
    Inner* unk78;
};

struct Outer {
    Middle* unk00;
};

void hkbLookAtModifier_modify(void* first, Outer* second, void* third)
{
    ProfileBuffer* buffer = (ProfileBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    PushProfile(buffer, "TtLookAtModifier");

    hkbLookAtModifierUtils_modifyInternal(first, second->unk00->unk78->unk20, third, 0.0f);

    buffer = (ProfileBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    PushProfile(buffer, &string_92);
}
}   // namespace ns_hkbLookAtModifier_modify

// @f4 0x141eeca70
namespace ns_hkbLookAtModifier_predictiveModify {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x78];
    Object5* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


extern int hkMonitorStream_m_instance;
void* hkbLookAtModifierUtils_modifyInternal(void*, void*, void*, float);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbLookAtModifier_predictiveModify(void* apArg1, Object3* apArg2, void* apArg3, float apArg4)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtLookAtModifier";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkbLookAtModifierUtils_modifyInternal(apArg1, apArg2->m0->m78->m20, apArg3, apArg4);
    Object* result3 = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        result3->m8->m0 = "Et";
        value5->m8 = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
}
}   // namespace ns_hkbLookAtModifier_predictiveModify

// @f4 0x141eecb40
namespace ns_hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141eecb40

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

    void* m_data;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    void* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbLookAtModifier : public hkbModifier
{
public:
    hkbLookAtModifier(hkFinishLoadedObjectFlag flag);
};

hkbLookAtModifier::hkbLookAtModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_LOOK_AT_MODIFIER;
}
}   // namespace ns_hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141eecb80
namespace ns_hkbLookAtModifier_operator_new {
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

void hkbLookAtModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbLookAtModifier_operator_new

// @f4 0x141eecbb0
namespace ns_hkbLookAtModifier_operator_delete {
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

void hkbLookAtModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbLookAtModifier_operator_delete

// @f4 0x141eecc00
namespace ns_hkbLookAtModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLookAtModifier_scalar_deleting_dtor
