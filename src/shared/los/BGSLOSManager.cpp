// Functions of shared/los/BGSLOSManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1407fdb60  shared/los/BGSLOSManager.cpp:25
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

class BGSLOSManager;
extern BGSLOSManager* BGSLOSManager_pInstance;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSLOSManager;

void BGSLOSManager_dtor(uint64_t self)
{
    BGSLOSManager_pInstance = static_cast<uint64_t>(0);
    const uint64_t oldGridArray = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (oldGridArray == 0) {
        BSTSingletonSDMBase_pinstanceS_BGSLOSManager = static_cast<uint64_t>(0);
        return;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(oldGridArray + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        BSTSingletonSDMBase_pinstanceS_BGSLOSManager = static_cast<uint64_t>(0);
        return;
    }
    reinterpret_cast<DispatchInterface_21*>(oldGridArray)->DeleteThis();
    BSTSingletonSDMBase_pinstanceS_BGSLOSManager = static_cast<uint64_t>(0);
    return;
}
