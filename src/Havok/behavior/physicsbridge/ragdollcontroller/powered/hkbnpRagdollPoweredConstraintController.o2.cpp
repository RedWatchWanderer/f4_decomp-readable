// Functions of Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>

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
