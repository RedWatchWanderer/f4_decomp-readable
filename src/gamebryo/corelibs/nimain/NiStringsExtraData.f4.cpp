// Functions of gamebryo/corelibs/nimain/NiStringsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141bd4b10  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:113
struct NiStringsExtraData;
void NiExtraData_ctor(NiStringsExtraData* data);

struct NiStringsExtraData {
    void** vtable;
    void* unk08;
    void* m_kName_pData;
    unsigned int stringCount;
    char** strings;

    NiStringsExtraData* CreateClone(void* cloneContext);
};

extern __declspec(thread) unsigned int etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* NiStringsExtraData_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void NiStringsExtraData_CopyMembers(NiStringsExtraData* original, NiStringsExtraData* clone, void* cloneContext);

struct AllocationScope {
    unsigned int previous;
    AllocationScope() : previous(etMemContextS) { etMemContextS = 0x3c; }
    ~AllocationScope() { etMemContextS = previous; }
};
NiStringsExtraData* NiStringsExtraData::CreateClone(void* kCloning)
{
    AllocationScope scope;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiStringsExtraData* pkObject = static_cast<NiStringsExtraData*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(NiStringsExtraData), 0, false));
    if (pkObject) {
        NiExtraData_ctor(pkObject);
        pkObject->strings = 0;
        pkObject->vtable = &NiStringsExtraData_vftable;
        pkObject->stringCount = 0;
    } else {
        pkObject = 0;
    }
    NiStringsExtraData_CopyMembers(this, pkObject, kCloning);
    return pkObject;
}
