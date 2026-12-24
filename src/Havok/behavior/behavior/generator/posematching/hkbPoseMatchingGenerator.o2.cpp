// Functions of Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x1419bd640
namespace ns_hkaPoseMatchingUtility_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaPoseMatchingUtility_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkaPoseMatchingUtility_operator_new

// @f4 0x1419bd670
namespace ns_hkbPoseMatchingGenerator_operator_new {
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

void hkbPoseMatchingGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbPoseMatchingGenerator_operator_new

// @f4 0x1419bd6a0
namespace ns_hkaPoseMatchingUtility_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaPoseMatchingUtility_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hkaPoseMatchingUtility_operator_delete

// @f4 0x1419bd6f0
namespace ns_hkaPoseMatchingUtility_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkaPoseMatchingUtility_scalar_deleting_dtor

// @f4 0x1419bd780
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbRagdollInterface_getPoseModelSpace {
// The SDK's constant tables have no names in the symbol map; bind them to their address placeholders.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// The table is declared inside namespace hkMath; give it C linkage so the placeholder name resolves.
namespace hkMath { extern "C" __declspec(align(16)) const int hkMath_hkSse_floatTwo[4]; }

class hkaSkeleton;
class hkbPhysicsInterface;

// src: Havok (class name)
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;                                                 // 20
    virtual hkbRagdollInterface* clone() const;                                     // 28
    virtual void scaleBy(float scale);                                              // 30
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;            // 38
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const;           // 40
    virtual void updateConstraints();                                               // 48
    virtual const hkaSkeleton* getSkeleton() const = 0;                             // 50
    virtual void setSkeleton(hkaSkeleton* skeleton);                                // 58
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;    // 60

    hkInt16 getNumBones() const;
    void getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const;
};

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<int> m_bones;   // element type not needed here
};

// The game inlines getNumBones here (it is also emitted out of line).
inline hkInt16 hkbRagdollInterface::getNumBones() const
{
    return (hkInt16)getSkeleton()->m_bones.getSize();
}

// src: PC_PDB_2019 0x1419bd780
void hkbRagdollInterface::getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const
{
    getPoseWorldSpace(poseModelSpaceOut);
    const int numBones = getNumBones();

    hkQsTransformf modelFromWorld;
    modelFromWorld.setInverse(worldFromModel);

    for (int i = 0; i < numBones; i++)
    {
        poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
    }
}
}   // namespace ns_hkbRagdollInterface_getPoseModelSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
