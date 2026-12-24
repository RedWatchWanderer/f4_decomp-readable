// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0be0
namespace ns_finishLoadedObjecthkbCharacterSetup {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterSetup_ctor(void* apThis);

void finishLoadedObjecthkbCharacterSetup(void* apThis)
{
	if (apThis)
		hkbCharacterSetup_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCharacterSetup

// @f4 0x141de0c00
namespace ns_cleanupLoadedObjecthkbCharacterSetup {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterSetup(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterSetup

// @f4 0x141de0c10
namespace ns_getVtablehkbCharacterSetup {
void hkbCharacterSetup_ctor(void* thisPtr, int flags);  // hkbCharacterSetup::hkbCharacterSetup

void* getVtablehkbCharacterSetup()  // src: PC_PDB_2019 0x141de0c10
{
    struct hkbCharacterSetupStorage
    {
        void* vtablePtr;
        char reserved[0x60];
    };

    hkbCharacterSetupStorage instance;
    hkbCharacterSetup_ctor(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace ns_getVtablehkbCharacterSetup

// @f4 0x142afa440
namespace ns_init_hkbCharacterSetupClass {
extern unsigned char hkbCharacterSetup_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterSetupClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterSetupClass()
{
    hkClass_ctor(hkbCharacterSetupClass, "hkbCharacterSetup", hkReferencedObjectClass_2, 104, 0, 0, 0, 0, hkbCharacterSetup_Members, 10, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbCharacterSetupClass

// @f4 0x142afa4b0
namespace ns_init_hkbCharacterSetupTypeInfo {
extern const void* hkbCharacterSetupTypeInfo;
extern const void* hkbCharacterSetupTypeInfo_m_scopedName;
extern void (*hkbCharacterSetupTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCharacterSetupTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCharacterSetupTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterSetupTypeInfo_m_size;
extern char string_2007[];
extern char string_2008[];
void* getVtablehkbCharacterSetup_hkbCharacterSetupReflection();
void finishLoadedObjecthkbCharacterSetup();
void cleanupLoadedObjecthkbCharacterSetup();

void init_hkbCharacterSetupTypeInfo()
{
	void* pResult = getVtablehkbCharacterSetup_hkbCharacterSetupReflection();
	hkbCharacterSetupTypeInfo = string_2007;
	hkbCharacterSetupTypeInfo_m_scopedName = string_2008;
	hkbCharacterSetupTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterSetup;
	hkbCharacterSetupTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterSetup;
	hkbCharacterSetupTypeInfo_m_vtable = pResult;
	hkbCharacterSetupTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbCharacterSetupTypeInfo
