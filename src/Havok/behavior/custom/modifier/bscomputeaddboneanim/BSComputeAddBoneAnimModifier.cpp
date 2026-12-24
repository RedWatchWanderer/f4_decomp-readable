// Functions of Havok/behavior/custom/modifier/bscomputeaddboneanim/BSComputeAddBoneAnimModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62a40
namespace ns_BSComputeAddBoneAnimModifier_ctor_void {
struct Object;

struct Object
{
    void* __restrict m0;
    char pad8[40];
    __int64 m30;
    int8_t pad38[0x18];
    unsigned char m50;
    bool pad51[0x7u];
    int16_t m58;
    uint8_t pad5a[0x6];
    __m128 m60;
    __m128 m70;
    __m128 m80;
    void* m90;
};

extern __m128 xmm_000000003f8000003f8000003f800000;
extern __m128 xmm_3f800000000000000000000000000000;
extern unsigned char BSComputeAddBoneAnimModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int) throw();
void* BSComputeAddBoneAnimModifier_ctor_void(Object* __restrict apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x68);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = BSComputeAddBoneAnimModifier_vftable;
    apArg1->m58 = 0xffffu;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    (&apArg1->m70)[0] = xmm_3f800000000000000000000000000000;
    (&apArg1->m80)[0] = xmm_000000003f8000003f8000003f800000;
    apArg1->m30 |= 1;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_ctor_void

// @f4 0x141f62ab0
namespace ns_BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSComputeAddBoneAnimModifier@@6B@ at BSComputeAddBoneAnimModifier_vftable, the vtable installed here).
extern const void* const BSComputeAddBoneAnimModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSComputeAddBoneAnimModifier: the modifier with nothing of its own touched here.
struct ComputeAddBoneAnimModifier : HavokModifierBase
{
	ComputeAddBoneAnimModifier* BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ComputeAddBoneAnimModifier* ComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, a_flag);
	m_flags |= 1;
	m_vtable = &BSComputeAddBoneAnimModifier_vftable;
	if (a_flag.m_finishing)
		m_type = 0x68;
	return this;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f62af0
namespace ns_BSComputeAddBoneAnimModifier_isValid {
class BSComputeAddBoneAnimModifier;

void hkStringPtr_printf(void* report, const char* message);

// src: RTTI (slot 13 of BSComputeAddBoneAnimModifier's vtable); the function's name is not known. Validates the
// modifier: without a bone index (+0x58 is -1) it reports the problem and answers false.
bool BSComputeAddBoneAnimModifier_isValid(BSComputeAddBoneAnimModifier* object, void* unused, void* report)
{
    if (*reinterpret_cast<int16_t*>(reinterpret_cast<char*>(object) + 0x58) == -1) {
        hkStringPtr_printf(report, "The BSComputeAddBoneAnimModifier requires that targeted bone has a valid index.");
        return false;
    }
    return true;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_isValid

// @f4 0x141f62b20
namespace ns_BSComputeAddBoneAnimModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSComputeAddBoneAnimModifier_ctor_BSComputeAddBoneAnimModifier(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSComputeAddBoneAnimModifier_ctor_BSComputeAddBoneAnimModifier(mem, arg) : 0;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_cloneNode
