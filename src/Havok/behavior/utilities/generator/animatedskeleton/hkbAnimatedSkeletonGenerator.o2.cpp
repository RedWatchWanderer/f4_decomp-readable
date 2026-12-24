// Functions of Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141f42f20
namespace ns_hkbAnimatedSkeletonGenerator_ctor_hkbAnimatedSkeletonGenerator {
class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }
};

class hkbNode_ctor_hkbNode_
{
public:
    hkbNode_ctor_hkbNode_(const hkbNode_ctor_hkbNode_& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    void* m_variableBindingSet;     // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_ctor_void_
{
public:
    hkbGeneratorPartitionInfo_ctor_void_() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkbNode_
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_ctor_hkbNode_(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_ctor_void_ m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw();
    virtual void Update();

    hkReferencedObject* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f42f20
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw()
    : hkbGenerator(gen)
{
    if (gen.m_animatedSkeleton)
        gen.m_animatedSkeleton->addReference();
    m_animatedSkeleton = gen.m_animatedSkeleton;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_ctor_hkbAnimatedSkeletonGenerator

// @f4 0x141f42fc0
namespace ns_hkbAnimatedSkeletonGenerator_update {
// src: PC_PDB_2019 0x141f42fc0
// hkbAnimatedSkeletonGenerator::update

extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char string_92[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_low;
    unsigned int m_pad;
};

struct TimerBuf
{
    char pad0[8];
    TimerEntry* m_cur;
    char pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuf* tls, const char* name)
{
    TimerEntry* cur = tls->m_cur;
    if (cur < tls->m_end)
    {
        cur->m_name = name;
        unsigned long long stamp = __rdtsc();
        cur->m_low = (unsigned int)stamp;
        tls->m_cur = cur + 1;
    }
}

// src: PC_PDB_2019 0x141f42fc0
// hkbAnimatedSkeletonGenerator::update
struct hkbContext { int m_dummy; };
struct hkbAnimatedSkeletonGenerator
{
    virtual void update(hkbContext const& context, float timestep);
    char pad[0x80];
    void* m_animatedSkeleton;
};
void hkbAnimatedSkeletonGenerator::update(hkbContext const& context, float timestep)
{
    (void)context; (void)timestep;
    TimerBuf* tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TthkbAnimatedSkeletonGenerator::update");
    void* skel = m_animatedSkeleton;
    typedef void (*VirtualFn)(void*, float);
    VirtualFn fn = ((VirtualFn*) * (void***)skel)[4];
    fn(skel, timestep);
    tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, string_92);
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_update
