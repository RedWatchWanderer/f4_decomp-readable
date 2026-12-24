// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419cef80
namespace ns_finishLoadedObjecthkbModifier {
extern uint8_t hkbModifier_vftable[];
extern void hkbNode_ctor_hkFinishLoadedObjectFlag(void);

void finishLoadedObjecthkbModifier(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbNode_ctor_hkFinishLoadedObjectFlag();
    *argument1 = reinterpret_cast<uint64_t>(hkbModifier_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbModifier

// @f4 0x1419cefb0
namespace ns_cleanupLoadedObjecthkbModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifier

// @f4 0x1419cefc0
namespace ns_getVtablehkbModifier {
// src: PC_PDB_2019 0x1419cefc0

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// A behaviour-graph node; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A graph modifier, 0x58 bytes.
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x1419cefc0
const void* getVtablehkbModifier()
{
    hkbModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbModifier

// @f4 0x142ae67e0
namespace ns_init_hkbModifierClass {
extern unsigned char hkbModifier_Members[];
extern unsigned char hkbModifier_Default[];
extern unsigned char hkbNodeClass[];
extern unsigned char hkbModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbModifierClass()
{
    hkClass_ctor(hkbModifierClass, "hkbModifier", hkbNodeClass, 88, 0, 0, 0, 0, hkbModifier_Members, 2, hkbModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbModifierClass

// @f4 0x142ae6850
namespace ns_init_hkbModifierTypeInfo {
extern const char* hkbModifierTypeInfo;
extern const char* hkbModifierTypeInfo_m_scopedName;
extern void* hkbModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierTypeInfo_m_size;
void* getVtablehkbModifier();
void finishLoadedObjecthkbModifier(void* apObject);
void cleanupLoadedObjecthkbModifier(void* apObject);

void init_hkbModifierTypeInfo()
{
	void* pType = getVtablehkbModifier();
	hkbModifierTypeInfo = "hkbModifier";
	hkbModifierTypeInfo_m_scopedName = "!hkbModifier";
	hkbModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifier;
	hkbModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifier;
	hkbModifierTypeInfo_m_vtable = pType;
	hkbModifierTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkbModifierTypeInfo
