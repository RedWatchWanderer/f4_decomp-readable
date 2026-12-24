// Functions of Scaleform/kernel/SF_System in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x142040910
namespace ns_Scaleform_System_Destroy {
struct Manager {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();
};

extern Manager* System_pSysAlloc;
extern bool Scaleform_System_HasMemoryLeaks;

void Scaleform_Thread_FinishAllThreads();
void Scaleform_Timer_shutdownTimerSystem();

void Scaleform_System_Destroy()
{
    if (System_pSysAlloc != 0) {
        Scaleform_Thread_FinishAllThreads();
        Manager* manager = System_pSysAlloc;
        bool result = manager->unk10();
        System_pSysAlloc = 0;
        Scaleform_System_HasMemoryLeaks = !result;
        Scaleform_Timer_shutdownTimerSystem();
    }
}
}   // namespace ns_Scaleform_System_Destroy

// @f4 0x142040960
namespace ns_Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern void* System_pSysAlloc;
void Scaleform_Timer_initializeTimerSystem(void*, void*);

void Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase(void* apArg1, Object* apArg2)
{
    if (System_pSysAlloc == 0)
    {
        Scaleform_Timer_initializeTimerSystem(apArg1, apArg2);
        apArg2->vf1(apArg1);
        System_pSysAlloc = apArg2;
    }
}
}   // namespace ns_Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase
