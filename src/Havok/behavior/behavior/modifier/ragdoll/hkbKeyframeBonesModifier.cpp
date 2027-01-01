// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ee8e70  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:60
namespace ns_hkbKeyframeBonesModifier_collectBindables {
struct hkbBindableCollector;
struct hkbKeyframeBonesModifier;
struct hkbBoneIndexArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbKeyframeBonesModifier
{
    uint8_t pad0[0x68];
    hkbBoneIndexArray* m_keyframedBonesList; // +0x68
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbKeyframeBonesModifier_collectBindables(hkbKeyframeBonesModifier* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_keyframedBonesList != 0)
    {
        apArg1->m_keyframedBonesList->collectBindables(&collector);
    }
}
}   // namespace ns_hkbKeyframeBonesModifier_collectBindables

// @f4 0x141ee8eb0  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:72
namespace ns_hkbKeyframeBonesModifier_activate {
struct KeyframeInfo
{
    uint8_t unk00[0x22];
    uint8_t m_isValid;
    uint8_t unk23[0x30 - 0x23];
};

struct hkbKeyframeBonesModifier
{
    uint8_t unk00[0x58];
    KeyframeInfo* m_keyframeInfo_m_data;
    int m_keyframeInfo_m_size;
};

void hkbKeyframeBonesModifier_activate(hkbKeyframeBonesModifier* owner)
{
    for (int i = 0; i < owner->m_keyframeInfo_m_size; ++i)
        owner->m_keyframeInfo_m_data[i].m_isValid = 0;
}
}   // namespace ns_hkbKeyframeBonesModifier_activate

// @f4 0x141ee93a0  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:143
namespace ns_hkbKeyframeBonesModifier_cloneNode {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbKeyframeBonesModifier_ctor(uint64_t, uint64_t);

void hkbKeyframeBonesModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = (uint64_t)(*(hkMemoryAllocator **)(value1 + 0x58))->blockAlloc(0x70);
  if (value1 == 0) {
    return;
  }
  hkbKeyframeBonesModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbKeyframeBonesModifier_cloneNode

// @f4 0x141ee93f0  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:168
void hkbRagdollModifierUtils_keyframeBonesModifierModify(void*, void*, void*);

void hkbKeyframeBonesModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbRagdollModifierUtils_keyframeBonesModifierModify(apArg1, apArg3, apArg3);
}

// @f4 0x141ee9400  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:148
namespace ns_hkbKeyframeBonesModifier_setKeyframedBone {
// src: PC_PDB_2019 0x141ee9400
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(char* alloc, void* arr, int elem);

class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void* blockAlloc(int bytes);
};
struct hkMemRouter { char pad[0x58]; hkMemoryAllocator* heap; };

struct hkArray_short { void* m_data; int m_size; unsigned int m_capacityAndFlags; hkArray_short() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {} };
class hkRefBase {
public:
    virtual ~hkRefBase();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    unsigned int refDword;
    int pad0;
    void* a;
    hkArray_short arrA;
    short e;
    hkRefBase() : refDword(0xffff0001), a(0), e(0) {}
};
class hkbBoneIndexArray : public hkRefBase {
public:
    hkbBoneIndexArray();
    virtual ~hkbBoneIndexArray();
    hkArray_short m_boneIndices;
};
hkbBoneIndexArray::hkbBoneIndexArray() {}

class hkbKeyframeBonesModifier {
public:
    char pad[0x68];
    hkbBoneIndexArray* m_keyframedBonesList;
    void setKeyframedBone(int boneIndex);
};

void hkbKeyframeBonesModifier::setKeyframedBone(int boneIndex)
{
    if (!m_keyframedBonesList) {
        hkMemRouter* r = (hkMemRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = r->heap->blockAlloc(0x40);
        hkbBoneIndexArray* arr = mem ? new (mem) hkbBoneIndexArray() : (hkbBoneIndexArray*)mem;
        hkbBoneIndexArray* old = m_keyframedBonesList;
        if (old && old != arr && (short)(old->refDword >> 16)) {
            long cur, nxt;
            do {
                cur = old->refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&old->refDword, nxt, cur) != cur);
            if ((short)nxt == 0) old->deleteThisReferencedObject();
        }
        m_keyframedBonesList = arr;
    }
    hkbBoneIndexArray* l = m_keyframedBonesList;
    if (l->m_boneIndices.m_size == (int)(l->m_boneIndices.m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &l->m_boneIndices, 2);
    ((short*)l->m_boneIndices.m_data)[l->m_boneIndices.m_size] = (short)boneIndex;
    ++l->m_boneIndices.m_size;
}
}   // namespace ns_hkbKeyframeBonesModifier_setKeyframedBone

// @f4 0x141ee9520  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.cpp:43
namespace ns_hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141ee9520
// src: RTTI (hkbKeyframeBonesModifier constructor)

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

extern "C" {
    void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
    extern const void* const hkbKeyframeBonesModifier_vftable[];
}

struct hkbKeyframeBonesModifier
{
    const void* vtable;
    char unk08[0x28];
    uint64_t m_userData;
    char unk38[0x0b];
    uint8_t m_type;
};

hkbKeyframeBonesModifier* hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(hkbKeyframeBonesModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag);
    self->vtable = hkbKeyframeBonesModifier_vftable;
    if (flag.m_finishing != 0)
        self->m_type = HKB_NODE_TYPE_KEYFRAME_BONES_MODIFIER;
    self->m_userData |= 1;
    return self;
}
}   // namespace ns_hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee9690  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9690)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbKeyframeBonesModifier

// @f4 0x141ee9700  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.h:28
namespace ns_hkbKeyframeBonesModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbKeyframeBonesModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbKeyframeBonesModifier_operator_new

// @f4 0x141ee9730  Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbKeyframeBonesModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ee9780  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbKeyframeBonesModifier {
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};
class hkQuaternionf
{
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};
class hkbKeyframeBonesModifier
{
public:
    struct KeyframeInfo
    {
        hkVector4f m_keyframedPosition;
        hkQuaternionf m_keyframedRotation;
        short m_boneIndex;
        hkBool m_isValid;
    };
};
}   // namespace ns_hkArray_operator_assign_hkbKeyframeBonesModifier
template hkArray<ns_hkArray_operator_assign_hkbKeyframeBonesModifier::hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>& hkArray<ns_hkArray_operator_assign_hkbKeyframeBonesModifier::hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::operator=(const hkArray<ns_hkArray_operator_assign_hkbKeyframeBonesModifier::hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>&);

// @f4 0x141ee98f0
namespace ns_hkbKeyframeBonesModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbKeyframeBonesModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbKeyframeBonesModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbKeyframeBonesModifier_scalar_deleting_dtor

// @f4 0x141ee9950  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141ee9950

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->bufFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_clearAndDeallocate

// @f4 0x141ee99a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_reserve {
struct KeyframeInfo {
    uint8_t unk00[48];
};
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_reserve
template hkResult hkArrayBase<ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_reserve::KeyframeInfo>::_reserve(hkMemoryAllocator&, int);

// @f4 0x141ee9a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9a00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbKeyframeBonesModifier

// @f4 0x141ee9aa0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray {
class hkbKeyframeBonesModifier {
public:
    struct __declspec(align(16)) KeyframeInfo {
        hkVector4f m_keyframedPosition;
        hkVector4f m_keyframedRotation;
        int16_t m_boneIndex;
        uint8_t m_isValid;
    };
};
}   // namespace ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray
template hkArrayBase<ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray::hkbKeyframeBonesModifier::KeyframeInfo>& hkArrayBase<ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray::hkbKeyframeBonesModifier::KeyframeInfo>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<ns_hkArrayBase_hkbKeyframeBonesModifier_KeyframeInfo_copyFromArray::hkbKeyframeBonesModifier::KeyframeInfo>&, hkTrait::TraitBool<0>);
