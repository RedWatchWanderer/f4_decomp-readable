// Functions of Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141ed2ad0
namespace ns_hkbEvaluateHandleModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    unsigned char m80; // +0x80
    uint8_t pad81[0x3];
    int m84; // +0x84
    int m88; // +0x88
    unsigned char m8c; // +0x8c
    uint8_t pad8d[0x3];
    void* m90; // +0x90
    unsigned int m98; // +0x98
    uint8_t pad9c[0xc];
    void* ma8; // +0xa8
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbHandle_vftable[];
extern unsigned char hkbEvaluateHandleModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbEvaluateHandleModifier_ctor(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x5d);
    apArg1->m50 = 1;
    apArg1->m0 = hkbEvaluateHandleModifier_vftable;
    (&apArg1->m58)[0] = 0;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m70)[0] = g_vectorfConstants_32_m128_f32_0;
    apArg1->m80 = 0;
    (&apArg1->m84)[0] = 0;
    apArg1->m88 = 0x3f800000;
    apArg1->m8c = 0;
    (&apArg1->m90)[0] = hkbHandle_vftable;
    apArg1->m98 = 0xffff0001;
    apArg1->ma8 = 0;
    return apArg1;
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor

// @f4 0x141ed2b60
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEvaluateHandleModifier_ctor_2 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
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
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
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

class hkLocalFrame;
class hkbCharacter;
// A handle to a point on a character or in the world.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    hkLocalFrame* m_frame;       // +10
    hkRefPtr<hkReferencedObject> m_rigidBody;  // +18  name and type src: reasoned
    hkbCharacter* m_character;   // +20
    short m_animationBoneIndex;  // +28
};

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};

// Computes the position and rotation of a handle.  src: PC_PDB_2019 (class name, field names and types of 0x141ed2b60)
class hkbEvaluateHandleModifier : public hkbModifier {
public:
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT = 0, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY = 1 };

    // src: PC_PDB_2019 0x141ed2b60
    hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod);

    hkRefPtr<hkbHandle> m_handle;               // +58
    hkVector4f m_handlePositionOut;             // +60
    hkQuaternionf m_handleRotationOut;          // +70
    hkBool m_isValidOut;                        // +80
    float m_extrapolationTimeStep;              // +84
    float m_handleChangeSpeed;                  // +88
    hkEnum<HandleChangeMode, signed char> m_handleChangeMode;  // +8C
    hkbHandle m_oldHandle;                      // +90
    hkVector4f m_oldHandlePosition;             // +C0
    hkQuaternionf m_oldHandleRotation;          // +D0
    float m_timeSinceLastModify;                // +E0
    hkBool m_smoothlyChangingHandles;           // +E4
};

// src: PC_PDB_2019 0x141ed2b60
hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod) :
    hkbModifier(mod), m_handlePositionOut(mod.m_handlePositionOut), m_handleRotationOut(mod.m_handleRotationOut),
    m_isValidOut(false), m_extrapolationTimeStep(mod.m_extrapolationTimeStep), m_handleChangeSpeed(mod.m_handleChangeSpeed),
    m_handleChangeMode(mod.m_handleChangeMode)
{
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed2cf0
namespace ns_hkbEvaluateHandleModifier_activate {
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;

class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = static_cast<hkReferencedObject *>(0);
    m_character = 0;
    m_animationBoneIndex = -1;
  }
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
};

class hkbEvaluateHandleModifier {
public:
  virtual void activate(const hkbContext &context);

private:
  char m_pad0[0x58];
  hkVector4f m_handlePositionOut;
  hkVector4f m_handleRotationOut;
  hkBool m_isValidOut;
  char m_pad1[0x90 - 0x81];
  hkbHandle m_oldHandle;
  char m_pad2[0xe0 - 0xc0];
  float m_timeSinceLastModify;
  hkBool m_smoothlyChangingHandles;
};

// src: PC_PDB_2019 0x141ed2cf0
void hkbEvaluateHandleModifier::activate(const hkbContext &context) {
  m_handlePositionOut.setZero();
  m_handleRotationOut = g_vectorfConstants_32_m128_f32_0;
  m_isValidOut = false;
  m_oldHandle.clear();
  m_smoothlyChangingHandles = false;
  m_timeSinceLastModify = 0.0f;
}
}   // namespace ns_hkbEvaluateHandleModifier_activate

// @f4 0x141ed2da0
namespace ns_hkbEvaluateHandleModifier_update {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

class hkbEvaluateHandleModifier
{
public:
    uint8_t unknown008[0xd8];
    float unknown0e0;
    virtual void update(const hkbContext& context, float seconds);
};

void hkbEvaluateHandleModifier_update(hkbEvaluateHandleModifier* object, const hkbContext& context, float seconds)
{
    object->unknown0e0 += seconds;
}
}   // namespace ns_hkbEvaluateHandleModifier_update

// @f4 0x141ed2dc0
namespace ns_hkbEvaluateHandleModifier_deactivate {
// src: PC_PDB_2019 0x141ed2dc0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbEvaluateHandleModifier_deactivate

// @f4 0x141ed2e30
namespace ns_hkbEvaluateHandleModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEvaluateHandleModifier_ctor_2(uint64_t, uint64_t);

void hkbEvaluateHandleModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbEvaluateHandleModifier_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbEvaluateHandleModifier_cloneNode

// @f4 0x141ed3430
namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed3430

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    hkReferencedObject(hkFinishLoadedObjectFlag)
    {
        m_memSizeAndFlags = 0xffff;
        m_referenceCount = 1;
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    hkRefPtr(hkFinishLoadedObjectFlag) {}
};

class hkLocalFrame;
class hkpRigidBody;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    hkRefPtr<hkLocalFrame> m_frame;
    hkpRigidBody* m_rigidBody;
    hkbCharacter* m_character;
    int m_animationBoneIndex;

    hkbHandle(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_frame(flag)
    {
    }
};

class hkbBindable : public hkReferencedObject
{
public:
    unsigned char m_bindablePad[0x30];

    hkbBindable(hkFinishLoadedObjectFlag flag);
};

class hkbNode : public hkbBindable
{
public:
    unsigned char m_nodePad[0x03];
    unsigned char m_type;
    unsigned char m_nodeTail[0x04];

    hkbNode(hkFinishLoadedObjectFlag flag);
};

class hkbModifier : public hkbNode
{
public:
    unsigned char m_modifierPad[0x10];

    hkbModifier(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag)
    {}
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
    hkRefPtr<hkbHandle> m_handle;
    unsigned char m_midPad[0x30];
    hkbHandle m_oldHandle;
    unsigned char m_tail[0x30];

    hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag);
};

hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_handle(flag)
    , m_oldHandle(flag)
{
    m_oldHandle.m_rigidBody = nullptr;
    if (flag.m_finishing)
    {
        m_type = 0x5d;
    }
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed34d0
namespace ns_hkRefPtr_hkbHandle_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbHandle_dtor

// @f4 0x141ed3530
namespace ns_hkbEvaluateHandleModifier_operator_new {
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

void hkbEvaluateHandleModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEvaluateHandleModifier_operator_new

// @f4 0x141ed3560
namespace ns_hkbEvaluateHandleModifier_operator_delete {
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

void hkbEvaluateHandleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEvaluateHandleModifier_operator_delete

// @f4 0x141ed35b0
namespace ns_hkRefPtr_hkbHandle_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ed35b0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbHandle_operator_assign

// @f4 0x141ed3670
namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEvaluateHandleModifier_dtor(void* self);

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
    hkbEvaluateHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor
