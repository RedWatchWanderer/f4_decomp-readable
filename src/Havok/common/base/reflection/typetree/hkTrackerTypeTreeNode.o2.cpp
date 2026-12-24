// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141aba010
namespace ns_hkSubString_empty {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int hkSubString_empty(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace ns_hkSubString_empty
