// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x14198e600
namespace ns_hkbProjectAssetManager_ctor {
extern unsigned char hkbProjectAssetManager_vftable[];

struct hkStringMapOperations
{
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, hkStringMapOperations);
extern "C" void hkbProjectAssetManager_init(void*, void*, void*, int);

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x17];
    unsigned char m28;
    uint8_t pad29[0x17];
    unsigned char m40;
    uint8_t pad41[0x17];
    void* m58;
    int m60;
    unsigned int m64;
    void* m68;
    void* m70;
    void* m78;
    int m80;
    unsigned int m84;
    uint8_t pad88[0x8];
    unsigned char m90;
    uint8_t pad91[0x17];
    void* ma8;
};

void* hkbProjectAssetManager_ctor(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    apArg1->m0 = hkbProjectAssetManager_vftable;
    apArg1->m8 = 0xffff0001;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m10, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m28, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m40, hkStringMapOperations());
    apArg1->m64 = 0xffffffff;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m84 = 0xffffffff;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m90, hkStringMapOperations());
    apArg1->ma8 = 0;
    hkbProjectAssetManager_init(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_hkbProjectAssetManager_ctor
