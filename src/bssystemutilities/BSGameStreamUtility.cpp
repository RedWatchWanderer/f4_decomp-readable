// Functions of bssystemutilities/BSGameStreamUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d730
namespace ns_BSGameStreamUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSGameStreamUtility_vftable[];
}

void BSGameStreamUtility_dtor(void* self)
{
    *(void**)self = BSGameStreamUtility_vftable;
}
}   // namespace ns_BSGameStreamUtility_dtor

// @f4 0x14292d750
namespace ns_BSGameStreamUtility_IsChunkInstalled {
class BSGameStreamUtility;

bool BSGameStreamUtility_IsChunkInstalled(const BSGameStreamUtility*)
{
    return true;
}
}   // namespace ns_BSGameStreamUtility_IsChunkInstalled

// @f4 0x14292d760
namespace ns_BSGameStreamUtility_doInitialize {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned int u10;
};

void BSGameStreamUtility_doInitialize(Object* apThis, unsigned char auiArg1, void*, void*, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6, unsigned char auiArg7)
{
	apThis->u9 = (unsigned char)auiArg1;
	apThis->uc = (unsigned int)auiArg4;
	apThis->u10 = (unsigned int)auiArg5;
	apThis->ua = (unsigned char)((unsigned char)auiArg6);
	apThis->u8 = (unsigned char)((unsigned char)auiArg7);
}
}   // namespace ns_BSGameStreamUtility_doInitialize

// @f4 0x14292d790
namespace ns_BSGameStreamUtility_doDestroy {
class BSGameStreamUtility;

void BSGameStreamUtility_doDestroy(BSGameStreamUtility*)
{
}
}   // namespace ns_BSGameStreamUtility_doDestroy

// @f4 0x14292d7a0
namespace ns_BSGameStreamUtility_doGetInstallProgress {
extern float real_3f800000;

float BSGameStreamUtility_doGetInstallProgress()
{
    return real_3f800000;
}
}   // namespace ns_BSGameStreamUtility_doGetInstallProgress

// @f4 0x14292d7b0
namespace ns_BSGameStreamUtility_doGetAllGameDataAvailable {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual float unknown020();
};

struct Object : Interface
{
    uint8_t unknown008[1];
    uint8_t flag009;
};

extern float real_3f800000;

uint8_t BSGameStreamUtility_doGetAllGameDataAvailable(Object* object)
{
    if (object->flag009 != 0)
        return 1;
    return object->unknown020() >= real_3f800000;
}
}   // namespace ns_BSGameStreamUtility_doGetAllGameDataAvailable
