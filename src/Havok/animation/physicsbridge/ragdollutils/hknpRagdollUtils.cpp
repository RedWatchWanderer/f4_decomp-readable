// Functions of Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1419c3420
namespace ns_hknpRagdollUtils_matchBoneToBody {
// src: PC_PDB_2019 0x1419c3420
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    __forceinline const char* cString() const {
        return (const char*)((unsigned long long)m_stringAndFlag & ~1ULL);
    }
};

struct hkaBone {
    hkStringPtr m_name;
    bool m_lockTranslation;
};

class hkaSkeleton {
public:
    unsigned char m_f00[0x28];
    hkaBone* m_bones;
    int m_numBones;
};

struct hknpBodyCinfo {
    unsigned char m_f00[0x20];
    hkStringPtr m_name;
    unsigned char m_f28[0x38];
};

class hknpPhysicsSystemData {
public:
    unsigned char m_f00[0x40];
    hknpBodyCinfo* m_bodies;
    int m_numBodies;
};

namespace hknpRagdollUtils {
    hkResult matchBoneToBody(const hkaSkeleton* skeleton, const hknpPhysicsSystemData* systemData,
                             hkArray<int, hkContainerHeapAllocator>& boneToBodyOut) {
        int numBones = skeleton->m_numBones;
        int cap = boneToBodyOut.m_capacityAndFlags & 0x3fffffff;
        if (cap < numBones) {
            int cap2 = cap * 2;
            int newCap = (numBones < cap2) ? cap2 : numBones;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, &boneToBodyOut, newCap, 4);
        }
        int oldSize = boneToBodyOut.m_size;
        int diff = numBones - oldSize;
        int* dst = boneToBodyOut.m_data + oldSize;
        for (int k = 0; k < diff; ++k) {
            dst[k] = -1;
        }
        boneToBodyOut.m_size = numBones;

        for (int i = 0; i < skeleton->m_numBones; ++i) {
            for (int j = 0; j < systemData->m_numBodies; ++j) {
                const char* bodyName = systemData->m_bodies[j].m_name.cString();
                const char* boneName = skeleton->m_bones[i].m_name.cString();
                int cmp;
                if (boneName) {
                    if (bodyName) {
                        cmp = hkString::strCmp(boneName, bodyName);
                    } else {
                        cmp = 1;
                    }
                } else {
                    cmp = bodyName ? -1 : 0;
                }
                if (cmp == 0) {
                    boneToBodyOut.m_data[i] = j;
                    break;
                }
            }
        }
        hkResult res;
        res.m_enum = (boneToBodyOut.m_size <= 0) ? 1 : 0;
        return res;
    }
}
}   // namespace ns_hknpRagdollUtils_matchBoneToBody

// @f4 0x1419c3570
namespace ns_hknpRagdollUtils_getNumMatchingBodies {
extern unsigned char str_RagdollUtils_hknpRagdollUtils_cpp[];
extern unsigned char str_Some_bodies_have_duplicated_names[];
int hkString_strCmp(__int64, __int64);
void hkError_messageWarning(int, __int64, __int64, int);
void hkErrStream_ctor(__int64, __int64, int);
void hkErrStream_dtor(__int64);
__int64 hkOstream_operator_shl_char_2(__int64, __int64);
void hkOstream_operator_shl_hkStringPtr(__int64, __int64);

int hknpRagdollUtils_getNumMatchingBodies(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 unused1[3];
        __int64 second;
        __int64 unused2[63];
    } locals;
    unsigned int result;
    unsigned int index;
    __int64 ptr;
    int value;
    __int64 cursor;
    unsigned int index2;
    unsigned char flag;
    __int64 index3;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned int value7;
    __int64 value8;
    result = 0;
    index = 0;
    ptr = obj2;
    value = result;
    if (*(int*)((char*)obj + 0x30) > (int)result) {
        cursor = 0;
        do {
            index2 = 0;
            flag = 0;
            if (*(int*)((char*)ptr + 0x48) > (int)index2) {
                index3 = 0;
                do {
                    ptr2 = *(__int64*)((char*)ptr + 0x40);
                    value2 = *(__int64*)((char*)obj + 0x28);
                    value3 = *(__int64*)((char*)ptr2 + index3 + 32);
                    value4 = *(__int64*)((char*)cursor + value2);
                    value5 = value3 & -2;
                    value6 = value4 & -2;
                    if (value6 != 0) {
                        if (value5 == 0) goto done;
                        value7 = hkString_strCmp(value6, value5);
                    } else {
                        value7 = value5 != 0 ? -1 : 0;
                    }
                    if (value7 == 0) {
                        if (flag != 0) {
                            hkErrStream_ctor((__int64)&locals, (__int64)&locals.second, 512);
                            value8 = (int)index2;
                            hkOstream_operator_shl_hkStringPtr(hkOstream_operator_shl_char_2((__int64)&locals, (__int64)str_Some_bodies_have_duplicated_names), ((value8 + (value8 << 1)) << 5) + *(__int64*)((char*)ptr + 0x40) + 32);
                            hkError_messageWarning((unsigned int)-1413834582, (__int64)&locals.second, (__int64)str_RagdollUtils_hknpRagdollUtils_cpp, 269);
                            hkErrStream_dtor((__int64)&locals);
                            goto done;
                        }
                        flag = 1;
                        ++index;
                    }
                    done:
                    ++index2;
                    index3 += 96;
                } while ((int)index2 < *(int*)((char*)ptr + 0x48));
                result = value;
            }
            ++result;
            cursor += 16;
            value = result;
        } while ((int)result < *(int*)((char*)obj + 0x30));
        result = index;
    }
    return result;
}
}   // namespace ns_hknpRagdollUtils_getNumMatchingBodies

// @f4 0x1419c36e0
namespace ns_hknpRagdollUtils_optimizeInertias {
struct Context {
    void* handle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
};

void hknpRagdollUtils_ConstraintTree_ctor(Context* context, void* obj);
void hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(Result* result, void* obj, void* handle, __m128* vec);
void hknpRagdollUtils_ConstraintTree_dtor(Context* context);

void hknpRagdollUtils_optimizeInertias(void* obj, float value)
{
    __m128 loaded;
    __m128 vec;
    Result result;
    Context context;

    hknpRagdollUtils_ConstraintTree_ctor(&context, obj);
    loaded = _mm_load_ss(&value);
    vec = _mm_shuffle_ps(loaded, loaded, 0);
    hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(&result, obj, context.handle, &vec);
    hknpRagdollUtils_ConstraintTree_dtor(&context);
}
}   // namespace ns_hknpRagdollUtils_optimizeInertias

// @f4 0x1419c3740
namespace ns_hknpRagdollUtils_setCollisionLayer {
// src: Havok SDK (hknpBodyId: a 32-bit handle, 0x7fffffff = invalid)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int i) : m_serialAndIndex(i) {}

    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    unsigned int m_serialAndIndex;
};

template <class T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char unk00[0x28];
    hkArray<void*> m_bones;  // 28 (only the size is read)
};

// src: PC_PDB_2019 (class hknpPhysicsSystem)
class hknpPhysicsSystem
{
public:
    void disableCollisionsBetweenConstraintBodies(int systemGroup);

    char unk00[0x20];
    hkArray<hknpBodyId> m_bodyIds;  // 20
    char unk30[0x40 - 0x30];
};

// src: PC_PDB_2019 (class hknpRagdoll, 88 bytes)
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hknpBodyId getBodyOfBone(int boneIndex) const
    {
        int bodyIndex = m_boneToBodyMap[boneIndex];
        return (bodyIndex != -1) ? m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    }

    const hkaSkeleton* m_skeleton;  // 40
    hkArray<int> m_boneToBodyMap;   // 48
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES = 1,
    };

    void setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, RebuildCachesMode cacheBehavior);
};

class hknpGroupCollisionFilter
{
public:
    int getNewSystemGroup() { return ++m_nextFreeSystemGroup; }

    char unk00[0x20];
    int m_nextFreeSystemGroup;  // 20
};

namespace hknpRagdollUtils
{
    void setCollisionLayer(hknpRagdoll* ragdoll, hknpWorld* world, unsigned int layer, hknpGroupCollisionFilter* collisionFilter);
}

// src: PC_PDB_2019 0x1419c3740
void hknpRagdollUtils::setCollisionLayer(hknpRagdoll* ragdoll, hknpWorld* world, unsigned int layer, hknpGroupCollisionFilter* collisionFilter)
{
    for (int b = 0; b < ragdoll->m_skeleton->m_bones.getSize(); b++) {
        hknpBodyId bodyId = ragdoll->getBodyOfBone(b);
        if (bodyId.isValid()) {
            world->setBodyCollisionFilterInfo(bodyId, layer, hknpWorld::REBUILD_COLLISION_CACHES);
        }
    }
    ragdoll->disableCollisionsBetweenConstraintBodies(collisionFilter->getNewSystemGroup());
}
}   // namespace ns_hknpRagdollUtils_setCollisionLayer

// @f4 0x1419c37f0
namespace ns_hknpRagdollUtils_ConstraintTree_ctor {
struct HkArray;
struct Allocator;
struct Source;

// src: Havok hkResult note
struct Result {
    int32_t code;
};

void hkArrayUtil_reserve(Result* result, Allocator* allocator, HkArray* array, int32_t capacity,
                   int32_t elementSize);
void* hknpRagdollUtils_ConstraintTree_createConstraintTree(Source* source, HkArray* array);

// src: reasoned name
extern Allocator hkContainerHeapAllocator_s_alloc;

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Source {
    char unknown000[0x48];
    int32_t count;
};

// src: reasoned name
struct Collector {
    void* result;
    HkArray items;

    Collector(Source* source);
};

Collector::Collector(Source* source)
{
    int32_t count = source->count;
    int32_t capacity = 0;
    if (capacity < count) {
        int32_t doubled = capacity * 2;
        Result reserved;
        hkArrayUtil_reserve(&reserved, &hkContainerHeapAllocator_s_alloc, &items, count < doubled ? doubled : count, 8);
    }
    result = hknpRagdollUtils_ConstraintTree_createConstraintTree(source, &items);
}
}   // namespace ns_hknpRagdollUtils_ConstraintTree_ctor

// @f4 0x1419c3870
namespace ns_hknpRagdollUtils_ConstraintTree_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, unsigned int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
void hknpRagdollUtils_ConstraintTreeNode_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(uint32_t);

void hknpRagdollUtils_ConstraintTree_dtor(Object* __restrict apArg1)
{
    int i = 0;
    if ((&apArg1->m10)[0] > i)
    {
        uint64_t offset = 0;
        void* constraint;
        do
        {
            constraint = (((void**)apArg1->m8))[offset];
            if (constraint)
            {
                void* value;
                value = constraint;
                Object2* tls;
                hknpRagdollUtils_ConstraintTreeNode_dtor(value);
                tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
                (&tls->m58)[0]->vf2(value, 0x30);
            }
            i++;
            offset++;
        } while (i < (&apArg1->m10)[0]);
    }
    int count = apArg1->m14;
    (&apArg1->m10)[0] = 0;
    if (0 <= count)
    {
        auto t3 = (Object4*)hkContainerHeapAllocator_s_alloc;
        auto t2 = apArg1->m8;
        (t3)->vf4((t2), (0x3fffffff & count) * 8);
    }
    (&apArg1->m8)[0] = 0;
    (&apArg1->m14)[0] = 0x80000000;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTree_dtor

// @f4 0x1419c3ef0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive {
#define g_vectorfConstants g_vectorfConstants_2   // the map binds g_vectorfConstants 0x10 too high (kit note 2026-11-27)
// the 23-bit reciprocal loads hkMath::hkSse_floatTwo, which the map does not name: bind it by address
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// the game's Havok was built without hkVector4f's copy constructor (kit opt-in)
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};
// layout read off the listing (stride 0x60): the motion id at +0x0c, the body flags at +0x18
class hknpBodyCinfo {
public:
  const void *m_shape;            // 0x00
  hkUint32 m_reservedBodyId;      // 0x08
  hknpMotionId m_motionId;        // 0x0c
  hkUint8 m_qualityId;            // 0x10
  hkUint16 m_materialId;          // 0x12
  hkUint32 m_collisionFilterInfo; // 0x14
  hkUint32 m_flags;               // 0x18
  char m_pad1c[0x60 - 0x1c];
};
// layout read off the listing (stride 0x70): the local inverse inertia at +0x20
class hknpMotionCinfo {
public:
  char m_pad00[0x20];
  hkVector4f m_inverseInertiaLocal;   // 0x20
  char m_pad30[0x70 - 0x30];
};
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hkArray<char> m_materials;             // 0x10
  hkArray<char> m_motionProperties;      // 0x20
  hkArray<hknpMotionCinfo> m_motionCinfos; // 0x30
  hkArray<hknpBodyCinfo> m_bodyCinfos;   // 0x40
};

namespace hknpRagdollUtils {
namespace {
// layout read off the listing: the rigid body index at +0, the child nodes at +0x20
struct ConstraintTreeNode {
  int m_rigidBodyIndex;
  char m_pad04[0x20 - 0x04];
  hkArray<ConstraintTreeNode *> m_children;
};
}
}

// src: PC_PDB_2019 0x1419c3ef0 hknpRagdollUtils::`anonymous namespace'::optimizeInertiaOfConstraintTreeRecursive
// Named by address: the game's name carries the anonymous-namespace hash ?A0x18985531, which our unit cannot
// reproduce, so under the real name the recursive call stays unresolved. The call must stay a self-call
// (an extern declaration changes the saved registers), so the definition itself carries the address name.
hkSimdFloat32 hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(hknpPhysicsSystemData *system, hknpRagdollUtils::ConstraintTreeNode *node,
                            const hkSimdFloat32 &inertiaFactorHint) {
  const hknpBodyCinfo &body = system->m_bodyCinfos[node->m_rigidBodyIndex];
  const hknpMotionId motionId = body.m_motionId;
  if (!motionId.isValid() || (body.m_flags & 5)) {
    return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  }

  hkSimdFloat32 sumChildInertia; sumChildInertia.setZero();
  hkSimdFloat32 maxChildInertia; maxChildInertia.setZero();
  for (int i = 0; i < node->m_children.getSize(); i++) {
    hkSimdFloat32 childInertia = hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive(system, node->m_children[i], inertiaFactorHint);
    sumChildInertia = sumChildInertia + childInertia;
    maxChildInertia.setMax(childInertia, maxChildInertia);
  }

  hkVector4f inertia;
  inertia.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(system->m_motionCinfos[motionId.value()].m_inverseInertiaLocal);
  const hkSimdFloat32 maxInertia = inertia.horizontalMax<3>();
  if (sumChildInertia.isEqualZero()) {
    return maxInertia;
  }

  hkSimdFloat32 minInertia;
  minInertia.setMin(sumChildInertia, maxInertia * inertiaFactorHint);
  minInertia.setMax(minInertia, maxChildInertia);
  hkVector4f minInertia4;
  minInertia4.setAll(minInertia);
  inertia.setMax(inertia, minInertia4);
  system->m_motionCinfos[motionId.value()].m_inverseInertiaLocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(inertia);

  hkSimdFloat32 result;
  result.setMin(maxInertia * inertiaFactorHint, sumChildInertia + maxInertia);
  result.setMax(result, minInertia);
  return result;
}
}   // namespace ns_hknpRagdollUtils_optimizeInertiaOfConstraintTreeRecursive
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419c4080
namespace ns_hkArrayUtil_construct_hkaBone {
// src: PC_PDB_2019 0x1419c4080
void hkStringPtr_ctor(void*);

void hkArrayUtil_construct_hkaBone(char* p, int n)
{
    char* cur = p;
    __int64 i = n;
    if (i <= 0) return;
    do
    {
        if (cur) { hkStringPtr_ctor(cur); cur[8] = 0; }
        cur += 0x10;
        --i;
    } while (i);
}
}   // namespace ns_hkArrayUtil_construct_hkaBone

// @f4 0x1419c4190
namespace ns_hkAllocateChunk_hknpRagdollUtils_ConstraintTreeNode {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsObject
{
    virtual void unk00();
    virtual void unk08(int index);
};

struct TlsBlock
{
    uint8_t unk00[0x58];
    TlsObject* object;
};

void hkAllocateChunk_hknpRagdollUtils_ConstraintTreeNode(int index)
{
    TlsBlock* block = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    block->object->unk08(index * 8);
}
}   // namespace ns_hkAllocateChunk_hknpRagdollUtils_ConstraintTreeNode

// @f4 0x1419c41c0
namespace ns_hkDeallocateChunk_hknpRagdollUtils_ConstraintTreeNode {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsContext
{
    uint64_t unk00;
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
    void* unk58;
};

struct TlsObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t size);
};

void hkDeallocateChunk_hknpRagdollUtils_ConstraintTreeNode(void* arg, uint32_t index)
{
    TlsContext* ctx = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    TlsObject* obj = (TlsObject*)ctx->unk58;
    obj->unk10(arg, index * 8);
}
}   // namespace ns_hkDeallocateChunk_hknpRagdollUtils_ConstraintTreeNode

// @f4 0x1419c4240
namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor

// @f4 0x1419c4260
namespace ns_hknpRagdollUtils_ConstraintTreeNode_ctor {
// src: PC_PDB_2019 0x1419c4260

struct ConstraintTreeArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ConstraintTreeArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class ConstraintTreeNode
{
public:
    ConstraintTreeNode();

private:
    unsigned char m_unknown[8];
    ConstraintTreeArray m_children;
    unsigned char m_gap[8];
    ConstraintTreeArray m_parents;
};

ConstraintTreeNode::ConstraintTreeNode()
{
}
}   // namespace ns_hknpRagdollUtils_ConstraintTreeNode_ctor

// @f4 0x1419c4290
namespace ns_hkaBone_ctor_hknpRagdollUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkaBone_ctor_hknpRagdollUtils(Object* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkaBone_ctor_hknpRagdollUtils

// @f4 0x1419c4350
namespace ns_hkArray_dtor_hknpRagdollUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c4350)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpRagdollUtils

// @f4 0x1419c43c0
namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* data, uint32_t size) = 0;
};

struct ThreadData {
    uint64_t unk00;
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
    Object* allocator;
};

struct ResourceArray {
    void* data;
    uint32_t count;
};

void hkQueue_hknpRagdollUtils_ConstraintTreeNode_dtor(ResourceArray* self)
{
    uint32_t count = self->count;
    if (count == 0)
        return;

    void* data = self->data;
    ThreadData* tls = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tls->allocator->unk10(data, count * 8);
}
}   // namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_dtor

// @f4 0x1419c4410
namespace ns_hknpRagdollUtils_ConstraintTreeNode_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    uint8_t pad18[0x8];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hknpRagdollUtils_ConstraintTreeNode_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTreeNode_dtor

// @f4 0x1419c44a0
namespace ns_hknpRagdollUtils_ConstraintTreeNode_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpRagdollUtils_ConstraintTreeNode_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTreeNode_operator_new

// @f4 0x1419c44d0
namespace ns_hknpRagdollUtils_ConstraintTreeNode_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpRagdollUtils_ConstraintTreeNode_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hknpRagdollUtils_ConstraintTreeNode_operator_delete

// @f4 0x1419c4530
namespace ns_hknpRagdollUtils_ConstraintTreeNode_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollUtils_ConstraintTreeNode_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpRagdollUtils_ConstraintTreeNode_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTreeNode_scalar_deleting_dtor

// @f4 0x1419c4580
namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_clearAndDeallocate

// @f4 0x1419c45e0
namespace ns_hkArrayBase_short_expandOne {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};


// src: PC_PDB_2019 0x1419c45e0
template <>
short& hkArrayBase<short>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(short));
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_short_expandOne

// @f4 0x1419c4630
namespace ns_hkArrayBase_hkQsTransformf_expandOne {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_hkQsTransformf_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_expandOne

// @f4 0x1419c4680
namespace ns_hkArrayBase_hkaBone_expandOne {
struct ElementArray;
struct Element;

struct Object
{
    uint64_t unk00;
    uint8_t unk08;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,ElementArray*,uint32_t);
void hkStringPtr_ctor(Element*);

Object* hkArrayBase_hkaBone_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (ElementArray*)array, 0x10);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        hkStringPtr_ctor((Element*)entry);
        entry->unk08 = 0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkaBone_expandOne

// @f4 0x1419c46f0
namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_pushBack {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: shape of hkArrayBase<T*>::_pushBack (element type unknown)
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<void*>::_pushBack(hkMemoryAllocator& alloc, void* const& e);
}   // namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_pushBack

// @f4 0x1419c4740
namespace ns_hkArrayBase_hknpConstraintCinfo_pushBack {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};
class hkpConstraintData : public hkReferencedObject {};
struct hknpBodyId { hknpBodyId(const hknpBodyId& o) : m_serialAndIndex(o.m_serialAndIndex) {} uint32_t m_serialAndIndex; };
template <class E, class S> class hkFlags { public: hkFlags(const hkFlags& o) : m_storage(o.m_storage) {} S m_storage; };
namespace hknpConstraint { enum FlagsEnum { NO_FLAGS = 0 }; }
class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;                  // 00
    hknpBodyId m_bodyA;                                            // 08
    hknpBodyId m_bodyB;                                            // 0c
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;     // 10
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c4740
template <>
void hkArrayBase<hknpConstraintCinfo>::_pushBack(hkMemoryAllocator& alloc, const hknpConstraintCinfo& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpConstraintCinfo));
    new (m_data + m_size) hknpConstraintCinfo(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_pushBack

// @f4 0x1419c47e0
namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpRagdollUtils_ConstraintTreeNode_reserve

// @f4 0x1419c4840
namespace ns_hkArray_clearAndDeallocate_hknpRagdollUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c4840)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpRagdollUtils

// @f4 0x1419c48d0
namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_enqueue {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
};

struct Object2
{
    void* m0;
};

void hkQueue_hknpRagdollUtils_ConstraintTreeNode_setCapacity(Object*, int);

void hkQueue_hknpRagdollUtils_ConstraintTreeNode_enqueue(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m14 >= apArg1->m8)
    {
        if (apArg1->m8 == 0)
        {
            hkQueue_hknpRagdollUtils_ConstraintTreeNode_setCapacity(apArg1, 8);
        }
        else
        {
            hkQueue_hknpRagdollUtils_ConstraintTreeNode_setCapacity(apArg1, apArg1->m8 + apArg1->m8);
        }
    }
    if (apArg1->m10 == apArg1->m8)
    {
        apArg1->m10 = 0;
    }
    ((void**)apArg1->m0)[(__int64)apArg1->m10] = apArg2->m0;
    ++apArg1->m10;
    ++apArg1->m14;
}
}   // namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_enqueue

// @f4 0x1419c4930
namespace ns_hkArray_short_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c4930
template <>
short& hkArray<short, hkContainerHeapAllocator>::expandOne() {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(short));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_expandOne

// @f4 0x1419c4980
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_expandOne {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_hkQsTransformf_hkContainerHeapAllocator_expandOne(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_expandOne

// @f4 0x1419c4ae0
namespace ns_hkArray_pushBack_hknpRagdollUtils {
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
}   // namespace ns_hkArray_pushBack_hknpRagdollUtils

// @f4 0x1419c4b40
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_pushBack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};


extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* value6 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        if (apArg2->m0 != 0)
        {
            void* value4 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24;
            HkAddReference(apArg2->m0);
            value6 = (Object3*)value4;
        }
        value6->m0 = apArg2->m0;
        value6->m8 = apArg2->m8;
        value6->mc = apArg2->mc;
        value6->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_pushBack

// @f4 0x1419c4be0
namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_releaseMemory {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class LocalHkMemoryRouter
{
public:
    static LocalHkMemoryRouter& getInstance() { return *(LocalHkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkQueue
{
public:
    void hkQueue_hknpRagdollUtils_ConstraintTreeNode_releaseMemory();

    void** m_elem;      // 0x00
    int m_head;         // 0x08
    int m_capacity;     // 0x0c
};

void hkQueue::hkQueue_hknpRagdollUtils_ConstraintTreeNode_releaseMemory()
{
    int n = m_head;
    if (n)
    {
        void** p = m_elem;
        LocalHkMemoryRouter::getInstance().heap().blockFree(p, n * (int)sizeof(void*));
    }
}
}   // namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_releaseMemory

// @f4 0x1419c4c30
namespace ns_hkArray_reserve_hknpRagdollUtils {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1419c4c30
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_hknpRagdollUtils

// @f4 0x1419c4c90
namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_setCapacity {
// src: PC_PDB_2019 0x1419c4c90

extern "C" {
extern unsigned long hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void hkString_memCpy(void* dst, void* src, int byteCount);
}

struct HavokAllocator {
    virtual void reserved() = 0;
    virtual void* allocate(int byteCount) = 0;
    virtual void deallocate(void* block, int byteCount) = 0;
};

struct HavokThreadContext {
    unsigned char reserved[0x58];
    HavokAllocator* heap;
};

struct ConstraintTreeNode;

struct hkQueue {
    const ConstraintTreeNode** storage;
    int capacity;
    int head;
    int tail;
    int count;

    void setCapacity(int n);
};

void hkQueue::setCapacity(int n)
{
    int newCapacity = n;
    if (capacity >= n)
        return;

    const int doubled = capacity * 2;
    if (doubled >= n)
        newCapacity = doubled;

    HavokThreadContext* context = static_cast<HavokThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* newStorage = context->heap->allocate(newCapacity * sizeof(ConstraintTreeNode*));

    if (newStorage)
    {
        if (storage)
        {
            if (count)
            {
                const int tailCount = tail;
                if (tailCount <= head)
                {
                    const int frontCount = capacity - head;
                    hkString_memCpy(newStorage, storage + head, frontCount * sizeof(ConstraintTreeNode*));
                    hkString_memCpy(static_cast<const ConstraintTreeNode**>(newStorage) + frontCount, storage, tailCount * sizeof(ConstraintTreeNode*));
                }
                else
                {
                    hkString_memCpy(newStorage, storage + head, count * sizeof(ConstraintTreeNode*));
                }
            }
            head = 0;
            tail = count;
        }
    }

    const int oldCapacity = capacity;
    if (oldCapacity != 0)
    {
        void* oldStorage = storage;
        HavokThreadContext* contextForFree = static_cast<HavokThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        contextForFree->heap->deallocate(oldStorage, oldCapacity * sizeof(ConstraintTreeNode*));
    }

    storage = static_cast<const ConstraintTreeNode**>(newStorage);
    capacity = newCapacity;
}
}   // namespace ns_hkQueue_hknpRagdollUtils_ConstraintTreeNode_setCapacity
