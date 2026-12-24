// Functions of Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79880
namespace ns_hclBendLinkConstraintSet_ctor_void {
void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t type);

extern const void* hclBendLinkConstraintSet_vftable[];

struct LinkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000);
    }
};

// src: RTTI
class hclBendLinkConstraintSet
{
public:
    const void* const* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0C;
    const char* name;
    uint32_t type;
    LinkArray links;

    hclBendLinkConstraintSet* hclBendLinkConstraintSet_ctor();
};

// Constructs the set: base set of type 3, then an empty link array.
hclBendLinkConstraintSet* hclBendLinkConstraintSet::hclBendLinkConstraintSet_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, 3);
    vtable = hclBendLinkConstraintSet_vftable;
    links.Init();
    return this;
}
}   // namespace ns_hclBendLinkConstraintSet_ctor_void

// @f4 0x141f798c0
namespace ns_hclBendLinkConstraintSet_spuSupported {
unsigned char* hclBendLinkConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBendLinkConstraintSet_spuSupported

// @f4 0x141f798d0
namespace ns_hclBendLinkConstraintSet_spuElfsSupported {
class hclBendLinkConstraintSet;

unsigned int hclBendLinkConstraintSet_spuElfsSupported(const hclBendLinkConstraintSet*)
{
    return 0x1u;
}
}   // namespace ns_hclBendLinkConstraintSet_spuElfsSupported

// @f4 0x141f798e0
namespace ns_hclBendLinkConstraintSet_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t   hkMonitorStream_m_instance;   // TLS slot of the thread's monitor stream
extern const char string_92[]; // "Et" (end timer)
extern const char string_2380[];         // "TtSolve Bend Links"

// src: Havok (hkMonitorStream: current write position at 0x08, end at 0x18)
struct hkMonitorStream_141f798e0
{
    uint64_t unk00;
    char*    current; // 0x08
    uint64_t unk10;
    char*    end;     // 0x18

    // HK_TIMER_BEGIN / HK_TIMER_END: writes a named timer marker with the low 32 bits of the time stamp.
    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }

    // src: Havok (hkMonitorStream::TimerCommand)
    struct TimerCommand
    {
        void setTime() { ticks = (uint32_t)__rdtsc(); }

        const char* command; // 0x00
        uint32_t    ticks;   // 0x08
        uint32_t    unk0C;
    };
};

struct hclBendLinkConstraintSet_apply_Setup
{
    uint8_t unk00[0x38];
    void*   links; // 0x38
};

// src: Havok (hclSimulateOperator-style input: setup at 0x10, buffers at 0x18)
struct hclBendLinkConstraintSet_apply_Input
{
    uint8_t              unk00[0x10];
    hclBendLinkConstraintSet_apply_Setup* setup;   // 0x10
    void*                buffers; // 0x18
};

void solveBendLinkBatch_hclBendLinkConstraintSet(int32_t count, void* buffers, void* links, void* constraints, const __m128& dt);

// src: Havok (hclBendLinkConstraintSet: the links at 0x20, their count at 0x28)
struct hclBendLinkConstraintSet_apply_BendLinks
{
    void hclBendLinkConstraintSet_apply(hclBendLinkConstraintSet_apply_Input* input, void*, void*, float dt);

    uint8_t unk00[0x20];
    void*   constraints; // 0x20
    int32_t count;       // 0x28
};

// Solves the bend links for the time step, inside a "TtSolve Bend Links" timer.
void hclBendLinkConstraintSet_apply_BendLinks::hclBendLinkConstraintSet_apply(hclBendLinkConstraintSet_apply_Input* input, void*, void*, float dt)
{
    if (dt > 0.0f)
    {
        void* buffers = input->buffers;
        void* links = input->setup->links;
        hkMonitorStream_141f798e0& stream = *static_cast<hkMonitorStream_141f798e0*>(TlsGetValue(hkMonitorStream_m_instance));
        stream.Marker(string_2380);
        __m128 step = _mm_set1_ps(dt);
        solveBendLinkBatch_hclBendLinkConstraintSet(count, buffers, links, constraints, step);
        stream.Marker(string_92);
    }
}
}   // namespace ns_hclBendLinkConstraintSet_apply
