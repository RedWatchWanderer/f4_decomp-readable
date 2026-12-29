// Functions of Havok/physics/constraint/motor/position/hkpPositionConstraintMotor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eca7b0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpPositionConstraintMotor_clone {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// The base of the motors that drive constraints.  src: modding community (Buffout 4 PDB)
class hkpConstraintMotor : public hkReferencedObject {
public:
    // src: modding community (Havok headers)
    enum MotorType {
        TYPE_INVALID = 0,
        TYPE_POSITION = 1,
        TYPE_VELOCITY = 2,
        TYPE_SPRING_DAMPER = 3,
        TYPE_CALLBACK = 4,
        TYPE_MAX = 5
    };
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    unsigned char m_type;    // +10
};

// A motor whose force is clamped to a range.  src: modding community (Buffout 4 PDB)
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;    // +18
    float m_maxForce;    // +1C
};

// A motor that drives toward a target position like a damped spring.  src: modding community (Buffout 4 PDB)
class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    float m_tau;                              // +20
    float m_damping;                          // +24
    float m_proportionalRecoveryVelocity;     // +28
    float m_constantRecoveryVelocity;         // +2C
};

// Makes a new motor with the same settings.  src: PC_PDB_2019 0x141eca7b0
hkpConstraintMotor* hkpPositionConstraintMotor::clone() const
{
    hkpPositionConstraintMotor* pcm = new hkpPositionConstraintMotor(*this);
    return pcm;
}
}   // namespace ns_hkpPositionConstraintMotor_clone
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eca960
namespace ns_hkpPositionConstraintMotor_operator_new {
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

void hkpPositionConstraintMotor_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkpPositionConstraintMotor_operator_new
