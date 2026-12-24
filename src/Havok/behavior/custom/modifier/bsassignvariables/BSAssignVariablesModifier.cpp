// Functions of Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141f5ce30
namespace ns_BSAssignVariablesModifier_ctor_void {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
	unsigned __int64 u108;
	unsigned __int64 u110;
};

extern void* BSAssignVariablesModifier_vftable[];
void hkbNode_ctor_hkbNodeType(Object*, unsigned int);

Object* BSAssignVariablesModifier_ctor_void(Object* apThis)
{
	hkbNode_ctor_hkbNodeType(apThis, 0x7d);
	apThis->u50 = 1;
	apThis->pVtable = BSAssignVariablesModifier_vftable;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
	apThis->u108 = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace ns_BSAssignVariablesModifier_ctor_void

// @f4 0x141f5cf00
namespace ns_BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f5cf00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);
    virtual ~hkbNode();
    uint8_t pad08[0x50];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag c0) : hkbNode(c0) {}


};

class BSAssignVariablesModifier : public hkbModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag);

    float m_floatVariable1;   // 58
    float m_floatValue1;   // 5C
    float m_floatVariable2;   // 60
    float m_floatValue2;   // 64
    float m_floatVariable3;   // 68
    float m_floatValue3;   // 6C
    float m_floatVariable4;   // 70
    float m_floatValue4;   // 74
    float m_floatVariable5;   // 78
    float m_floatValue5;   // 7C
    float m_floatVariable6;   // 80
    float m_floatValue6;   // 84
    float m_floatVariable7;   // 88
    float m_floatValue7;   // 8C
    float m_floatVariable8;   // 90
    float m_floatValue8;   // 94
    float m_floatVariable9;   // 98
    float m_floatValue9;   // 9C
    float m_floatVariable10;   // A0
    float m_floatValue10;   // A4
    float m_floatVariable11;   // A8
    float m_floatValue11;   // AC
    float m_floatVariable12;   // B0
    float m_floatValue12;   // B4
    float m_floatVariable13;   // B8
    float m_floatValue13;   // BC
    float m_floatVariable14;   // C0
    float m_floatValue14;   // C4
    float m_floatVariable15;   // C8
    float m_floatValue15;   // CC
    float m_floatVariable16;   // D0
    float m_floatValue16;   // D4
    float m_floatVariable17;   // D8
    float m_floatValue17;   // DC
    float m_floatVariable18;   // E0
    float m_floatValue18;   // E4
    float m_floatVariable19;   // E8
    float m_floatValue19;   // EC
    float m_floatVariable20;   // F0
    float m_floatValue20;   // F4
    int m_intVariable1;   // F8
    int m_intValue1;   // FC
    int m_intVariable2;   // 100
    int m_intValue2;   // 104
    int m_intVariable3;   // 108
    int m_intValue3;   // 10C
    int m_intVariable4;   // 110
    int m_intValue4;   // 114
};

BSAssignVariablesModifier::BSAssignVariablesModifier(hkFinishLoadedObjectFlag aFlag)
    : hkbModifier(aFlag)
{
    if (aFlag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = (uint8_t)0x7d;
    }
}
}   // namespace ns_BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5cf40
namespace ns_BSAssignVariablesModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct Allocator {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSAssignVariablesModifier_141f5cf40;

void* BSAssignVariablesModifier_ctor_BSAssignVariablesModifier(void* memory, const BSAssignVariablesModifier_141f5cf40* source);

// src: RTTI (slot 15 of BSAssignVariablesModifier's vtable); the function's name is not known. Clones the modifier: a
// 0x118-byte block from the thread's heap, copy-constructed with BSAssignVariablesModifier_ctor_BSAssignVariablesModifier (null when out of memory).
void* BSAssignVariablesModifier_cloneNode(const BSAssignVariablesModifier_141f5cf40* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<Allocator**>(router + 0x58))->BlockAlloc(0x118);
    if (memory) {
        return BSAssignVariablesModifier_ctor_BSAssignVariablesModifier(memory, object);
    }
    return 0;
}
}   // namespace ns_BSAssignVariablesModifier_cloneNode

// @f4 0x141f5cf90
namespace ns_BSAssignVariablesModifier_activate {
void BSAssignVariablesModifier_activate(int64_t argument1)

{

  if (*(char *)(argument1 + 0x50) != '\0') {

    *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument1 + 0x5c);

    *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(argument1 + 100);

    *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(argument1 + 0x6c);

    *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(argument1 + 0x74);

    *(uint32_t *)(argument1 + 0x78) = *(uint32_t *)(argument1 + 0x7c);

    *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument1 + 0x84);

    *(uint32_t *)(argument1 + 0x88) = *(uint32_t *)(argument1 + 0x8c);

    *(uint32_t *)(argument1 + 0x90) = *(uint32_t *)(argument1 + 0x94);

    *(uint32_t *)(argument1 + 0x98) = *(uint32_t *)(argument1 + 0x9c);

    *(uint32_t *)(argument1 + 0xa0) = *(uint32_t *)(argument1 + 0xa4);

    *(uint32_t *)(argument1 + 0xa8) = *(uint32_t *)(argument1 + 0xac);

    *(uint32_t *)(argument1 + 0xb0) = *(uint32_t *)(argument1 + 0xb4);

    *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument1 + 0xbc);

    *(uint32_t *)(argument1 + 0xc0) = *(uint32_t *)(argument1 + 0xc4);

    *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument1 + 0xcc);

    *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument1 + 0xd4);

    *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument1 + 0xdc);

    *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument1 + 0xe4);

    *(uint32_t *)(argument1 + 0xe8) = *(uint32_t *)(argument1 + 0xec);

    *(uint32_t *)(argument1 + 0xf0) = *(uint32_t *)(argument1 + 0xf4);

    *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument1 + 0xfc);

    *(uint32_t *)(argument1 + 0x100) = *(uint32_t *)(argument1 + 0x104);

    *(uint32_t *)(argument1 + 0x108) = *(uint32_t *)(argument1 + 0x10c);

    *(uint32_t *)(argument1 + 0x110) = *(uint32_t *)(argument1 + 0x114);

  }

  return;

}
}   // namespace ns_BSAssignVariablesModifier_activate
