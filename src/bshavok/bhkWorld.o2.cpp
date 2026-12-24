// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141d6e000
namespace ns_hknpBSWorld_removeConstraintBodyMapEntry {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint32_t m_state;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint {
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    uint64_t m_data[6];
};

template <typename KEY>
struct hkMultiMapOperations {
    static __forceinline unsigned int hash(KEY key, unsigned int mod) { return ((unsigned int)key >> 4) * 2654435761u & mod; }
    static __forceinline hkBool32 isValid(KEY key) { return key != KEY(-1); }
    static __forceinline hkBool32 equal(KEY key0, KEY key1) { return key0 == key1; }
};

class Dummy;

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    typedef Dummy* Iterator;

    struct KeyValuePair {
        KEY key;
        VAL val;
    };

    void remove(Iterator it);

    __forceinline Iterator findKeyValue(KEY key, VAL val) const
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
            const KeyValuePair& pair = m_elem[i];
            if (OPS::equal(pair.key, key) && pair.val == val) {
                return (Iterator)(uint64_t)i;
            }
        }
        return (Iterator)(int64_t)(m_hashMod + 1);
    }

    __forceinline bool isValid(Iterator it) const { return (int)(int64_t)it <= m_hashMod; }

    __forceinline void removeKeyValue(KEY key, VAL val)
    {
        Iterator it = findKeyValue(key, val);
        if (isValid(it)) {
            remove(it);
        }
    }

    KeyValuePair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpWorld;

class hknpBSWorld {
public:
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId aConstraintId);

    const hknpConstraint& getConstraint(const hknpConstraintId& id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        const hknpConstraint& constraint = m_constraints[id.value()];
        m_threadSafetyCheck.releaseReadAccess();
        return constraint;
    }

    uint64_t m_header[37];
    hknpConstraint* m_constraints;
    uint64_t m_managers[172];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t m_world[16];
    hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator> ConstrainedBodyFromBody;
};

// src: PC_PDB_2019 0x141d6e000
void hknpBSWorld::removeConstraintBodyMapEntry(hknpWorld*, hknpConstraintId aConstraintId)
{
    const hknpConstraint& constraint = getConstraint(aConstraintId);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdA, constraint.m_bodyIdB);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdB, constraint.m_bodyIdA);
}
}   // namespace ns_hknpBSWorld_removeConstraintBodyMapEntry

// @f4 0x141d6e130
namespace ns_BSClothJobs_Clear {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
struct hkRefPtr {
    ~hkRefPtr() { object->removeReference(); }

    hkReferencedObject* object;
};

struct ShapeEntry {
    uint8_t unk00[0x20];
    hkRefPtr shape;
    uint8_t unk28[0x18];
};

// A Havok array.  src: modding community (hkArray)
struct ShapeEntryArray {
    ShapeEntry* data;
    int32_t size;
    int32_t capacityAndFlags;
};

extern ShapeEntryArray BSClothJobs_ClothJobA;

// Releases every cached shape and empties the cache.
void BSClothJobs_Clear() {
    ShapeEntry* entry = BSClothJobs_ClothJobA.data;
    ShapeEntry* last = BSClothJobs_ClothJobA.data + BSClothJobs_ClothJobA.size;
    for (; entry != last; ++entry) {
        entry->~ShapeEntry();
    }
    BSClothJobs_ClothJobA.size = 0;
}
}   // namespace ns_BSClothJobs_Clear

// @f4 0x141d6e6a0
namespace ns_bhkWorld_SetOrigin {
extern "C" float fBS2HkScaleSC_bhkWorld;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern "C" void bhkWorld_SethkOrigin(void* object, Vector4* value);

void bhkWorld_SetOrigin(void* object, Vector4* source)
{
    float scale = fBS2HkScaleSC_bhkWorld;
    Vector4 result;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    bhkWorld_SethkOrigin(object, &result);
}
}   // namespace ns_bhkWorld_SetOrigin

// @f4 0x141d6e6f0
namespace ns_bhkWorld_GetOrigin {
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_4_bhkWorld[];
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_8_bhkWorld[];
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_16_bhkWorld[];
extern unsigned char fHk2BSScaleSC_bhkWorld[];

void bhkWorld_GetOrigin(__int64 a0, __int64 a1)
{
    __m128 v1001;
    float v1002;
    __m128 v1003;
    __m128 v1004;
    __m128 v1005;
    __m128 v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 t5002;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 t5003;
    __m128 v1028;
    v1001 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_4_bhkWorld));
    v1002 = (float)((float)(*(float*)fHk2BSScaleSC_bhkWorld));
    v1003 = _mm_and_ps(v1001, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1004 = (__m128)(v1003);
    v1005 = _mm_shuffle_ps(v1004, v1003, (int)78);
    v1006 = _mm_or_ps(v1005, v1003);
    v1007 = (__m128)(v1006);
    v1008 = _mm_shuffle_ps(v1007, v1006, (int)177);
    v1009 = _mm_or_ps(v1008, v1006);
    t5001 = _mm_set_ss(v1002);
    v1010 = _mm_mul_ss(v1009, t5001);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)))), v1010);
    v1011 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_8_bhkWorld));
    v1012 = _mm_and_ps(v1011, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1013 = (__m128)(v1012);
    v1014 = _mm_shuffle_ps(v1013, v1012, (int)78);
    v1015 = _mm_or_ps(v1014, v1012);
    v1016 = (__m128)(v1015);
    v1017 = _mm_shuffle_ps(v1016, v1015, (int)177);
    v1018 = _mm_or_ps(v1017, v1015);
    t5002 = _mm_set_ss(v1002);
    v1019 = _mm_mul_ss(v1018, t5002);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 4)), v1019);
    v1020 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_16_bhkWorld));
    std::atomic_signal_fence(std::memory_order_seq_cst); v1021 = _mm_and_ps(v1020, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1022 = (__m128)(v1021);
    v1023 = _mm_shuffle_ps(v1022, v1021, (int)78);
    v1024 = _mm_or_ps(v1023, v1021);
    v1025 = (__m128)(v1024);
    v1026 = _mm_shuffle_ps(v1025, v1024, (int)177);
    v1027 = _mm_or_ps(v1026, v1024);
    t5003 = _mm_set_ss(v1002);
    v1028 = _mm_mul_ss(v1027, t5003);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 8)), v1028);
    return;
}
}   // namespace ns_bhkWorld_GetOrigin

// @f4 0x141d6e780
namespace ns_bhkWorld_SethkOrigin {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpWorld_shiftBroadPhase(__int64, __int64, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockRead(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

__declspec(align(16)) struct Frame
{
    __int64 q[2];
};

float bhkWorld_SethkOrigin(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v1007;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1044;
    __m128 v1071;
    float t5001;
    v1007 = (__int64)((__int64)(a0));
    v1009 = (unsigned int)((int)5433);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned int)((int)1);
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (v1007 == (__int64)0) goto L141d6e7df;
        v1012 = (__int64)(*(__int64*)((char*)(v1007) + 96));
        if (v1012 == (__int64)0) goto L141d6e7e1;
        v1013 = (__int64)(v1012 + (__int64)1752);
        BSReadWriteLock_LockForWrite((__int64)(v1013));
        goto L141d6e7e1;
    }
    v1011 = (unsigned int)((int)2);
    L141d6e7df:;
    v1012 = (unsigned int)((unsigned int)0);
    L141d6e7e1:;
    v1027 = (__int64)(*(__int64*)((char*)(v1007) + 96));
    v1028 = (__int64)((__int64)&lframe);
    v1029 = (unsigned int)((unsigned int)0);
    v1030 = (__int64)(v1010);
    hknpWorld_shiftBroadPhase((__int64)(v1027), (__int64)(v1030), (__int64)(v1028), (int)((int)(v1029)));
    if (v1012 != (__int64)0) {
        v1044 = (__int64)(v1012 + (__int64)1752);
        if (v1011 == (unsigned int)0) {
            BSReadWriteLock_UnlockRead((__int64)(v1044));
            goto L141d6e811;
        }
        BSReadWriteLock_UnlockWrite((__int64)(v1044));
    }
    L141d6e811:;
    v1071 = (__m128)(*(__m128*)((char*)((__int64)&lframe)));
    *(__m128*)((char*)(v1007) + 80) = (__m128)(v1071);
    t5001 = _mm_cvtss_f32(v1071);
    return (float)(t5001);
}
}   // namespace ns_bhkWorld_SethkOrigin

// @f4 0x141d74010
namespace ns_lambda_6efd7864_operator_call {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    void activateBody(hknpBodyId bodyId);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

struct ActivateBody
{
    hknpWorld* world;
    int lambda_6efd7864_operator_call(hknpBodyId aBodyId) const;
};

// src: PC_PDB_2019 0x141d74010
int ActivateBody::lambda_6efd7864_operator_call(hknpBodyId aBodyId) const
{
    if (world->isBodyValid(aBodyId))
        world->activateBody(aBodyId);
    return 1;
}
}   // namespace ns_lambda_6efd7864_operator_call

// @f4 0x141d740b0
namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_executeCommand {
class hknpWorld;
class hkcdVertex;
class hkAabb;
struct hknpShapeType { enum Enum : int; };

template <class T> class hkSignal1 {
public:
    void fire(T flags);
};

class hknpShapeSignals {
public:
    hkSignal1<hkUint8> m_shapeMutated;
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();

    hkUint32 shapeProperties;
    hkReal m_convexRadius;
    hkUint8 remainingShapeData[0x18];
};

template <class T> struct hkRelArray {
    hkUint16 m_size;
    hkUint16 m_offset;

    const T* begin() const {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpConvexShape* m_childShape;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};

struct hknpApiCommand { hkUint8 commandHeader[0x10]; };
namespace DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f m_scale;
        hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
        hknpShape::ScaleMode m_scaleMode;
        void executeCommand(hknpWorld*) const;
    };
}

// src: PC_PDB_2019 0x141d740b0
void DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::executeCommand(hknpWorld*) const {
    hknpScaledConvexShape& shape = *spScaledConvexShape.val();
    const hknpConvexShape& child = *shape.m_childShape;
    // Q14: Bind the in/out radius and snapshot the mode before copying the scale.
    hkReal& radius = shape.m_convexRadius;
    const hknpShape::ScaleMode mode = m_scaleMode;

    shape.m_scale = m_scale;
    radius = child.m_convexRadius;
    hknpShapeUtil::calcScalingParameters(child.getType(), child.m_vertices.begin(),
        child.m_vertices.m_size, mode, &shape.m_scale, &radius, &shape.m_translation);

    hkVector4f scaleX;
    scaleX.setBroadcast<0>(shape.m_scale);
    shape.m_scale.setInt24W(scaleX.equal(shape.m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>());

    if (shape.getMutationSignals())
        shape.getMutationSignals()->m_shapeMutated.fire(3);
}
}   // namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_executeCommand

// @f4 0x141d746e0
namespace ns_lambda_dfcf8f7c_operator_call {
// Reader/writer lock: the writing thread and the lock count.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockValue;
};

// BSReadWriteLock::LockWrite (named after its bound neighbours TryLockWrite/UnlockWrite).
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// Visitor step: takes the write lock that sits at offset 0x6D8 of the visited object, and asks to keep going.
uint32_t lambda_dfcf8f7c_operator_call(void* visitor, char* object)
{
    BSReadWriteLock_LockForWrite(reinterpret_cast<BSReadWriteLock*>(object + 0x6d8));
    return 1;
}
}   // namespace ns_lambda_dfcf8f7c_operator_call

// @f4 0x141d74700
namespace ns_lambda_dfcf8f7c_helper_func_cdecl {
struct Member6d8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x6d8];
	Member6d8 k6d8;
};
void BSReadWriteLock_LockForWrite(void* apThis);

int lambda_dfcf8f7c_helper_func_cdecl(Object* apThis)
{
	BSReadWriteLock_LockForWrite(&apThis->k6d8);
	return 1;
}
}   // namespace ns_lambda_dfcf8f7c_helper_func_cdecl

// @f4 0x141d74730
namespace ns_lambda_7f50d2d3_operator_call {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

union ReferenceWord
{
    long raw;
    struct
    {
        uint32_t count : 16;
        uint32_t memSize : 16;
    } bits;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();

    union
    {
        long memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        } halves;
    };

    void RemoveReference()
    {
        if (halves.memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                ReferenceWord word;
                word.raw = oldValue;
                word.bits.count = word.bits.count - 1;
                newValue = word.raw;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                DeleteThisReferencedObject();
        }
    }
};

class LockedWorld : public hkReferencedObject
{
public:
    BSReadWriteLock& GetLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x6d8); }
};

struct WorldUnlocker
{
    int lambda_7f50d2d3_operator_call(LockedWorld* world);
};

int WorldUnlocker::lambda_7f50d2d3_operator_call(LockedWorld* world)
{
    world->GetLock().UnlockWrite();
    world->RemoveReference();
    return 1;
}
}   // namespace ns_lambda_7f50d2d3_operator_call

// @f4 0x141d74790
namespace ns_lambda_7f50d2d3_helper_func_cdecl {
struct BSReadWriteLock
{
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

class Owner : public Shared
{
public:
    char pad[0x6d8 - 0x10];
    BSReadWriteLock lock;           // 0x6d8

    int lambda_7f50d2d3_helper_func_cdecl() throw();
};

int Owner::lambda_7f50d2d3_helper_func_cdecl() throw()
{
    lock.UnlockWrite();
    Release();
    return 1;
}
}   // namespace ns_lambda_7f50d2d3_helper_func_cdecl

// @f4 0x141d74a00
namespace ns_BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int

// @f4 0x141d74a20
namespace ns_BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_hknpBSWorld_hknpBSWorld_u_int_BSIntToType_8

// @f4 0x141d74a40
namespace ns_Find_bhkWorld {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkWorld(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkWorld

// @f4 0x141d74a90
namespace ns_Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener {
// A qword array with its element count. The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace ns_Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener

// @f4 0x141d74ae0
namespace ns_BSTSetBase_ForEach_lambda_6efd7864 {
void BSTScatterTableBase_ForEachImpl_bhkWorld(void* self, void** value);

void BSTSetBase_ForEach_lambda_6efd7864(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_bhkWorld((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6efd7864

// @f4 0x141d74b00
namespace ns_BSTSetBase_ForEach_lambda_7f50d2d3 {
void BSTScatterTableBase_ForEachImpl_bhkWorld_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_7f50d2d3(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_bhkWorld_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_7f50d2d3

// @f4 0x141d74b20
namespace ns_BSTSetBase_ForEach_lambda_dfcf8f7c {
extern "C" void BSReadWriteLock_LockForWrite(void* sub);
struct _141d74b20_Entry {
    uint8_t* key;
    _141d74b20_Entry* next;
};

struct _141d74b20_Iter {
    _141d74b20_Entry* cur;
    _141d74b20_Entry* end;

    _141d74b20_Iter(_141d74b20_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141d74b20_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141d74b20_Entry* entries;

    _141d74b20_Iter Begin() const {
        return _141d74b20_Iter(entries, cap);
    }

    _141d74b20_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d74b20
void _141d74b20_TraverseEntries(_141d74b20_Table* table) {
    _141d74b20_Iter it = table->Begin();
    _141d74b20_Entry* end = table->End();
    while (it.cur != end) {
        BSReadWriteLock_LockForWrite(it.cur->key + 0x6d8);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_dfcf8f7c

// @f4 0x141d74bc0
namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld {
struct hknpBodyId { int m_value; };
struct ScatterEntry { hknpBodyId value; int reserved; uint64_t key; };
struct ScatterTable {
    char reserved0[4];
    uint32_t entryCount;
    char reserved1[0x20 - 8];
    ScatterEntry* pTable;
};
// src: Havok Content Tools 2012.1.0
struct hknpThreadSafetyCheck {
    void acquireReadAccess();  // 0x1414b2500
    void releaseReadAccess();  // 0x1414b2640
};
// src: Havok Content Tools 2012.1.0
struct hknpBody { char reserved0[0x40]; uint8_t flags; char reserved1[0x90 - 0x41]; };
// src: Havok Content Tools 2012.1.0
struct hknpWorld {
    char reserved0[0x20];
    hknpBody* bodies;
    char reserved1[4];
    uint32_t numBodies;
    char reserved2[0x690 - 0x30];
    hknpThreadSafetyCheck threadSafetyCheck;
    void activateBody(hknpBodyId id);  // 0x1414c08d0
};
struct ForEachFunctor { hknpWorld** world; };
struct CheckPtr { hknpThreadSafetyCheck* p; };

// src: PC_PDB_2019 0x141d74bc0
void BSTScatterTableBase_ForEachImpl_bhkWorld(const ScatterTable* table, const ForEachFunctor& functor)
{
    ScatterEntry* const base = table->pTable;
    ScatterEntry* entry = 0;
    ScatterEntry* end = 0;
    if (base) {
        end = base + table->entryCount;
        entry = base;
        while (entry < end ? entry->key == 0 : false)
            ++entry;
    }
    ScatterEntry* loopEnd;
    if (table->pTable)
        loopEnd = base + table->entryCount;
    else
        loopEnd = 0;
    if (entry == loopEnd)
        return;

    do {
        hknpWorld** captured = functor.world;
        hknpBodyId id = entry->value;
        hknpWorld* world = *captured;
        CheckPtr check = {&world->threadSafetyCheck};
        check.p->acquireReadAccess();

        int activate;
        if (id.m_value != 0x7fffffff &&
            static_cast<uint32_t>(id.m_value) < (world->numBodies & 0x3fffffffu) &&
            (world->bodies[id.m_value].flags & 3))
            activate = true;
        else
            activate = false;

        check.p->releaseReadAccess();
        if (activate)
            (*captured)->activateBody(id);

        do {
            ++entry;
        } while (entry < end && entry->key == 0);
    } while (entry != loopEnd);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld

// @f4 0x141d74cd0
namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld_2 {
// src: PC_PDB_2019 0x141d74cd0

// The game's reader/writer lock; only its unlock is called here.
class BSReadWriteLock
{
public:
	void UnlockWrite();

	long writerThread;  // 00
	long lockCount;     // 04
};

// The Havok world of the game: a reference-counted object that carries a lock at +0x6d8.
class hknpBSWorld : public hkReferencedObject
{
public:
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
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t unk318;
	uint64_t unk320;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	uint64_t unk458;
	uint64_t unk460;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t unk478;
	uint64_t unk480;
	uint64_t unk488;
	uint64_t unk490;
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
	uint64_t unk4c0;
	uint64_t unk4c8;
	uint64_t unk4d0;
	uint64_t unk4d8;
	uint64_t unk4e0;
	uint64_t unk4e8;
	uint64_t unk4f0;
	uint64_t unk4f8;
	uint64_t unk500;
	uint64_t unk508;
	uint64_t unk510;
	uint64_t unk518;
	uint64_t unk520;
	uint64_t unk528;
	uint64_t unk530;
	uint64_t unk538;
	uint64_t unk540;
	uint64_t unk548;
	uint64_t unk550;
	uint64_t unk558;
	uint64_t unk560;
	uint64_t unk568;
	uint64_t unk570;
	uint64_t unk578;
	uint64_t unk580;
	uint64_t unk588;
	uint64_t unk590;
	uint64_t unk598;
	uint64_t unk5a0;
	uint64_t unk5a8;
	uint64_t unk5b0;
	uint64_t unk5b8;
	uint64_t unk5c0;
	uint64_t unk5c8;
	uint64_t unk5d0;
	uint64_t unk5d8;
	uint64_t unk5e0;
	uint64_t unk5e8;
	uint64_t unk5f0;
	uint64_t unk5f8;
	uint64_t unk600;
	uint64_t unk608;
	uint64_t unk610;
	uint64_t unk618;
	uint64_t unk620;
	uint64_t unk628;
	uint64_t unk630;
	uint64_t unk638;
	uint64_t unk640;
	uint64_t unk648;
	uint64_t unk650;
	uint64_t unk658;
	uint64_t unk660;
	uint64_t unk668;
	uint64_t unk670;
	uint64_t unk678;
	uint64_t unk680;
	uint64_t unk688;
	uint64_t unk690;
	uint64_t unk698;
	uint64_t unk6a0;
	uint64_t unk6a8;
	uint64_t unk6b0;
	uint64_t unk6b8;
	uint64_t unk6c0;
	uint64_t unk6c8;
	uint64_t unk6d0;
	BSReadWriteLock lock;  // 6d8
};

struct SetEntry
{
	hknpBSWorld* key;  // 00
	unsigned __int64 next;       // 08: zero when the slot is free
};

struct SetTable
{
	static bool Skippable(const SetEntry* p, const SetEntry* e) { return p < e && p->next == 0; }

	unsigned int unk00;
	unsigned int size;  // 04
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	SetEntry* entries;  // 20

	void BSTScatterTableBase_ForEachImpl_bhkWorld_2() const;
};

void SetTable::BSTScatterTableBase_ForEachImpl_bhkWorld_2() const
{
	SetEntry* last = 0;
	SetEntry* it = 0;
	SetEntry* end = 0;
	if (entries) {
		end = entries + size;
		it = entries;
		while (Skippable(it, end))
			++it;
	}
	if (entries)
		last = entries + size;
	for (; it != last;) {
		hknpBSWorld* world = it->key;
		world->lock.UnlockWrite();
		world->removeReference();
		do
			++it;
		while (it < end && it->next == 0);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld_2

// @f4 0x141d74da0
namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld_3 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForWrite  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// A physics world.  src: RTTI; layout src: reasoned (lock at +0x6d8)
class hknpBSWorld {
public:
    uint8_t pad000[0x6d8];
    BSReadWriteLock lock;
};

// A hash table: a set of physics worlds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class WorldSet {
public:
    struct Entry {
        hknpBSWorld* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBSWorld*,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_bhkWorld_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_dfcf8f7c4caefce714415872774ce214_>: write-locks each world (the lambda's type
// has no name in C++).
struct LockWorldsDfcf8f7c {
    BSContainer::ForEachResult operator()(hknpBSWorld* const& world)
    {
        world->lock.BSReadWriteLock_LockForWrite();
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void WorldSet::BSTScatterTableBase_ForEachImpl_bhkWorld_3<LockWorldsDfcf8f7c>(LockWorldsDfcf8f7c& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_bhkWorld_3

// @f4 0x141d74e40
namespace ns_BSTScatterTableBase_KillTable_void_bhkCharProxyController_u_int_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_bhkCharProxyController_u_int_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_bhkCharProxyController_u_int_bool

// @f4 0x141d74f00
namespace ns_BSTScatterTableBase_KillTable_void_bhkCharRigidBodyController_u_int_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_bhkCharRigidBodyController_u_int_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_bhkCharRigidBodyController_u_int_bool

// @f4 0x141d74fc0
namespace ns_BSTScatterTableBase_KillTable_void_hknpBSWorld_hknpBSWorld_bool {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_void_hknpBSWorld_hknpBSWorld_bool(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_hknpBSWorld_hknpBSWorld_bool

// @f4 0x141d77000
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor

// @f4 0x141d771a0
namespace ns_hkMultiMap_ctor_bhkWorld {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls* hkMultiMap_ctor_bhkWorld(Cls* self)
{
    void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
    void* rax = reinterpret_cast<void*(__fastcall*)(void*, int)>(vtbl[1])(&hkContainerHeapAllocator_s_alloc, 0x80);
    self->unk0c = 0xF;
    self->data = rax;
    self->unk08 = 0;
    if (rax != nullptr) {
        int64_t rdx = 0;
        do {
            void* p = self->data;
            ++rdx;
            *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + rdx * 8 - 8) = -1;
        } while (rdx * 8 < 0x80);
        self->unk08 &= 0x80000000U;
    }
    return self;
}
}   // namespace ns_hkMultiMap_ctor_bhkWorld

// @f4 0x141d77310
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_ctor {
extern char BSTScatterTableKernel_deadbeef_374[4];

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct TLCArray {
    TLCArray() { BSTAlignedHeapArrayAllocatorBase_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray a0;
        TLCArray a1;
        TLCArray a2;
        TLCArray a3;
        TLCArray a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(BSTScatterTableKernel_deadbeef_374), unka0(0)
{
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_ctor

// @f4 0x141d773b0
namespace ns_bhkCharProxyManager_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t BSTScatterTableKernel_deadbeef_372[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(BSTScatterTableKernel_deadbeef_372)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bhkCharProxyManager();
    virtual ~bhkCharProxyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d773b0
bhkCharProxyManager::bhkCharProxyManager() {}
}   // namespace ns_bhkCharProxyManager_ctor

// @f4 0x141d77420
namespace ns_bhkCharRigidBodyManager_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t BSTScatterTableKernel_deadbeef_373[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(BSTScatterTableKernel_deadbeef_373)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    bhkCharRigidBodyManager();
    virtual ~bhkCharRigidBodyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d77420
bhkCharRigidBodyManager::bhkCharRigidBodyManager() {}
}   // namespace ns_bhkCharRigidBodyManager_ctor

// @f4 0x141d77490
namespace ns_bhkTaskSchedule_ctor {
// src: PC_PDB_2019 (BSTAtomicValue)
template <typename T>
struct BSTAtomicValue {
    T operator=(T aValue) { Value = aValue; return Value; }
    T Value;
};

struct hkTask;

// src: PDB 1.10.155
struct hkTaskGraph {
    struct TaskInfo {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskId {
        unsigned short m_value;
    };

    struct Dependency {
        TaskId m_parentId;
        TaskId m_childId;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace {
// src: PC_PDB_2019 (bhkTaskSchedule; names from the 1.10.155 symbols)
struct bhkTaskSchedule {
    struct TaskDesc {
        hkTask* pTask;
        BSTAtomicValue<int volatile> RemainingRuns;
        BSTAtomicValue<long volatile> RemainingParents;
        unsigned int TotalRuns;
        unsigned short ChildLink;
    };

    struct TaskArrayPtr {
        TaskDesc* p;
        TaskArrayPtr(TaskDesc* aP) : p(aP) {}
        TaskDesc& operator[](unsigned int idx) { return p[idx]; }
        operator TaskDesc*() const { return p; }
    };

    struct ChildLink {
        unsigned short Task;
        unsigned short Next;
    };

    MemoryManager::AutoScrapBuffer MemoryRoot;
    TaskArrayPtr pTaskA;
    ChildLink* pLinksA;
    const unsigned int TotalTasks;
    BSTAtomicValue<unsigned int volatile> RemainingTasks;
    unsigned int TotalRuns;
    unsigned int ThreadCount;
    unsigned int InitialRunnable;

    bhkTaskSchedule(hkTaskGraph& arGraph);
};

// src: PC_PDB_2019 0x141d77490
bhkTaskSchedule::bhkTaskSchedule(hkTaskGraph& arGraph)
    : MemoryRoot(sizeof(TaskDesc) * arGraph.m_tasks.getSize() + sizeof(ChildLink) * arGraph.m_dependencies.getSize(), 8),
      pTaskA(static_cast<TaskDesc*>(MemoryRoot.pPtr)),
      pLinksA(reinterpret_cast<ChildLink*>(pTaskA + arGraph.m_tasks.getSize())),
      TotalTasks(arGraph.m_tasks.getSize())
{
    RemainingTasks = arGraph.m_tasks.getSize();
    TotalRuns = 0;
    ThreadCount = 0;
    InitialRunnable = 0;
    for (unsigned int i = 0; i < TotalTasks; ++i)
    {
        const int iruns = arGraph.m_tasks[i].m_multiplicity;
        pTaskA[i].pTask = arGraph.m_tasks[i].m_task;
        pTaskA[i].RemainingRuns = iruns;
        pTaskA[i].RemainingParents = 0;
        pTaskA[i].TotalRuns = iruns;
        pTaskA[i].ChildLink = 0xffff;
        TotalRuns += iruns;
    }
    InitialRunnable = TotalRuns;
    const unsigned int iDependencies = arGraph.m_dependencies.getSize();
    unsigned short usLink = 0;
    for (unsigned int i = 0; i < iDependencies; ++i)
    {
        const hkTaskGraph::Dependency& rdep = arGraph.m_dependencies[i];
        const unsigned short usThis = usLink++;
        ChildLink& rlink = pLinksA[usThis];
        TaskDesc& rparent = pTaskA[rdep.m_parentId.m_value];
        rlink.Task = rdep.m_childId.m_value;
        rlink.Next = rparent.ChildLink;
        rparent.ChildLink = usThis;
        if (_InterlockedIncrement(&pTaskA[rdep.m_childId.m_value].RemainingParents.Value) == 1)
            InitialRunnable -= pTaskA[rdep.m_childId.m_value].TotalRuns;
    }
}
}
}   // namespace ns_bhkTaskSchedule_ctor

// @f4 0x141d77630
namespace ns_hclBSWorld_ctor {
struct hkBool
{
    char b;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class hclWorld
{
public:
    struct Options
    {
        hkBool m_onTheFlyNotifications;
    };

    hclWorld(const Options& options) throw();
    virtual ~hclWorld();

    char pad08[0x98];
};

class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const Options& options) throw();
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;      // 0xa0
};

// src: PC_PDB_2019 0x141d77630
hclBSWorld::hclBSWorld(const Options& options) throw()
    : hclWorld(options)
{
}
}   // namespace ns_hclBSWorld_ctor

// @f4 0x141d77780
namespace ns_hknpBSWorld_ctor {
extern uint32_t BSTScatterTableKernel_deadbeef_141;

// src: PC_PDB_2019 0x1414ba770
struct hknpWorldCinfo;

// src: PC_PDB_2019 0x1414ba770
class hknpWorld {
public:
    hknpWorld(const hknpWorldCinfo& arInfo);  // src: PC_PDB_2019 0x1414ba770
    virtual void unk00();
    char unk008[0x6D0 - 0x8];
};

// BSReadWriteLock has the same two members as BSSpinLock: a thread id and a volatile count.
BSSpinLock* BSReadWriteLock_ctor(BSSpinLock*);
void hkMultiMap_ctor_bhkWorld(void*);

struct WorldLock_141d77780 {
    WorldLock_141d77780() { *BSReadWriteLock_ctor(&lock); }
    BSSpinLock lock;
};

struct BodySet {
    BodySet() {
        *reinterpret_cast<uint64_t*>(&capacity) = 0;
        good = 0;
        entries = 0;
        sentinel = &BSTScatterTableKernel_deadbeef_141;
    }
    uint32_t unk00[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const void* sentinel;
    uint64_t allocator;
    void* entries;
};

// src: RTTI hknpBSWorld
class hknpBSWorld : public hknpWorld {
public:
    hknpBSWorld(const hknpWorldCinfo& arInfo);

    void* m_userData;
    WorldLock_141d77780 WorldLock;
    BodySet ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    char ConstrainedBodyFromBody[0x10];
};

// src: PC_PDB_2019 0x141d77780
hknpBSWorld::hknpBSWorld(const hknpWorldCinfo& arInfo) : hknpWorld(arInfo) {
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    *(&ActivateBodyPostCollideLock);
    hkMultiMap_ctor_bhkWorld(ConstrainedBodyFromBody);
    m_userData = 0;
}
}   // namespace ns_hknpBSWorld_ctor

// @f4 0x141d77900
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor {
struct BhkCharProxyController;  // bhkCharProxyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharProxyControllerPtrArray::BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor

// @f4 0x141d77940
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharRigidBodyControllerPtrArray::BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor

// @f4 0x141d77980
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor {
struct BhkIWorldStepListener;  // bhkIWorldStepListener
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkIWorldStepListenerPtrArray::BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor

// @f4 0x141d779c0
namespace ns_BSTArray_dtor_bhkWorld {
void BSTArray_Clear_bhkWorld(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_bhkWorld(void* apArg1)
{
    BSTArray_Clear_bhkWorld(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_bhkWorld

// @f4 0x141d779f0
namespace ns_BSTArray_dtor_bhkWorld_2 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_2(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_2

// @f4 0x141d77a30
namespace ns_BSTArray_dtor_bhkWorld_3 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_3(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_3

// @f4 0x141d77a70
namespace ns_BSTArray_dtor_bhkWorld_4 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_4(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_4

// @f4 0x141d77ab0
namespace ns_BSTArray_dtor_bhkWorld_5 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_5(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_5

// @f4 0x141d77af0
namespace ns_BSTArray_dtor_bhkWorld_6 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_6(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_6

// @f4 0x141d77b30
namespace ns_BSTArray_dtor_bhkWorld_7 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_7(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_7

// @f4 0x141d77b70
namespace ns_BSTArray_dtor_bhkWorld_8 {
void BSTArray_Clear_bhkWorld_8(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_bhkWorld_8(void* apArg1)
{
    BSTArray_Clear_bhkWorld_8(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_8

// @f4 0x141d77ba0
namespace ns_BSTArray_dtor_bhkWorld_9 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_9(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_9

// @f4 0x141d77be0
namespace ns_BSTArray_dtor_bhkWorld_10 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_10(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_10

// @f4 0x141d77c20
namespace ns_BSTArray_dtor_bhkWorld_11 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_11(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_11

// @f4 0x141d77c60
namespace ns_BSTArray_dtor_bhkWorld_12 {
struct ArrayElement60 { uint8_t bytes[0x60]; };
struct ArrayHeader { ArrayElement60* data; uint32_t capacity; uint32_t pad0; uint32_t size; uint32_t pad1; };
void BSTArrayBase_dtor(void* lock);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* lock);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(ArrayElement60* element);
// src: reasoned name
void BSTArray_dtor_bhkWorld_12(ArrayHeader* array) {
    if (array->data != 0) {
        if (array->size != 0) {
            size_t count = array->size;
            ArrayElement60* element = array->data;
            do { bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(element); ++element; --count; } while (count != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_12

// @f4 0x141d77cd0
namespace ns_BSTArray_dtor_bhkWorld_13 {
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);

void BSTArray_dtor_bhkWorld_13(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_dtor_bhkWorld_13

// @f4 0x141d77d40
namespace ns_BSTArray_dtor_bhkWorld_14 {
extern void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_bhkWorld_14(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(data);
                data += 0xa8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_14

// @f4 0x141d77db0
namespace ns_BSTArray_dtor_bhkWorld_15 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkWorld_15(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_15

// @f4 0x141d77df0
namespace ns_BSTArray_dtor_bhkWorld_16 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_bhkWorld_5(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_bhkWorld_16(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_bhkWorld_5(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_16

// @f4 0x141d77e30
namespace ns_BSTArray_dtor_bhkWorld_17 {
void BSTArray_Clear_bhkWorld_16(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_bhkWorld_17(void* apArg1)
{
    BSTArray_Clear_bhkWorld_16(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_bhkWorld_17

// @f4 0x141d77fe0
namespace ns_BSTScatterTableBase_dtor_bhkWorld {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController_u_int(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_bhkWorld(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController_u_int(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkWorld
