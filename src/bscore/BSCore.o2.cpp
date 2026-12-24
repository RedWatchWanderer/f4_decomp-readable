// Functions of bscore/BSCore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b1afc0
namespace ns_BSCore_InitSDM {
extern unsigned char bCoreInitialized;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_8;
void* BSTGlobalEvent_ctor(void*);

void BSCore_InitSDM()
{
    if (bCoreInitialized == 0)
    {
        bCoreInitialized = 1;
        if (BSTSingletonSDMBase_pinstanceS_8 == 0)
        {
            BSTSingletonSDMBase_pinstanceS_8 = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
        }
    }
}
}   // namespace ns_BSCore_InitSDM
