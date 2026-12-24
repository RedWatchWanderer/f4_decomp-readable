// Functions of bssystemutilities/BSGameDataSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b50820
namespace ns_init_CCFileNamesA {
extern unsigned char CCFileNamesA[];
extern unsigned char CCFileNamesA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CCFileNamesA();

void init_CCFileNamesA()
{
    BSTArrayHeapAllocator_ctor(CCFileNamesA);
    BSTArrayBase_ctor(CCFileNamesA_iSize);
    atexit_atonexit(atexit_CCFileNamesA);
}
}   // namespace ns_init_CCFileNamesA
