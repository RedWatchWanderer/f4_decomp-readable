// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba9d0
namespace ns_finishLoadedObjecthkbCharacterData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterData_ctor(void* apThis);

void finishLoadedObjecthkbCharacterData(void* apThis)
{
	if (apThis)
		hkbCharacterData_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCharacterData

// @f4 0x1418ba9f0
namespace ns_cleanupLoadedObjecthkbCharacterData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterData

// @f4 0x1418baa00
namespace ns_getVtablehkbCharacterData {
void hkbCharacterData_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCharacterData()
{
    uint8_t buffer[0xF0];
    hkbCharacterData_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCharacterData
