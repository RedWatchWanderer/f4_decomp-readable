// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0970
namespace ns_finishLoadedObjecthkbCharacter {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacter_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCharacter(void* apThis)
{
	if (apThis)
		hkbCharacter_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCharacter

// @f4 0x141de0990
namespace ns_cleanupLoadedObjecthkbCharacter {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacter(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacter

// @f4 0x141de09a0
namespace ns_getVtablehkbCharacter {
// src: PC_PDB_2019 0x141de09a0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbCharacter
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbCharacter()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCharacter shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbCharacter

// @f4 0x142afa120
namespace ns_init_hkbCharacterClass {
extern unsigned char hkbCharacter_Members[];
extern unsigned char hkbCharacterEnums[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterClass()
{
    hkClass_ctor(hkbCharacterClass, "hkbCharacter", hkReferencedObjectClass_2, 216, 0, 0, hkbCharacterEnums, 1, hkbCharacter_Members, 25, 0, 0, 0, 4);
}
}   // namespace ns_init_hkbCharacterClass

// @f4 0x142afa1a0
namespace ns_init_hkbCharacterTypeInfo {
// Havok type registration record.  src: Havok SDK naming (hkTypeInfo)
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t      size;
};

extern hkTypeInfo hkbCharacterTypeInfo_2; // hkbCharacterTypeInfo

void        finishLoadedObjecthkbCharacter(void* object, int32_t finishing);
void        cleanupLoadedObjecthkbCharacter(void* object);
const void* getVtablehkbCharacter_hkbCharacterReflection(); // returns the hkbCharacter vtable

// Start-up initialiser of the type registration record for hkbCharacter.
void init_hkbCharacterTypeInfo()
{
    const void* vtable = getVtablehkbCharacter_hkbCharacterReflection();
    hkbCharacterTypeInfo_2.typeName = "hkbCharacter";
    hkbCharacterTypeInfo_2.scopedName = "!hkbCharacter";
    hkbCharacterTypeInfo_2.finishLoadedObject = finishLoadedObjecthkbCharacter;
    hkbCharacterTypeInfo_2.cleanupLoadedObject = cleanupLoadedObjecthkbCharacter;
    hkbCharacterTypeInfo_2.vtable = vtable;
    hkbCharacterTypeInfo_2.size = 0xD8;
}
}   // namespace ns_init_hkbCharacterTypeInfo
