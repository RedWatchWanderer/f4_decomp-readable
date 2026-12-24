// Functions of Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>

// @f4 0x141f66fa0
namespace ns_BSEventOnDeactivateModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern unsigned char BSEventOnDeactivateModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int) throw();
void* BSEventOnDeactivateModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x6d);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = BSEventOnDeactivateModifier_vftable;
    (&apArg1->m58)[0] = 0xffffffff;
    (&apArg1->m60)[0] = 0;
    apArg1->m30 |= 3;
    return apArg1;
}
}   // namespace ns_BSEventOnDeactivateModifier_ctor_void

// @f4 0x141f66ff0
namespace ns_BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSEventOnDeactivateModifier@@6B@ at BSEventOnDeactivateModifier_vftable, the vtable installed here).
extern const void* const BSEventOnDeactivateModifier_vftable;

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

// BSEventOnDeactivateModifier: the modifier with nothing of its own touched here.
struct EventOnDeactivateModifier : HavokModifierBase
{
	EventOnDeactivateModifier* BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
EventOnDeactivateModifier* EventOnDeactivateModifier::BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, a_flag);
	m_flags |= 3;
	m_vtable = &BSEventOnDeactivateModifier_vftable;
	if (a_flag.m_finishing)
		m_type = 0x6d;
	return this;
}
}   // namespace ns_BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag
