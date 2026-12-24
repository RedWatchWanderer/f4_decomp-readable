// Functions of gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c80080
namespace ns_NiPSysModifierFloatCtlr_CreatePoseInterpolator {
// src: PC_PDB_2019 0x141c80080

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiInterpolator;

class NiFloatInterpolator
{
public:
    NiFloatInterpolator(float fPoseValue);
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* p);
    char data[0x30];
};

class NiPSysModifierFloatCtlr
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void GetTargetFloatValue(float& fValue); // slot 65
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};

NiInterpolator* NiPSysModifierFloatCtlr::CreatePoseInterpolator(unsigned short usIndex)
{
    float fValue;
    GetTargetFloatValue(fValue);
    return (NiInterpolator*)new NiFloatInterpolator(fValue);
}
}   // namespace ns_NiPSysModifierFloatCtlr_CreatePoseInterpolator
