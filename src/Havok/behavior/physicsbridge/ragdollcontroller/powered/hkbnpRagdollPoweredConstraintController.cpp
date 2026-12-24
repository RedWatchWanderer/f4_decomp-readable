// Functions of Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x1419c0a90
namespace ns_hkbnpRagdollPoweredConstraintController_ctor {
extern void* hkbnpRagdollPoweredConstraintController_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t index);

void* hknpRagdollMotorController_ctor(void* allocator, void* source, int flags);

struct TlsBlock
{
    char pad00[0x58];
    void* allocator;
};

struct AllocatorVtable
{
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct SourceObject
{
    char pad00[0x18];
    void* unk18;
};

struct ResultObject
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

ResultObject* hkbnpRagdollPoweredConstraintController_ctor(ResultObject* result, SourceObject* source)
{
    result->vtable = &hkbnpRagdollPoweredConstraintController_vftable;
    result->unk08 = 0xffff0001;

    TlsBlock* tls = (TlsBlock*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    AllocatorVtable* allocator = (AllocatorVtable*)tls->allocator;
    void* memory = allocator->unk08(0x48);

    if (memory != 0)
        result->unk10 = hknpRagdollMotorController_ctor(memory, source->unk18, 0);
    else
        result->unk10 = 0;

    return result;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_ctor

// @f4 0x1419c0b10
namespace ns_hkbnpRagdollPoweredConstraintController_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbnpRagdollPoweredConstraintController_vftable[];

void* hkbnpRagdollPoweredConstraintController_dtor(Object* apArg1)
{
    apArg1->m0 = hkbnpRagdollPoweredConstraintController_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_dtor

// @f4 0x1419c0b50
namespace ns_hkbnpRagdollPoweredConstraintController_driveToPose {
struct hkbPoweredRagdollControlData;
struct hkbRigidBodyRagdollControlData;
struct hkQsTransformf;

inline float hkMath_clamp(float x, float mi, float ma) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
}

struct hkbRagdollControllerData {
    union {
        const hkbPoweredRagdollControlData* m_poweredControlData;
        const hkbRigidBodyRagdollControlData* m_rigidBodyControlData;
    };
    char m_numControlDatas;
    const int* m_boneIndexToDataIndex;
    const float* m_boneWeights;
    const hkQsTransformf* m_poseLocalSpace;
    const hkQsTransformf* m_worldFromModel;
};

struct hkaSkeleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int m_numBones;
};

struct hknpRagdoll {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const hkaSkeleton* m_skeleton;
};

template <typename T>
struct hkArrayRef {
    const T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void setUserData(const T* ptr, int size) {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = size | 0x80000000;
    }

    void clearUserData() {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0;
    }
};

class hknpRagdollMotorController {
public:
    virtual ~hknpRagdollMotorController();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void driveToPose();

    uint64_t unk08;
    const hknpRagdoll* m_ragdoll;
    float m_gain;
    uint32_t unk1C;
    hkArrayRef<hkQsTransformf> m_poseLocalSpace;
    hkArrayRef<float> m_boneWeights;
};

class hkbRagdollController {
public:
    virtual ~hkbRagdollController();
    uint64_t unk08;
};

class hkbnpRagdollPoweredConstraintController : public hkbRagdollController {
public:
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void driveToPose(const hkbRagdollControllerData& data, float deltaTime);

protected:
    void updateJointMotors(const hkbPoweredRagdollControlData* controlData, const int* boneIndexToDataIndex, const float* boneWeights);

    hknpRagdollMotorController* m_controller;
};

// src: PC_PDB_2019 0x1419c0b50
void hkbnpRagdollPoweredConstraintController::driveToPose(const hkbRagdollControllerData& data, float deltaTime) {
    (void)deltaTime;
    updateJointMotors(data.m_poweredControlData, data.m_boneIndexToDataIndex, data.m_boneWeights);
    if (data.m_numControlDatas <= 0) {
        m_controller->m_gain = hkMath_clamp(0.0f, 0.0f, 1.0f);
    }

    int numBones = m_controller->m_ragdoll->m_skeleton->m_numBones;
    m_controller->m_poseLocalSpace.setUserData(data.m_poseLocalSpace, numBones);
    m_controller->m_boneWeights.setUserData(data.m_boneWeights, numBones);

    m_controller->driveToPose();

    m_controller->m_poseLocalSpace.clearUserData();
    m_controller->m_boneWeights.clearUserData();
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_driveToPose

// @f4 0x1419c0e80
namespace ns_hkbnpRagdollPoweredConstraintController_setMotor {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t flag;
    uint8_t unk11[0x1c - 0x11];
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Source
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

void hkbnpRagdollPoweredConstraintController_setMotor(void* unused, Target* target, const Source* source, float scale)
{
    if (target != 0 && target->flag == 1)
    {
        target->x = source->x * scale;
        target->y = source->y;
        target->z = source->z;
        target->w = source->w;
        target->v = source->v;
    }
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_setMotor

// @f4 0x1419c0ec0
namespace ns_hkbRagdollController_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbRagdollController_vftable[];

Object* hkbRagdollController_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbRagdollController_vftable;
    return apArg1;
}
}   // namespace ns_hkbRagdollController_ctor

// @f4 0x1419c0ee0
namespace ns_hkbRagdollController_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbRagdollController_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbRagdollController_dtor

// @f4 0x1419c0ef0
namespace ns_hknpRagdollMotorController_operator_new {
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

void hknpRagdollMotorController_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpRagdollMotorController_operator_new

// @f4 0x1419c0f20
namespace ns_hkbRagdollController_operator_delete {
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

void hkbRagdollController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRagdollController_operator_delete

// @f4 0x1419c0f70
namespace ns_hkbnpRagdollPoweredConstraintController_operator_delete {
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

void hkbnpRagdollPoweredConstraintController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_operator_delete

// @f4 0x1419c0fd0
namespace ns_hkbRagdollController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRagdollController_scalar_deleting_dtor

// @f4 0x1419c1030
namespace ns_hkbnpRagdollPoweredConstraintController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollPoweredConstraintController_dtor(void* self);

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
    hkbnpRagdollPoweredConstraintController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_scalar_deleting_dtor

// @f4 0x1419c1140
namespace ns_hknpWorld_isConstraintValid {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    unsigned int m_constraintId;                // 0x00
    char pad04[0x38 - 4];
};

class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    int m_constraintsSize;                      // 0x10
    char pad14[0x30 - 0x14];
};

class hknpWorld
{
public:
    bool isConstraintValid(hknpConstraintId constraintId) const;

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1419c1140
bool hknpWorld::isConstraintValid(hknpConstraintId constraintId) const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    bool valid;
    if (constraintId.m_value != 0x7fffffff && constraintId.m_value < (unsigned)m_constraintManager.m_constraintsSize && m_constraintManager.m_constraints[constraintId.m_value].m_constraintId != 0x7fffffff)
        valid = true;
    else
        valid = false;
    return valid;
}
}   // namespace ns_hknpWorld_isConstraintValid
