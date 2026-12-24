// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ed5090
namespace ns_hkbExtractRagdollPoseModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtractRagdollPoseModifier_ctor_hkbExtractRagdollPoseModifier(uint64_t, uint64_t);

void hkbExtractRagdollPoseModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  hkbExtractRagdollPoseModifier_ctor_hkbExtractRagdollPoseModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_cloneNode

// @f4 0x141ed50e0
namespace ns_hkbExtractRagdollPoseModifier_modify {
// src: PC_PDB_2019 0x141ed50e0
struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual bool isRagdollActive() const; // slot 4 (+0x20)
};

class hkbContext;
class hkbGeneratorOutput;

class hkbRagdollDriver
{
public:
    char pad[0x70];
    hkbRagdollInterface* m_ragdollInterface; // +0x70
private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float a, float b, bool c, bool d, int e, int f, int g);
    friend class hkbExtractRagdollPoseModifier;
};

class hkbCharacter
{
public:
    char pad[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
};

class hkbContext
{
public:
    hkbCharacter* m_character;
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    char pad08[0x50];
    short m_poseMatchingBone0;              // +0x58
    short m_poseMatchingBone1;              // +0x5a
    short m_poseMatchingBone2;              // +0x5c
    hkBool m_enableComputeWorldFromModel;   // +0x5e
};

void hkbExtractRagdollPoseModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbRagdollDriver* driver = context.m_character->m_ragdollDriver;
    if (driver && driver->m_ragdollInterface && driver->m_ragdollInterface->isRagdollActive())
    {
        driver->extractRagdollPoseInternal(context, inOut, 0.0f, 0.0f, false, m_enableComputeWorldFromModel,
                                           m_poseMatchingBone0, m_poseMatchingBone1, m_poseMatchingBone2);
    }
}
}   // namespace ns_hkbExtractRagdollPoseModifier_modify

// @f4 0x141ed5180
namespace ns_hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint8_t m_data[0x3b];   // 08
    uint8_t m_type;         // 43
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};
class hkbExtractRagdollPoseModifier : public hkbModifier {
public:
    enum { HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67 };
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbExtractRagdollPoseModifier();
};

// src: PC_PDB_2019 0x141ed5180
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed51c0
namespace ns_hkbExtractRagdollPoseModifier_operator_new {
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

void hkbExtractRagdollPoseModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbExtractRagdollPoseModifier_operator_new

// @f4 0x141ed51f0
namespace ns_hkbExtractRagdollPoseModifier_operator_delete {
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

void hkbExtractRagdollPoseModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbExtractRagdollPoseModifier_operator_delete

// @f4 0x141ed5240
namespace ns_hkbExtractRagdollPoseModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_scalar_deleting_dtor

// @f4 0x141ed52a0
namespace ns_hkbRagdollDriver_extractRagdollPose {
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollDriver;

class hkbRagdollDriver
{
public:
    // src: PC_PDB_2019 0x141ed52a0
    void extractRagdollPose(const hkbContext&, hkbGeneratorOutput&, bool, int, int, int);
private:
    // src: PC_PDB_2019 0x141700e70
    void extractRagdollPoseInternal(const hkbContext&, hkbGeneratorOutput&, float, float, bool, bool, int, int, int);
};

// src: PC_PDB_2019 0x141ed52a0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbRagdollDriver::extractRagdollPose(const hkbContext& context, hkbGeneratorOutput& out, bool computeWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2)
{
    extractRagdollPoseInternal(context, out, 0.0, 0.0, false, computeWorldFromModel, poseMatchingBone0, poseMatchingBone1, poseMatchingBone2);
}
}   // namespace ns_hkbRagdollDriver_extractRagdollPose
